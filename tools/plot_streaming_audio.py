import struct
from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

stem = Path("./out/Shackles")
csv_path = stem.with_suffix(".cycles.csv")
opkt_path = stem.with_suffix(".opkt")

df = pd.read_csv(csv_path)

# Minimal RFC 6716 range decoder to inspect internal SILK frame tasks from .opkt
class OpusRangeDecoder:
    def __init__(self, buf: bytes):
        self.buf = buf
        self.offs = 1 if len(buf) > 0 else 0
        self.rem = buf[0] if len(buf) > 0 else 0
        self.rng = 128
        self.val = 127 - (self.rem >> 1)
        self._normalize()

    def _normalize(self):
        while self.rng <= (1 << 23):
            self.rng <<= 8
            sym = self.rem
            self.rem = self.buf[self.offs] if self.offs < len(self.buf) else 0
            self.offs += 1
            sym = ((sym << 8) | self.rem) >> 1
            self.val = ((self.val << 8) + (255 - (sym & 0xFF))) & 0x7FFFFFFF

    def dec_bits(self, ftb: int) -> int:
        s = self.rng >> ftb
        ret = 1 if self.val < s else 0
        if ret:
            self.rng = s
        else:
            self.val -= s
            self.rng -= s
        self._normalize()
        return ret

    def dec_icdf(self, icdf: list[int], ftb: int = 8) -> int:
        s = self.rng
        d = self.val
        r = s >> ftb
        ret = -1
        while True:
            ret += 1
            t = r * icdf[ret]
            if d >= t:
                break
        self.val = d - t
        self.rng = (s - t) if ret == 0 else (r * icdf[ret - 1] - t)
        self._normalize()
        return ret

def classify_silk_subtask(pkt: bytes) -> str:
    if len(pkt) < 2:
        return "SILK: Empty / DTX"
    code = pkt[0] & 0x03
    if code == 0:
        n_frames, payload = 1, pkt[1:]
    elif code in (1, 2):
        n_frames, payload = 2, pkt[1:]
    else:
        n_frames, payload = (pkt[1] & 0x3F), pkt[2:]

    dec = OpusRangeDecoder(payload)
    vad_flags = []
    for _ in range(n_frames):
        vad_flags.append(dec.dec_bits(1))
        _ = dec.dec_bits(1)  # LBRR_flag

    if vad_flags[0] == 0:
        sym = dec.dec_icdf([230, 0], 8)
        return "SILK: No Voice Activity (VAD=0)" if sym == 0 else "SILK: Unvoiced (VAD=0)"
    else:
        sym = dec.dec_icdf([232, 158, 10, 0], 8)
        return "SILK: Unvoiced (Aperiodic)" if sym < 2 else "SILK: Voiced (5-Tap LTP)"

# Load raw packets if .opkt exists so SILK-only frames split into their 3 DSP tasks
packets = []
if opkt_path.exists():
    header_fmt = "<4sHHHH"
    with open(opkt_path, "rb") as f:
        f.read(struct.calcsize(header_fmt))
        while hdr := f.read(2):
            (plen,) = struct.unpack("<H", hdr)
            packets.append(f.read(plen))

def resolve_encoder_task(row) -> str:
    cfg = int(row["toc_config"]) if "toc_config" in row else -1
    idx = int(row["frame"])
    if 0 <= cfg <= 11:
        if idx < len(packets):
            return classify_silk_subtask(packets[idx])
        return "SILK-only (0–11)"
    elif 12 <= cfg <= 15:
        return "Hybrid: SILK + CELT (12–15)"
    elif 16 <= cfg <= 31:
        return "CELT-only: MDCT + PVQ (16–31)"
    return "Unknown / Invalid"

df["encoder_task"] = df.apply(resolve_encoder_task, axis=1)

# ==============================================================================
# PLOT 1: Frame vs. Encode Cycles Separated by Encoder Task / DSP Branch
# ==============================================================================
task_palette = {
    "SILK: No Voice Activity (VAD=0)": "#1f77b4",
    "SILK: Unvoiced (VAD=0)": "#17becf",
    "SILK: Unvoiced (Aperiodic)": "#2ca02c",
    "SILK: Voiced (5-Tap LTP)": "#d62728",
    "SILK-only (0–11)": "#1f77b4",
    "Hybrid: SILK + CELT (12–15)": "#9467bd",
    "CELT-only: MDCT + PVQ (16–31)": "#ff7f0e",
}

fig1, ax1 = plt.subplots(figsize=(12, 6))
for task, group in df.groupby("encoder_task"):
    ax1.scatter(
        group["frame"],
        group["encode_cycles"],
        label=f"{task} (n={len(group)})",
        color=task_palette.get(task, "#7f7f7f"),
        s=18,
        alpha=0.8,
        edgecolors="none",
    )

ax1.set_title("Opus Encoding Cycles per Frame — Separated by Encoder Task", fontsize=13)
ax1.set_xlabel("Frame", fontsize=11)
ax1.set_ylabel("Encode Cycles", fontsize=11)
ax1.legend(title="Active DSP Path", frameon=True, markerscale=1.6)
ax1.grid(True, linestyle="--", alpha=0.4)
fig1.tight_layout()

# ==============================================================================
# PLOT 2: Frame vs. Encode Cycles Colored by Output Packet Size (bytes)
# ==============================================================================
fig2, ax2 = plt.subplots(figsize=(12, 6))
scatter = ax2.scatter(
    df["frame"],
    df["encode_cycles"],
    c=df["bytes"],
    cmap="viridis",
    s=18,
    alpha=0.85,
    edgecolors="none",
)

cbar = fig2.colorbar(scatter, ax=ax2)
cbar.set_label("Compressed Frame Size (bytes)", fontsize=11)

ax2.set_title("Opus Encoding Cycles per Frame — Colored by Output Packet Size", fontsize=13)
ax2.set_xlabel("Frame", fontsize=11)
ax2.set_ylabel("Encode Cycles", fontsize=11)
ax2.grid(True, linestyle="--", alpha=0.4)
fig2.tight_layout()

plt.show()
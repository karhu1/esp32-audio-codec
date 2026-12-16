#!/usr/bin/env python3
"""Make figures from results/results.jsonl (written by run_sweeps.py).

usage: plots.py [results.jsonl] [-o plots/] [--note "workload description"]
"""
import argparse, json, os
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# Validated categorical slots (light mode), in fixed order.
SLOT = ["#257de0", "#f47230", "#00b894", "#f2a600", "#ee7fac", "#008a17", "#6a4ce2", "#ec4647"]
TXT, TXT2, GRID = "#191919", "#666666", "#e6e6e6"
WCOL = {1: SLOT[0], 2: SLOT[1], 4: SLOT[2]}

plt.rcParams.update({
    "font.size": 10, "axes.edgecolor": "#bdbdbd", "axes.labelcolor": TXT, "xtick.color": TXT2,
    "ytick.color": TXT2, "axes.titlesize": 11, "axes.titleweight": "bold", "axes.titlecolor": TXT,
    "axes.spines.top": False, "axes.spines.right": False, "axes.grid": True, "grid.color": GRID,
    "grid.linewidth": 0.8, "axes.axisbelow": True, "legend.frameon": False, "figure.dpi": 150,
})

SIM_NOTE = ("SIMULATED, not measured: trace-driven timing model; latencies, cache and predictor "
            "parameters are assumptions (see README).")


def load(path):
    rows = [json.loads(l) for l in open(path)]
    return rows


def pick(rows, wl, exp, **kw):
    out = [r for r in rows if r["workload"] == wl and r["exp"] == exp and all(r.get(k) == v for k, v in kw.items())]
    return out


def one(rows, wl, exp, **kw):
    m = pick(rows, wl, exp, **kw)
    assert len(m) == 1, (wl, exp, kw, len(m))
    return m[0]


def footer(fig, note):
    fig.text(0.01, 0.01, SIM_NOTE + "\n" + note, fontsize=7.5, color=TXT2, ha="left", va="bottom")


def rob_for(w):
    return 64 if w <= 2 else 128


# ---------------------------------------------------------------- fig 1
def fig_cpi_stack(rows, out, note, seconds=1.0):
    parts = [("base", "Issue (1 per instruction)"), ("icache", "I-cache miss (flash)"),
             ("branch", "Branch mispredict"), ("taken_bubble", "Taken-branch bubble"),
             ("load_use", "Load-use"), ("mul_dep", "Multiply dependency"), ("div", "Divide")]
    colors = ["#c9c9c9"] + SLOT[1:7]
    bars = []
    for wl in ("encode", "decode"):
        b = one(rows, wl, "base")
        f = one(rows, wl, "ic_base", ic_miss=100)
        bars.append((f"{wl.capitalize()}\ncode in IRAM", b))
        bars.append((f"{wl.capitalize()}\ncode in flash\n(16 KB cache, 100-cyc miss)", f))
    fig, ax = plt.subplots(figsize=(9, 4.6))
    y = list(range(len(bars)))[::-1]
    for yi, (label, r) in zip(y, bars):
        left = 0.0
        n = r["insts"]
        for (k, _), c in zip(parts, colors):
            v = r["stack"].get(k, 0) / n
            if v <= 0:
                continue
            ax.barh(yi, v, left=left, color=c, height=0.62, edgecolor="white", linewidth=2)
            left += v
        mhz = r["cycles"] / 1e6 / seconds  # cycles per second of audio
        ax.text(left + 0.01, yi, f"CPI {r['cpi']:.2f}  ·  ≈{mhz:.0f} MHz needed for real time",
                va="center", fontsize=9, color=TXT)
    ax.set_yticks(y, [b[0] for b in bars], fontsize=8.5)
    ax.set_xlabel("Cycles per instruction (CPI)")
    ax.set_xlim(0, 2.3)
    ax.grid(axis="y", visible=False)
    ax.set_title("Where the in-order MCU core spends its cycles (single-issue, static branch prediction)",
                 loc="left")
    handles = [plt.Rectangle((0, 0), 1, 1, color=c) for c in colors]
    ax.legend(handles, [p[1] for p in parts], ncol=4, loc="upper center", bbox_to_anchor=(0.5, -0.17),
              fontsize=8)
    fig.subplots_adjust(left=0.2, right=0.98, top=0.9, bottom=0.33)
    footer(fig, note)
    fig.savefig(os.path.join(out, "fig1_inorder_cpi_stack.png"))
    plt.close(fig)


# ---------------------------------------------------------------- fig 2
def fig_rob_sweep(rows, out, note):
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.6), sharey=True)
    for ax, wl in zip(axes, ("encode", "decode")):
        base = one(rows, wl, "base")
        for w in (1, 2, 4):
            rs = sorted(pick(rows, wl, "ooo_rob", W=w), key=lambda r: r["rob"])
            xs = [r["rob"] for r in rs]
            ys = [base["cycles"] / r["cycles"] for r in rs]
            ax.plot(xs, ys, color=WCOL[w], lw=2, marker="o", ms=5, mec="white", mew=1, zorder=3)
            ax.text(xs[-1] * 1.12, ys[-1], f"OoO {w}-wide\n{ys[-1]:.2f}×", color=TXT, fontsize=8, va="center",
                    bbox=dict(boxstyle="square,pad=0.1", fc="white", ec="none"), zorder=4)
            bound = w * base["cpi"]
            ax.axhline(bound, color=WCOL[w], lw=1, ls=(0, (4, 3)), zorder=2)
            ax.annotate(f"bound {w}·CPI = {bound:.2f}×", (22, bound), xytext=(0, 4), textcoords="offset points",
                        fontsize=7.5, color=TXT2, va="bottom", ha="left",
                        bbox=dict(boxstyle="square,pad=0.1", fc="white", ec="none"))
        ax.set_xscale("log", base=2)
        ax.set_xticks([4, 8, 16, 32, 64, 128, 256, 512], ["4", "8", "16", "32", "64", "128", "256", "512"])
        ax.set_xlim(3.5, 1500)
        ax.set_xlabel("Reorder buffer (ROB) entries")
        ax.set_title(f"Opus {wl}", loc="left")
    axes[0].set_ylabel("Speedup vs in-order MCU core (×)")
    axes[0].set_ylim(0, None)
    fig.suptitle("Out-of-order speedup vs window size (gshare predictor, code in IRAM)",
                 x=0.01, ha="left", fontsize=11, fontweight="bold", color=TXT)
    fig.subplots_adjust(left=0.07, right=0.97, top=0.85, bottom=0.24, wspace=0.08)
    footer(fig, note + "  Dashed: analytic upper bound W × measured in-order CPI.")
    fig.savefig(os.path.join(out, "fig2_ooo_rob_sweep.png"))
    plt.close(fig)


# ---------------------------------------------------------------- fig 3
def fig_width_vs_ooo(rows, out, note):
    cats = ["In-order\nW-wide", "Out-of-order\nW-wide\n(ROB 64/128)", "OoO W-wide\nROB 512 +\nperfect BP",
            "Analytic bound\nW × CPI"]
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.8), sharey=True)
    for ax, wl in zip(axes, ("encode", "decode")):
        base = one(rows, wl, "base")
        bw = 0.26
        for j, w in enumerate((1, 2, 4)):
            ino = base if w == 1 else one(rows, wl, "inorder_wide", W=w)
            if w == 1:
                ino = one(rows, wl, "inorder_bp")
            vals = [base["cycles"] / ino["cycles"],
                    base["cycles"] / one(rows, wl, "ooo_rob", W=w, rob=rob_for(w))["cycles"],
                    base["cycles"] / one(rows, wl, "ooo_perfbp", W=w)["cycles"],
                    w * base["cpi"]]
            xs = [i + (j - 1) * bw for i in range(len(cats))]
            for i, (x, v) in enumerate(zip(xs, vals)):
                ax.bar(x, v, width=bw - 0.03, color=WCOL[w], hatch="///" if i == 3 else None,
                       edgecolor="white" if i < 3 else WCOL[w], linewidth=0 if i < 3 else 0.8,
                       alpha=1.0 if i < 3 else 0.35, label=f"W = {w}" if i == 0 else None)
                ax.text(x, v + 0.06, f"{v:.2f}", ha="center", fontsize=7.5, color=TXT)
        ax.axhline(1, color=TXT2, lw=1)
        df = one(rows, wl, "dataflow")
        ax.set_ylim(0, 5.6)
        ax.text(0.98, 0.98, f"Dataflow limit (infinite width,\nperfect prediction): {base['cycles']/df['cycles']:.0f}×",
                transform=ax.transAxes, ha="right", va="top", fontsize=8, color=TXT2)
        ax.set_xticks(range(len(cats)), cats, fontsize=8)
        ax.grid(axis="x", visible=False)
        ax.set_title(f"Opus {wl}", loc="left")
    axes[0].set_ylabel("Speedup vs in-order MCU core (×)")
    axes[0].legend(loc="upper left", fontsize=8.5)
    fig.suptitle("How much comes from width, and how much from out-of-order scheduling?",
                 x=0.01, ha="left", fontsize=11, fontweight="bold", color=TXT)
    fig.subplots_adjust(left=0.07, right=0.98, top=0.86, bottom=0.28, wspace=0.06)
    footer(fig, note + "\nBaseline = single-issue in-order core, static BTFN prediction. The in-order W=1 bar only swaps in a gshare predictor.")
    fig.savefig(os.path.join(out, "fig3_width_vs_ooo.png"))
    plt.close(fig)


# ---------------------------------------------------------------- fig 4
def fig_icache(rows, out, note):
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.4), sharey=True)
    for ax, wl in zip(axes, ("encode", "decode")):
        base0 = one(rows, wl, "base")
        for w in (1, 2, 4):
            xs, ys = [0], [base0["cycles"] / one(rows, wl, "ooo_rob", W=w, rob=rob_for(w))["cycles"]]
            for r in sorted(pick(rows, wl, "ic_ooo", W=w), key=lambda r: r["ic_miss"]):
                b = one(rows, wl, "ic_base", ic_miss=r["ic_miss"])
                xs.append(r["ic_miss"]); ys.append(b["cycles"] / r["cycles"])
            ax.plot(xs, ys, color=WCOL[w], lw=2, marker="o", ms=5, mec="white", mew=1)
            ax.text(xs[-1] + 6, ys[-1], f"{w}-wide OoO", fontsize=8, va="center", color=TXT)
        ax.set_xlim(-5, 245)
        ax.set_xticks([0, 25, 50, 100, 200], ["0\n(IRAM)", "25", "50", "100", "200"])
        ax.set_xlabel("I-cache miss latency (cycles); 0 = code runs from IRAM")
        ax.set_ylim(0, None)
        ax.set_title(f"Opus {wl}", loc="left")
    axes[0].set_ylabel("OoO speedup over in-order,\nsame memory system (×)")
    fig.suptitle("Instruction-fetch stalls cap what out-of-order execution can recover (16 KB I-cache)",
                 x=0.01, ha="left", fontsize=11, fontweight="bold", color=TXT)
    fig.subplots_adjust(left=0.09, right=0.95, top=0.86, bottom=0.27, wspace=0.06)
    footer(fig, note)
    fig.savefig(os.path.join(out, "fig4_icache_effect.png"))
    plt.close(fig)


def summary_table(rows, out):
    lines = ["workload,config,cycles,cpi,speedup_vs_inorder_mcu"]
    for wl in ("encode", "decode"):
        base = one(rows, wl, "base")
        def add(name, r):
            lines.append(f"{wl},{name},{r['cycles']},{r['cpi']:.4f},{base['cycles']/r['cycles']:.3f}")
        add("inorder W1 static (baseline)", base)
        add("inorder W1 gshare", one(rows, wl, "inorder_bp"))
        for w in (2, 4):
            add(f"inorder W{w} gshare", one(rows, wl, "inorder_wide", W=w))
        for w in (1, 2, 4):
            add(f"ooo W{w} rob{rob_for(w)} gshare", one(rows, wl, "ooo_rob", W=w, rob=rob_for(w)))
            add(f"ooo W{w} rob512 perfectBP", one(rows, wl, "ooo_perfbp", W=w))
        add("dataflow limit", one(rows, wl, "dataflow"))
    with open(os.path.join(out, "summary.csv"), "w") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines))


def main():
    ap = argparse.ArgumentParser()
    here = os.path.dirname(os.path.abspath(__file__))
    ap.add_argument("results", nargs="?", default=os.path.join(here, "results", "results.jsonl"))
    ap.add_argument("-o", default=os.path.join(here, "plots"))
    ap.add_argument("--note", default="Workload: Opus 1.5.2 fixed-point, RV32IM, 16 kHz mono, complexity 5, "
                                      "24 kb/s, 1 s of synthetic speech-like input.")
    ap.add_argument("--seconds", type=float, default=1.0, help="audio duration covered by the traces")
    a = ap.parse_args()
    os.makedirs(a.o, exist_ok=True)
    rows = load(a.results)
    fig_cpi_stack(rows, a.o, a.note, a.seconds)
    fig_rob_sweep(rows, a.o, a.note)
    fig_width_vs_ooo(rows, a.o, a.note)
    fig_icache(rows, a.o, a.note)
    summary_table(rows, a.o)


if __name__ == "__main__":
    main()

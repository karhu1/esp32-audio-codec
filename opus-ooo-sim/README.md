# opus-ooo-sim: in-order vs out-of-order timing models for the Opus codec

A lightweight alternative to gem5 for one question: *how much faster would Opus run
if the microcontroller's in-order core were replaced by an out-of-order (OoO) core,
with everything else unchanged?*

**Everything this produces is simulated, not measured.** The latencies, cache and
branch-predictor settings are assumptions (table below). Use the results to compare
designs with each other, and calibrate the in-order model against a real board
before quoting absolute numbers.

## What it does

1. **Builds the real workload.** Clones libopus 1.5.2 and builds it in fixed-point
   mode for bare-metal RV32IM, together with a harness that encodes and then decodes
   a test signal in 20 ms frames.
2. **Captures a trace.** `emu/rvemu` is a small RV32IM emulator. It runs the binary
   and records every instruction in the encode and decode regions: its PC, class,
   source and destination registers, memory address, and whether a branch was taken.
3. **Checks the emulator.** The same harness is also compiled natively.
   `run_all.sh` stops unless the emulated RISC-V run produces bit-identical packets
   and decoded audio (compared by hash).
4. **Runs the timing models.** `sim/tsim` replays the trace through three models that
   share one front end (fetch groups, fetch queue, I-cache, branch predictor) and the
   same execution latencies:
   - `inorder`: a W-wide in-order scoreboard pipeline. W=1 is MCU-like, roughly an
     ESP32-C3. It also produces a CPI stack showing where the stall cycles go.
   - `ooo`: a W-wide out-of-order core with a ROB, a per-cycle functional-unit
     calendar, store-to-load forwarding, and memory dependence prediction that is
     always right.
   - `dataflow`: the critical-path limit, with infinite width and window and perfect
     prediction and fetch.
5. **Sweeps and plots.** `run_sweeps.py` runs about 100 configurations and
   `plots.py` draws four figures plus `summary.csv`.

## Quick start (Apple Silicon Mac with Docker Desktop)

```bash
cd opus-ooo-sim
docker build -t opus-ooo-sim .                       # ~3-5 min, native arm64 image
docker run --rm -v "$PWD":/work opus-ooo-sim         # ~2-5 min; plots land in ./plots/<run-name>/
```

To change the workload, set environment variables:

```bash
docker run --rm -v "$PWD":/work -e COMPLEXITY=10 -e BITRATE=32000 opus-ooo-sim
docker run --rm -v "$PWD":/work -e RATE=48000 -e DURATION=0.5 opus-ooo-sim
docker run --rm -v "$PWD":/work -e WAV=/work/my_speech_16k.wav opus-ooo-sim   # real 16-bit mono recording
```

Traces take about 16 bytes per instruction, roughly 2 GB for 1 s of 16 kHz encoding at
complexity 5. They are deleted after each run unless you set `KEEP_TRACES=1`.

To try a single configuration by hand:

```bash
./sim/tsim traces/NAME_enc.trc model=ooo W=2 rob=64 bp=gshare ic_kb=16 ic_miss=100
```

## Model parameters (all assumptions; override with `key=value`)

| Parameter | Default | Meaning |
|---|---|---|
| `W` | 1 | fetch / issue / retire width |
| `rob` | 64 | ROB entries (`ooo` only) |
| `bp` | `static` | `static` (backward taken, forward not taken), `bimodal`, `gshare`, `perfect` |
| `bp_bits` | 12 | predictor table index bits (gshare history length) |
| `ras` | 1 | returns predicted by a return-address stack |
| `fe_depth` | 1 in-order / 3 OoO | fetch-to-issue (or fetch-to-dispatch) stages; sets the mispredict refill cost |
| `redirect` | 1 | extra cycles after a mispredicted branch resolves |
| `taken_bubble` | 1 in-order / 0 OoO | lost fetch cycles after a correctly predicted taken branch (the OoO core is assumed to have a BTB) |
| `ic_kb`, `ic_assoc`, `ic_line`, `ic_miss` | 0 (= code in IRAM), 4, 32, 100 | I-cache in front of flash; `ic_miss` is the fill latency in cycles |
| `lat_ld` | 2 | load-to-use latency (data in internal SRAM; there is no D-cache model) |
| `lat_mul` / `lat_div` | 2 / 17 | multiply (pipelined) and divide (unpipelined) latencies |
| `div_blocking` | 1 | in-order core stalls the whole pipeline on a divide |
| `lsu`, `muls` | 1 (2 if W≥4), 1 | load/store ports and multipliers |

Both models use the **same** latencies and memory system. The differences in the plots
therefore come only from issue width, out-of-order scheduling, window size, and branch
prediction.

## Figures

- `fig1_inorder_cpi_stack.png`: where the in-order core's cycles go, with code in IRAM
  and with code in flash behind a 16 KB cache. Includes the clock rate needed for
  real-time encoding or decoding.
- `fig2_ooo_rob_sweep.png`: OoO speedup against ROB size for widths 1, 2 and 4. Dashed
  lines show the analytic bound W × CPI_inorder.
- `fig3_width_vs_ooo.png`: splits the speedup into the part from a wider in-order core
  and the part from out-of-order scheduling, and compares both with the analytic bound
  and the dataflow limit.
- `fig4_icache_effect.png`: how instruction-fetch stalls from flash shrink the OoO
  advantage as the I-cache miss latency grows.

## Calibrating against your board

1. Measure cycles per frame on the real chip with the same Opus settings. Use
   `esp_cpu_get_cycle_count()` around `opus_encode`, pin the task to one core, and
   average over many frames.
2. Adjust the in-order parameters (`ic_miss`, `ic_kb`, `lat_ld`, `taken_bubble`, `bp`)
   until `model=inorder W=1` reproduces your measured cycles per frame. The best match
   is a board with the same ISA, such as an ESP32-C3 or C6.
3. Keep those memory and latency settings when you run the OoO configurations. The
   projected speedups then answer "this chip with an OoO core".

## Limitations: read before quoting numbers

- **ISA.** The workload is RV32IM. The ESP32-C3 is RV32IMC, and compressed
  instructions shrink code by about 25-30%, which lowers I-cache pressure. The original
  ESP32 and the S3 are Xtensa LX6/LX7, which have zero-overhead loops and MAC
  instructions that this model doesn't capture.
- **The OoO model is optimistic.** Memory disambiguation is always right, physical
  registers and issue queue are unlimited, there is no D-cache, and the BTB is perfect.
  Treat the OoO curves as an *upper-leaning estimate*. The analytic bound and the
  dataflow limit are hard ceilings.
- **The in-order parameters are not validated** against any specific Espressif core
  (see calibration above).
- **Generic C only.** This is plain libopus with no platform-specific assembly, so it
  is not Espressif's tuned build. There are no interrupts or RTOS activity, and the
  default input is a synthetic speech-like signal rather than recorded speech.

## Layout

```
Dockerfile, run_all.sh   one-command pipeline
workload/                harness.c, crt0.S, link.ld, gen_pcm.py, build.sh
emu/rvemu.c              RV32IM emulator that writes traces
sim/tsim.c, sim/trace.h  timing models
run_sweeps.py, plots.py  experiments and figures
example_results/         the run these figures came from (1 s, 16 kHz, complexity 5, 24 kb/s)
```

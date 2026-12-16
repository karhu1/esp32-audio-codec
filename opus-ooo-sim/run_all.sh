#!/usr/bin/env bash
# End-to-end: fetch Opus, build RV32IM workload, trace it, cross-check against a
# native build, run the timing-model sweeps, and draw the plots.
#
#   ./run_all.sh                      # defaults: 16 kHz, complexity 5, 24 kb/s, 1 s
#   COMPLEXITY=10 BITRATE=32000 RATE=48000 DURATION=0.5 ./run_all.sh
#   WAV=speech16k.wav ./run_all.sh    # use a real 16-bit mono recording
set -euo pipefail
cd "$(dirname "$0")"
COMPLEXITY="${COMPLEXITY:-5}"; BITRATE="${BITRATE:-24000}"; RATE="${RATE:-16000}"; DURATION="${DURATION:-1}"
NAME="opus$((RATE/1000))k_c${COMPLEXITY}_b$((BITRATE/1000))"
JOBS="${JOBS:-$(nproc 2>/dev/null || sysctl -n hw.ncpu)}"

[ -d opus ] || git clone -q --depth 1 --branch v1.5.2 https://github.com/xiph/opus.git opus

echo "== building workload ($NAME)"
COMPLEXITY=$COMPLEXITY BITRATE=$BITRATE RATE=$RATE DURATION=$DURATION OPUS_DIR="$PWD/opus" ./workload/build.sh >/dev/null

echo "== building emulator and timing simulator"
cc -O2 -Wall -o emu/rvemu emu/rvemu.c
cc -O3 -Wall -o sim/tsim sim/tsim.c

echo "== tracing (writes ~16 bytes per instruction; ~2 GB for the default encode run)"
mkdir -p traces results plots
EMU_OUT=$(./emu/rvemu workload/build/opus_rv32.elf "traces/$NAME")
NATIVE_OUT=$(./workload/build/opus_native)
echo "   emulator: $EMU_OUT"
echo "   native  : $NATIVE_OUT"
if [ "$EMU_OUT" != "$NATIVE_OUT" ]; then
  echo "ERROR: emulated RISC-V output differs from native build - emulator bug, traces not trustworthy" >&2
  exit 1
fi
echo "   outputs match bit-for-bit"

echo "== running timing-model sweeps"
python3 run_sweeps.py "traces/$NAME" -j "$JOBS" -o "results/$NAME.jsonl"

echo "== plotting"
python3 plots.py "results/$NAME.jsonl" -o "plots/$NAME" --seconds "$DURATION" \
  --note "Workload: Opus 1.5.2 fixed-point, RV32IM, ${RATE} Hz mono, complexity ${COMPLEXITY}, ${BITRATE} b/s, ${DURATION} s of ${WAV:-synthetic speech-like} input."
echo "done: plots/$NAME/"
[ "${KEEP_TRACES:-0}" = 1 ] || rm -f "traces/${NAME}"_*.trc

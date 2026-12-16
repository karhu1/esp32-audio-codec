#!/usr/bin/env bash
# Build the Opus workload for bare-metal RV32IM, plus a native host build used
# to cross-check the emulator.  Usage:
#   OPUS_DIR=/path/to/opus COMPLEXITY=5 BITRATE=24000 RATE=16000 DURATION=1 ./build.sh
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
OPUS_DIR="${OPUS_DIR:-$HERE/../opus}"
OUT="${OUT:-$HERE/build}"
COMPLEXITY="${COMPLEXITY:-5}"; BITRATE="${BITRATE:-24000}"
RATE="${RATE:-16000}"; DURATION="${DURATION:-1}"
OPT="${OPT:--O2}"
CROSS="${CROSS:-riscv64-unknown-elf-}"
mkdir -p "$OUT"

python3 "$HERE/gen_pcm.py" --rate "$RATE" --seconds "$DURATION" ${WAV:+--wav "$WAV"} -o "$OUT/pcm_data.h"

SRCS=$(cd "$OPUS_DIR" && make -s -f - print <<'EOF'
include celt_sources.mk
include silk_sources.mk
include opus_sources.mk
print:
	@echo $(CELT_SOURCES) $(SILK_SOURCES) $(SILK_SOURCES_FIXED) $(OPUS_SOURCES)
EOF
)
DEFS="-DOPUS_BUILD -DFIXED_POINT -DDISABLE_FLOAT_API -DVAR_ARRAYS -DHAVE_LRINT=0 \
      -DOPUS_COMPLEXITY=$COMPLEXITY -DOPUS_BITRATE=$BITRATE"
INCS="-I$OPUS_DIR/include -I$OPUS_DIR/celt -I$OPUS_DIR/silk -I$OPUS_DIR/silk/fixed -I$OPUS_DIR/src -I$OUT"

# ---- RV32IM bare metal (ESP32-C3 is RV32IMC; we omit C to keep the decoder simple) ----
RVFLAGS="-march=rv32im -mabi=ilp32 $OPT -ffunction-sections -fdata-sections -fno-common --specs=picolibc.specs"
objs=()
mkdir -p "$OUT/rv"
for s in $SRCS; do
  o="$OUT/rv/$(echo "$s" | tr '/' '_' ).o"
  "${CROSS}gcc" $RVFLAGS $DEFS $INCS -c "$OPUS_DIR/$s" -o "$o" &
  objs+=("$o")
  while [ "$(jobs -r | wc -l)" -ge "$(nproc)" ]; do sleep 0.05; done
done
wait
"${CROSS}gcc" $RVFLAGS $DEFS $INCS -DTARGET_RV -c "$HERE/harness.c" -o "$OUT/rv/harness.o"
"${CROSS}gcc" $RVFLAGS -c "$HERE/crt0.S" -o "$OUT/rv/crt0.o"
"${CROSS}gcc" $RVFLAGS -nostartfiles -T "$HERE/link.ld" -Wl,--gc-sections \
   "$OUT/rv/crt0.o" "$OUT/rv/harness.o" "${objs[@]}" -lc -lgcc -o "$OUT/opus_rv32.elf"
"${CROSS}size" "$OUT/opus_rv32.elf"
"${CROSS}nm" -n -S --defined-only "$OUT/opus_rv32.elf" > "$OUT/opus_rv32.syms"

# ---- native host build (reference output) ----
cc $OPT $DEFS $INCS $(for s in $SRCS; do echo "$OPUS_DIR/$s"; done) "$HERE/harness.c" -lm -o "$OUT/opus_native"
echo "built $OUT/opus_rv32.elf and $OUT/opus_native"

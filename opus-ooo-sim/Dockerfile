# Runs natively on Apple Silicon (arm64) and on x86-64.
FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      gcc libc6-dev make git ca-certificates python3 python3-matplotlib \
      gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf picolibc-riscv64-unknown-elf \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work
CMD ["./run_all.sh"]

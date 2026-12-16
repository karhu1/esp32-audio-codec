/* Opus encode + decode harness.
 * Built two ways:
 *   - bare-metal RV32IM for the trace emulator (TARGET_RV defined)
 *   - natively on the host, to cross-check that the emulator computes the
 *     same packets bit-for-bit (fixed-point Opus is deterministic).
 * Region markers tell the emulator which instructions to trace.
 */
#include <opus.h>
#include <string.h>
#include "pcm_data.h"

#ifndef OPUS_COMPLEXITY
#define OPUS_COMPLEXITY 5
#endif
#ifndef OPUS_BITRATE
#define OPUS_BITRATE 24000
#endif
#ifndef OPUS_APP
#define OPUS_APP OPUS_APPLICATION_VOIP
#endif

#define FRAME   (PCM_RATE / 50)          /* 20 ms frames */
#define NFRAMES (PCM_LEN / FRAME)
#define MAXPKT  1275

static unsigned char enc_mem[48 * 1024] __attribute__((aligned(16)));
static unsigned char dec_mem[32 * 1024] __attribute__((aligned(16)));
static unsigned char packets[NFRAMES][MAXPKT];
static int pkt_len[NFRAMES];
static short pcm_out[PCM_LEN];

#ifdef TARGET_RV
#define MMIO(a) (*(volatile unsigned *)(a))
#define MARK(x)  (MMIO(0xF0000000u) = (x))
static void putch(char c) { MMIO(0xF0000008u) = (unsigned char)c; }
static void exit_code(unsigned c) { MMIO(0xF0000004u) = c; for (;;) {} }
#else
#include <stdio.h>
#include <stdlib.h>
#define MARK(x) ((void)0)
static void putch(char c) { putchar(c); }
static void exit_code(unsigned c) { exit((int)c); }
#endif

static void puts_(const char *s) { while (*s) putch(*s++); }
static void puthex(unsigned v) {
    for (int i = 28; i >= 0; i -= 4) putch("0123456789abcdef"[(v >> i) & 15]);
}
static void putdec(long long v) {
    char b[24]; int n = 0;
    if (v < 0) { putch('-'); v = -v; }
    do { b[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) putch(b[--n]);
}

static unsigned fnv(unsigned h, const void *p, int n) {
    const unsigned char *c = p;
    for (int i = 0; i < n; i++) { h ^= c[i]; h *= 16777619u; }
    return h;
}

int main(void) {
    int err;
    if (opus_encoder_get_size(1) > (int)sizeof enc_mem || opus_decoder_get_size(1) > (int)sizeof dec_mem) {
        puts_("state buffers too small\n"); exit_code(2);
    }
    OpusEncoder *enc = (OpusEncoder *)enc_mem;
    OpusDecoder *dec = (OpusDecoder *)dec_mem;
    err = opus_encoder_init(enc, PCM_RATE, 1, OPUS_APP);
    if (err != OPUS_OK) { puts_("enc init fail\n"); exit_code(3); }
    opus_encoder_ctl(enc, OPUS_SET_BITRATE(OPUS_BITRATE));
    opus_encoder_ctl(enc, OPUS_SET_COMPLEXITY(OPUS_COMPLEXITY));
    err = opus_decoder_init(dec, PCM_RATE, 1);
    if (err != OPUS_OK) { puts_("dec init fail\n"); exit_code(4); }

    MARK(1);                                   /* ---- encode region ---- */
    for (int f = 0; f < NFRAMES; f++) {
        pkt_len[f] = opus_encode(enc, &pcm_in[f * FRAME], FRAME, packets[f], MAXPKT);
    }
    MARK(2);
    MARK(3);                                   /* ---- decode region ---- */
    for (int f = 0; f < NFRAMES; f++) {
        int n = opus_decode(dec, packets[f], pkt_len[f], &pcm_out[f * FRAME], FRAME, 0);
        if (n != FRAME) { MARK(4); puts_("decode error\n"); exit_code(6); }
    }
    MARK(4);

    unsigned h = 2166136261u; long long bytes = 0;
    for (int f = 0; f < NFRAMES; f++) {
        if (pkt_len[f] < 0) { puts_("encode error\n"); exit_code(5); }
        h = fnv(h, packets[f], pkt_len[f]); bytes += pkt_len[f];
    }
    unsigned hd = fnv(2166136261u, pcm_out, sizeof pcm_out);
    /* crude quality check: correlation-based SNR proxy, compensating Opus delay */
    long long best = 0; int bestlag = 0;
    for (int lag = 0; lag < 400 && lag < PCM_LEN; lag++) {
        long long c = 0;
        for (int i = 0; i + lag < PCM_LEN; i += 4) c += (long long)pcm_in[i] * pcm_out[i + lag];
        if (c > best) { best = c; bestlag = lag; }
    }
    puts_("frames="); putdec(NFRAMES);
    puts_(" bytes="); putdec(bytes);
    puts_(" pkt_hash="); puthex(h);
    puts_(" pcm_hash="); puthex(hd);
    puts_(" delay="); putdec(bestlag);
    puts_("\n");
    exit_code(0);
    return 0;
}

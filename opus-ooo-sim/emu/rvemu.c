/* rvemu: minimal RV32IM functional emulator that writes a dynamic instruction trace.
 *
 * Memory: flat 32 MiB at address 0.  MMIO at 0xF0000000:
 *   +0 region marker (1=start enc, 2=end enc, 3=start dec, 4=end dec)
 *   +4 exit (value = exit code)
 *   +8 putchar
 * Only instructions executed inside a region are traced: region 1 -> <prefix>_enc.trc,
 * region 3 -> <prefix>_dec.trc.  Record format: see trace.h.
 *
 * usage: rvemu program.elf trace_prefix
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sim/trace.h"

#define MEMSZ (32u << 20)
static uint8_t *mem;
static uint32_t x[32], pc;
static FILE *tf = NULL;
static char prefix[512];
static uint64_t counted[2];
static int region = 0;

static void die(const char *m) { fprintf(stderr, "rvemu: %s (pc=%08x)\n", m, pc); exit(1); }

static uint32_t ld(uint32_t a, int sz) {
    if (a + sz > MEMSZ || a + sz < a) die("load out of range");
    uint32_t v = 0; memcpy(&v, mem + a, sz); return v;
}
static void mmio(uint32_t a, uint32_t v) {
    if (a == 0xF0000000u) {
        if (v == 1 || v == 3) {
            char fn[600]; snprintf(fn, sizeof fn, "%s_%s.trc", prefix, v == 1 ? "enc" : "dec");
            tf = fopen(fn, "wb"); if (!tf) die("cannot open trace");
            region = v;
        } else if (v == 2 || v == 4) {
            if (tf) fclose(tf);
            tf = NULL; region = 0;
        }
    } else if (a == 0xF0000004u) {
        if (tf) fclose(tf);
        fprintf(stderr, "rvemu: exit %u; traced %llu enc + %llu dec instructions\n", v,
                (unsigned long long)counted[0], (unsigned long long)counted[1]);
        exit((int)v);
    } else if (a == 0xF0000008u) {
        fputc((int)v, stdout); fflush(stdout);
    } else die("bad mmio");
}
static void st(uint32_t a, uint32_t v, int sz) {
    if (a >= 0xF0000000u) { mmio(a, v); return; }
    if (a + sz > MEMSZ || a + sz < a) die("store out of range");
    memcpy(mem + a, &v, sz);
}

static void load_elf(const char *fn) {
    FILE *f = fopen(fn, "rb"); if (!f) die("cannot open elf");
    uint8_t eh[52]; if (fread(eh, 1, 52, f) != 52 || memcmp(eh, "\x7f" "ELF", 4) || eh[4] != 1) die("not ELF32");
    uint32_t entry, phoff; uint16_t phentsize, phnum;
    memcpy(&entry, eh + 24, 4); memcpy(&phoff, eh + 28, 4);
    memcpy(&phentsize, eh + 42, 2); memcpy(&phnum, eh + 44, 2);
    for (int i = 0; i < phnum; i++) {
        uint32_t ph[8];
        fseek(f, phoff + i * phentsize, SEEK_SET);
        if (fread(ph, 4, 8, f) != 8) die("bad phdr");
        if (ph[0] != 1) continue;                 /* PT_LOAD */
        uint32_t off = ph[1], vaddr = ph[2], filesz = ph[4], memsz = ph[5];
        if (vaddr + memsz > MEMSZ) die("segment out of range");
        fseek(f, off, SEEK_SET);
        if (fread(mem + vaddr, 1, filesz, f) != filesz) die("short read");
    }
    fclose(f);
    pc = entry;
}

static inline int32_t sext(uint32_t v, int bits) { return (int32_t)(v << (32 - bits)) >> (32 - bits); }

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: rvemu prog.elf trace_prefix\n"); return 2; }
    mem = calloc(1, MEMSZ); if (!mem) die("oom");
    snprintf(prefix, sizeof prefix, "%s", argv[2]);
    load_elf(argv[1]);
    uint64_t steps = 0;
    for (;;) {
        uint32_t in = ld(pc, 4);
        uint32_t op = in & 0x7f, rd = (in >> 7) & 31, f3 = (in >> 12) & 7, r1 = (in >> 15) & 31,
                 r2 = (in >> 20) & 31, f7 = in >> 25;
        uint32_t a = x[r1], b = x[r2], npc = pc + 4, res = 0;
        int wr = 0;
        trec_t t = {0};
        t.pc = pc; t.cls = C_ALU;
        switch (op) {
        case 0x37: res = in & 0xfffff000u; wr = 1; r1 = 0; r2 = 0; break;               /* LUI */
        case 0x17: res = pc + (in & 0xfffff000u); wr = 1; r1 = 0; r2 = 0; break;        /* AUIPC */
        case 0x6f: {                                                                     /* JAL */
            int32_t imm = sext(((in >> 31) << 20) | (((in >> 12) & 0xff) << 12) | (((in >> 20) & 1) << 11) | (((in >> 21) & 0x3ff) << 1), 21);
            res = pc + 4; wr = 1; npc = pc + imm; r1 = 0; r2 = 0;
            t.cls = C_JAL; t.addr = npc; t.flags |= F_TAKEN | ((rd == 1 || rd == 5) ? F_CALL : 0);
            break; }
        case 0x67: {                                                                     /* JALR */
            int32_t imm = sext(in >> 20, 12);
            res = pc + 4; wr = 1; npc = (a + imm) & ~1u; r2 = 0;
            t.cls = C_JALR; t.addr = npc; t.flags |= F_TAKEN;
            if (rd == 1 || rd == 5) t.flags |= F_CALL;
            else if (rd == 0 && (r1 == 1 || r1 == 5)) t.flags |= F_RET;
            break; }
        case 0x63: {                                                                     /* branches */
            int32_t imm = sext(((in >> 31) << 12) | (((in >> 7) & 1) << 11) | (((in >> 25) & 0x3f) << 5) | (((in >> 8) & 0xf) << 1), 13);
            int tk;
            switch (f3) {
            case 0: tk = a == b; break; case 1: tk = a != b; break;
            case 4: tk = (int32_t)a < (int32_t)b; break; case 5: tk = (int32_t)a >= (int32_t)b; break;
            case 6: tk = a < b; break; case 7: tk = a >= b; break; default: die("bad branch"); tk = 0;
            }
            t.cls = C_BR; t.addr = pc + imm; rd = 0;
            if (tk) { npc = pc + imm; t.flags |= F_TAKEN; }
            break; }
        case 0x03: {                                                                     /* loads */
            uint32_t ea = a + sext(in >> 20, 12);
            switch (f3) {
            case 0: res = (uint32_t)(int8_t)ld(ea, 1); t.flags |= 0 << 4; break;
            case 1: res = (uint32_t)(int16_t)ld(ea, 2); t.flags |= 1 << 4; break;
            case 2: res = ld(ea, 4); t.flags |= 2 << 4; break;
            case 4: res = ld(ea, 1); t.flags |= 0 << 4; break;
            case 5: res = ld(ea, 2); t.flags |= 1 << 4; break;
            default: die("bad load");
            }
            wr = 1; r2 = 0; t.cls = C_LD; t.addr = ea; break; }
        case 0x23: {                                                                     /* stores */
            uint32_t ea = a + sext(((in >> 25) << 5) | ((in >> 7) & 31), 12);
            int sz = f3 == 0 ? 1 : f3 == 1 ? 2 : 4;
            st(ea, b, sz); rd = 0; t.cls = C_ST; t.addr = ea; t.flags |= (f3 & 3) << 4; break; }
        case 0x13: {                                                                     /* OP-IMM */
            int32_t imm = sext(in >> 20, 12); uint32_t sh = r2;
            switch (f3) {
            case 0: res = a + imm; break; case 2: res = (int32_t)a < imm; break;
            case 3: res = a < (uint32_t)imm; break; case 4: res = a ^ imm; break;
            case 6: res = a | imm; break; case 7: res = a & imm; break;
            case 1: res = a << sh; break;
            case 5: res = (f7 & 0x20) ? (uint32_t)((int32_t)a >> sh) : a >> sh; break;
            }
            wr = 1; r2 = 0; break; }
        case 0x33:                                                                       /* OP */
            if (f7 == 1) {                                                               /* M extension */
                int64_t sa = (int32_t)a, sb = (int32_t)b;
                switch (f3) {
                case 0: res = a * b; t.cls = C_MUL; break;
                case 1: res = (uint32_t)((sa * sb) >> 32); t.cls = C_MUL; break;
                case 2: res = (uint32_t)((sa * (int64_t)(uint64_t)b) >> 32); t.cls = C_MUL; break;
                case 3: res = (uint32_t)(((uint64_t)a * b) >> 32); t.cls = C_MUL; break;
                case 4: res = b == 0 ? 0xffffffffu : ((int32_t)a == INT32_MIN && (int32_t)b == -1) ? a : (uint32_t)((int32_t)a / (int32_t)b); t.cls = C_DIV; break;
                case 5: res = b == 0 ? 0xffffffffu : a / b; t.cls = C_DIV; break;
                case 6: res = b == 0 ? a : ((int32_t)a == INT32_MIN && (int32_t)b == -1) ? 0 : (uint32_t)((int32_t)a % (int32_t)b); t.cls = C_DIV; break;
                case 7: res = b == 0 ? a : a % b; t.cls = C_DIV; break;
                }
            } else {
                switch (f3) {
                case 0: res = (f7 & 0x20) ? a - b : a + b; break;
                case 1: res = a << (b & 31); break;
                case 2: res = (int32_t)a < (int32_t)b; break;
                case 3: res = a < b; break;
                case 4: res = a ^ b; break;
                case 5: res = (f7 & 0x20) ? (uint32_t)((int32_t)a >> (b & 31)) : a >> (b & 31); break;
                case 6: res = a | b; break;
                case 7: res = a & b; break;
                }
            }
            wr = 1; break;
        case 0x0f: t.cls = C_OTHER; rd = r1 = r2 = 0; break;                             /* FENCE */
        case 0x73: t.cls = C_OTHER; rd = r1 = r2 = 0; break;                             /* ECALL/CSR: ignored */
        default: die("illegal instruction");
        }
        if (wr && rd) x[rd] = res; else rd = 0;
        if (tf) {
            t.rd = rd; t.rs1 = r1; t.rs2 = r2;
            fwrite(&t, sizeof t, 1, tf);
            counted[region == 3]++;
        }
        pc = npc;
        if (++steps > 20000000000ull) die("step limit");
    }
}

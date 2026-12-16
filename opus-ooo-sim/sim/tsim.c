/* tsim: trace-driven timing models for in-order vs out-of-order cores.
 *
 *   tsim TRACE.trc key=value ...       -> prints one JSON line of results
 *
 * Models (model=...):
 *   inorder  : W-wide in-order scoreboard pipeline (W=1 ~ MCU core like ESP32-C3)
 *   ooo      : W-wide out-of-order core with ROB, FU calendar, perfect memory
 *              disambiguation + store-to-load forwarding
 *   dataflow : critical path only (infinite width/ROB, perfect BP and fetch)
 *
 * Both inorder and ooo share the same front end (fetch groups, fetch queue,
 * I-cache, branch predictor) and the same execution latencies, so differences
 * come from the scheduling policy, width and window size, not the memory system.
 *
 * All latencies and cache parameters are ASSUMPTIONS (see README); change them
 * on the command line.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "trace.h"

typedef uint64_t cyc_t;
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ---------------- configuration ---------------- */
static struct {
    char model[16];
    int W;            /* fetch/issue/retire width */
    int rob;          /* ROB entries (ooo) */
    int fq;           /* fetch queue entries (decoupling) */
    int fe_depth;     /* fetch -> issue/dispatch latency */
    char bp[16];      /* static | bimodal | gshare | perfect */
    int bp_bits;
    int ras;          /* 1: return address stack predicts returns */
    int redirect;     /* extra cycles after a mispredict resolves */
    int taken_bubble; /* fetch bubble after a correctly predicted taken control transfer */
    int ic_kb, ic_assoc, ic_line, ic_miss; /* ic_kb=0 -> perfect I-fetch (code in IRAM) */
    int lat_alu, lat_ld, lat_mul, lat_div;
    int div_blocking; /* in-order: divide stalls the whole pipe */
    int lsu, muls;    /* load/store ports, multipliers */
    long long max_insts;
} cfg;

static void set_defaults(void) {
    strcpy(cfg.model, "inorder");
    cfg.W = 1; cfg.rob = 64; cfg.fq = 0; cfg.fe_depth = -1;
    strcpy(cfg.bp, "static"); cfg.bp_bits = 12; cfg.ras = 1; cfg.redirect = 1; cfg.taken_bubble = -1;
    cfg.ic_kb = 0; cfg.ic_assoc = 4; cfg.ic_line = 32; cfg.ic_miss = 100;
    cfg.lat_alu = 1; cfg.lat_ld = 2; cfg.lat_mul = 2; cfg.lat_div = 17;
    cfg.div_blocking = 1; cfg.lsu = 0; cfg.muls = 1; cfg.max_insts = 0;
}

static void parse_kv(const char *kv) {
    char k[64]; const char *eq = strchr(kv, '=');
    if (!eq) { fprintf(stderr, "bad arg %s\n", kv); exit(2); }
    snprintf(k, sizeof k, "%.*s", (int)(eq - kv), kv); const char *v = eq + 1;
#define I(name) if (!strcmp(k, #name)) { cfg.name = atoi(v); return; }
#define S(name) if (!strcmp(k, #name)) { snprintf(cfg.name, sizeof cfg.name, "%s", v); return; }
    S(model) I(W) I(rob) I(fq) I(fe_depth) S(bp) I(bp_bits) I(ras) I(redirect) I(taken_bubble)
    I(ic_kb) I(ic_assoc) I(ic_line) I(ic_miss) I(lat_alu) I(lat_ld) I(lat_mul) I(lat_div)
    I(div_blocking) I(lsu) I(muls)
    if (!strcmp(k, "max_insts")) { cfg.max_insts = atoll(v); return; }
    fprintf(stderr, "unknown key %s\n", k); exit(2);
}

/* ---------------- I-cache (set-assoc, LRU) ---------------- */
static uint32_t *ic_tag; static uint64_t *ic_lru; static int ic_sets; static uint64_t ic_clock;
static uint64_t ic_acc, ic_misses;
static void ic_init(void) {
    if (!cfg.ic_kb) return;
    int lines = cfg.ic_kb * 1024 / cfg.ic_line; ic_sets = lines / cfg.ic_assoc;
    ic_tag = calloc(lines, 4); ic_lru = calloc(lines, 8);
    for (int i = 0; i < lines; i++) ic_tag[i] = 0xffffffffu;
}
static int ic_access(uint32_t line) { /* returns 1 on miss */
    if (!cfg.ic_kb) return 0;
    ic_acc++;
    int set = line % ic_sets; uint32_t *t = ic_tag + set * cfg.ic_assoc; uint64_t *l = ic_lru + set * cfg.ic_assoc;
    int victim = 0;
    for (int w = 0; w < cfg.ic_assoc; w++) {
        if (t[w] == line) { l[w] = ++ic_clock; return 0; }
        if (l[w] < l[victim]) victim = w;
    }
    t[victim] = line; l[victim] = ++ic_clock; ic_misses++;
    return 1;
}

/* ---------------- branch prediction ---------------- */
static uint8_t *bpt; static uint32_t ghist; static uint64_t n_br, n_mispred, n_jalr_mis;
enum { BP_STATIC, BP_BIMODAL, BP_GSHARE, BP_PERFECT } bpk;
static void bp_init(void) {
    if (!strcmp(cfg.bp, "static")) bpk = BP_STATIC;
    else if (!strcmp(cfg.bp, "bimodal")) bpk = BP_BIMODAL;
    else if (!strcmp(cfg.bp, "gshare")) bpk = BP_GSHARE;
    else if (!strcmp(cfg.bp, "perfect")) bpk = BP_PERFECT;
    else { fprintf(stderr, "bad bp\n"); exit(2); }
    bpt = malloc((size_t)1 << cfg.bp_bits); memset(bpt, 1, (size_t)1 << cfg.bp_bits); /* weakly not-taken */
}
/* returns 1 if the control-flow instruction is mispredicted (needs a redirect after it resolves) */
static int predict(const trec_t *r) {
    int taken = r->flags & F_TAKEN;
    if (r->cls == C_JAL) return 0;                         /* direct: target known at decode */
    if (r->cls == C_JALR) {
        if (bpk == BP_PERFECT) return 0;
        if ((r->flags & F_RET) && cfg.ras) return 0;       /* RAS assumed deep enough */
        n_jalr_mis++; return 1;                            /* indirect jump: no target predictor */
    }
    n_br++;
    int pred;
    uint32_t mask = (1u << cfg.bp_bits) - 1, idx = 0;
    switch (bpk) {
    case BP_PERFECT: return 0;
    case BP_STATIC: pred = r->addr < r->pc; break;         /* backward taken, forward not taken */
    default:
        idx = (r->pc >> 2) & mask;
        if (bpk == BP_GSHARE) idx ^= ghist & mask;
        pred = bpt[idx] >= 2;
        if (taken && bpt[idx] < 3) bpt[idx]++;
        if (!taken && bpt[idx] > 0) bpt[idx]--;
        ghist = (ghist << 1) | (taken ? 1 : 0);
    }
    if (pred != !!taken) { n_mispred++; return 1; }
    return 0;
}

/* ---------------- front end ---------------- */
enum { FE_NONE = 0, FE_ICACHE, FE_REDIRECT, FE_TAKEN, FE_QUEUE };
#define FQMAX 1024
static cyc_t consume_ring[FQMAX];     /* issue (inorder) or dispatch (ooo) time of older instrs */
static struct { cyc_t grp_t; int grp_n; int end_grp; cyc_t next_min; int next_reason; uint32_t cur_line; } fe;
static uint64_t fe_stall[5];          /* cycles the fetch time was pushed, by reason */

static cyc_t fetch(const trec_t *r, uint64_t i, int *reason) {
    cyc_t t = fe.grp_t; *reason = FE_NONE;
    if (fe.grp_n >= cfg.W || fe.end_grp) t = fe.grp_t + 1;
    if (fe.next_min > t) { fe_stall[fe.next_reason] += fe.next_min - t; t = fe.next_min; *reason = fe.next_reason; }
    if (i >= (uint64_t)cfg.fq) {
        cyc_t q = consume_ring[(i - cfg.fq) % FQMAX];
        if (q > t) { fe_stall[FE_QUEUE] += q - t; t = q; if (!*reason) *reason = FE_QUEUE; }
    }
    uint32_t line = r->pc / (cfg.ic_line ? cfg.ic_line : 32);
    if (line != fe.cur_line) {
        fe.cur_line = line;
        if (ic_access(line)) { t += cfg.ic_miss; fe_stall[FE_ICACHE] += cfg.ic_miss; *reason = FE_ICACHE; }
    }
    if (t != fe.grp_t || fe.grp_n >= cfg.W || fe.end_grp) { fe.grp_t = t; fe.grp_n = 0; fe.end_grp = 0; }
    fe.grp_n++;
    fe.next_min = 0; fe.next_reason = FE_NONE;
    return t;
}
/* called after the instruction's resolve time is known */
static void fetch_after(const trec_t *r, int mispred, cyc_t resolve) {
    int ctl = r->cls == C_BR || r->cls == C_JAL || r->cls == C_JALR;
    if (!ctl) return;
    if (mispred) {
        fe.next_min = resolve + cfg.redirect; fe.next_reason = FE_REDIRECT; fe.end_grp = 1;
        fe.cur_line = 0xffffffffu;
    } else if (r->flags & F_TAKEN) {
        fe.end_grp = 1;
        if (cfg.taken_bubble > 0) { fe.next_min = fe.grp_t + 1 + cfg.taken_bubble; fe.next_reason = FE_TAKEN; }
    }
}

/* ---------------- latencies / FU classes ---------------- */
enum { FU_ALU = 0, FU_MUL, FU_LSU, FU_DIV, NFU };
static int fu_of(int cls) {
    switch (cls) { case C_MUL: return FU_MUL; case C_DIV: return FU_DIV;
                   case C_LD: case C_ST: return FU_LSU; default: return FU_ALU; }
}
static int lat_of(int cls) {
    switch (cls) { case C_MUL: return cfg.lat_mul; case C_DIV: return cfg.lat_div; case C_LD: return cfg.lat_ld;
                   default: return cfg.lat_alu; }
}

/* store-to-load dependence table (word granularity, direct mapped) */
#define MDT_BITS 20
static struct { uint32_t tag; cyc_t ready; } mdt[1 << MDT_BITS];
static cyc_t memdep(const trec_t *r) {
    uint32_t w = r->addr >> 2, k = w & ((1 << MDT_BITS) - 1);
    return mdt[k].tag == w + 1 ? mdt[k].ready : 0;
}
static void memdep_store(const trec_t *r, cyc_t ready) {
    uint32_t w = r->addr >> 2, k = w & ((1 << MDT_BITS) - 1);
    mdt[k].tag = w + 1; mdt[k].ready = ready;
}

/* ---------------- FU calendar for OoO issue ---------------- */
#define CAL_BITS 17
static struct { cyc_t c; uint8_t n[NFU]; uint8_t tot; } cal[1 << CAL_BITS];
static int fu_cap[NFU];
static int cal_free(cyc_t t, int fu) {
    unsigned k = t & ((1 << CAL_BITS) - 1);
    if (cal[k].c != t) { cal[k].c = t; memset(cal[k].n, 0, NFU); cal[k].tot = 0; }
    return cal[k].tot < cfg.W && cal[k].n[fu] < fu_cap[fu];
}
static void cal_take(cyc_t t, int fu) { unsigned k = t & ((1 << CAL_BITS) - 1); cal[k].n[fu]++; cal[k].tot++; }

/* ---------------- main ---------------- */
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: tsim trace.trc key=val...\n"); return 2; }
    set_defaults();
    for (int i = 2; i < argc; i++) parse_kv(argv[i]);
    int is_ooo = !strcmp(cfg.model, "ooo"), is_df = !strcmp(cfg.model, "dataflow");
    if (!is_ooo && !is_df && strcmp(cfg.model, "inorder")) { fprintf(stderr, "bad model\n"); return 2; }
    if (cfg.fq <= 0) cfg.fq = is_ooo ? 4 * cfg.W + 8 : 2 * cfg.W;
    if (cfg.fq > FQMAX) cfg.fq = FQMAX;
    if (cfg.fe_depth < 0) cfg.fe_depth = is_ooo ? 3 : 1;
    if (cfg.taken_bubble < 0) cfg.taken_bubble = is_ooo ? 0 : 1;   /* OoO assumed to have a BTB */
    if (cfg.lsu <= 0) cfg.lsu = cfg.W >= 4 ? 2 : 1;
    if (cfg.rob > 65536) cfg.rob = 65536;
    fu_cap[FU_ALU] = cfg.W; fu_cap[FU_MUL] = cfg.muls; fu_cap[FU_LSU] = cfg.lsu; fu_cap[FU_DIV] = 1;
    ic_init(); bp_init();
    fe.cur_line = 0xffffffffu;

    int fd = open(argv[1], O_RDONLY); if (fd < 0) { perror("open"); return 1; }
    struct stat sb; fstat(fd, &sb);
    uint64_t N = sb.st_size / sizeof(trec_t);
    if (cfg.max_insts > 0 && (uint64_t)cfg.max_insts < N) N = cfg.max_insts;
    const trec_t *T = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (T == MAP_FAILED) { perror("mmap"); return 1; }
    madvise((void *)T, sb.st_size, MADV_SEQUENTIAL);

    cyc_t ready[32] = {0}; int prod_cls[32] = {0};
    cyc_t last_done = 0;
    uint64_t cls_count[C_NCLS] = {0};

    /* in-order stall accounting (cycles), by cause */
    enum { S_BASE, S_ICACHE, S_BRANCH, S_TAKEN, S_DEP_LD, S_DEP_MUL, S_DEP_DIV, S_DEP_ALU, S_STRUCT, S_NS };
    static const char *sname[S_NS] = {"base", "icache", "branch", "taken_bubble", "load_use", "mul_dep", "div", "alu_dep", "structural"};
    uint64_t stall[S_NS] = {0};

    if (is_df) {
        for (uint64_t i = 0; i < N; i++) {
            const trec_t *r = &T[i]; cls_count[r->cls]++;
            cyc_t t = MAX(ready[r->rs1], ready[r->rs2]);
            if (r->cls == C_LD) t = MAX(t, memdep(r));
            cyc_t done = t + lat_of(r->cls);
            if (r->cls == C_ST) memdep_store(r, done);
            if (r->rd) ready[r->rd] = done;
            ready[0] = 0;
            if (done > last_done) last_done = done;
        }
    } else if (!is_ooo) {
        /* ---------- in-order ---------- */
        cyc_t cur = 0; int used = 0, lsu_used = 0, mul_used = 0; cyc_t div_busy = 0, pipe_block = 0;
        for (uint64_t i = 0; i < N; i++) {
            const trec_t *r = &T[i]; cls_count[r->cls]++;
            int reason; cyc_t f = fetch(r, i, &reason);
            cyc_t avail = f + cfg.fe_depth;
            cyc_t ideal = (used < cfg.W) ? cur : cur + 1;
            cyc_t t = ideal; int why = S_BASE;
            if (avail > t) { t = avail; why = reason == FE_ICACHE ? S_ICACHE : reason == FE_REDIRECT ? S_BRANCH : reason == FE_TAKEN ? S_TAKEN : S_STRUCT; }
            for (int s = 0; s < 2; s++) {
                int rr = s ? r->rs2 : r->rs1;
                if (rr && ready[rr] > t) {
                    t = ready[rr];
                    int pc_ = prod_cls[rr];
                    why = pc_ == C_LD ? S_DEP_LD : pc_ == C_MUL ? S_DEP_MUL : pc_ == C_DIV ? S_DEP_DIV : S_DEP_ALU;
                }
            }
            if (pipe_block > t) { t = pipe_block; why = S_DEP_DIV; }
            for (;;) {   /* structural hazards within the issue cycle */
                int same = (t == cur);
                int u = same ? used : 0, ul = same ? lsu_used : 0, um = same ? mul_used : 0;
                int fu = fu_of(r->cls), ok = u < cfg.W;
                if (fu == FU_LSU) ok &= ul < cfg.lsu;
                if (fu == FU_MUL) ok &= um < cfg.muls;
                if (fu == FU_DIV) ok &= div_busy <= t;
                if (ok) break;
                t++; if (why == S_BASE) why = S_STRUCT;
            }
            if (t > ideal) stall[why] += t - ideal;
            if (t != cur) { cur = t; used = 0; lsu_used = 0; mul_used = 0; }
            used++;
            int fu = fu_of(r->cls);
            if (fu == FU_LSU) lsu_used++;
            if (fu == FU_MUL) mul_used++;
            cyc_t done = t + lat_of(r->cls);
            if (fu == FU_DIV) { div_busy = done; if (cfg.div_blocking) pipe_block = done; }
            if (r->rd) { ready[r->rd] = done; prod_cls[r->rd] = r->cls; }
            consume_ring[i % FQMAX] = t;
            int mis = (r->cls == C_BR || r->cls == C_JALR) ? predict(r) : (r->cls == C_JAL ? predict(r) : 0);
            fetch_after(r, mis, t + 1);   /* branch resolves at end of EX (issue + 1) */
            if (done > last_done) last_done = done;
        }
        stall[S_BASE] = (N + cfg.W - 1) / cfg.W;
    } else {
        /* ---------- out-of-order ---------- */
        cyc_t *retire_ring = calloc(cfg.rob, sizeof(cyc_t));
        cyc_t disp_cur = 0; int disp_used = 0; cyc_t ret_cur = 0; int ret_used = 0; cyc_t div_busy = 0;
        for (uint64_t i = 0; i < N; i++) {
            const trec_t *r = &T[i]; cls_count[r->cls]++;
            int reason; cyc_t f = fetch(r, i, &reason);
            cyc_t d = f + cfg.fe_depth;
            if (i >= (uint64_t)cfg.rob) d = MAX(d, retire_ring[i % cfg.rob] + 1);  /* ROB full */
            if (d < disp_cur || (d == disp_cur && disp_used >= cfg.W)) d = (disp_used >= cfg.W) ? disp_cur + 1 : disp_cur;
            if (d != disp_cur) { disp_cur = d; disp_used = 0; }
            disp_used++;
            consume_ring[i % FQMAX] = d;
            cyc_t t = d + 1;
            t = MAX(t, ready[r->rs1]); t = MAX(t, ready[r->rs2]);
            if (r->cls == C_LD) t = MAX(t, memdep(r));
            int fu = fu_of(r->cls);
            if (fu == FU_DIV) { t = MAX(t, div_busy); while (!cal_free(t, FU_ALU)) t++; cal_take(t, FU_ALU); }
            else { while (!cal_free(t, fu)) t++; cal_take(t, fu); }
            cyc_t done = t + lat_of(r->cls);
            if (fu == FU_DIV) div_busy = done;
            if (r->cls == C_ST) memdep_store(r, done);
            if (r->rd) ready[r->rd] = done;
            ready[0] = 0;
            int mis = (r->cls == C_BR || r->cls == C_JALR || r->cls == C_JAL) ? predict(r) : 0;
            fetch_after(r, mis, done);
            cyc_t rt = MAX(done, ret_cur);
            if (rt == ret_cur && ret_used >= cfg.W) rt++;
            if (rt != ret_cur) { ret_cur = rt; ret_used = 0; }
            ret_used++;
            retire_ring[i % cfg.rob] = rt;
            if (rt > last_done) last_done = rt;
        }
    }

    double cyc = (double)last_done;
    printf("{\"trace\":\"%s\",\"model\":\"%s\",\"W\":%d,\"rob\":%d,\"bp\":\"%s\",\"ic_kb\":%d,\"ic_miss\":%d,"
           "\"lat_ld\":%d,\"lat_mul\":%d,\"lat_div\":%d,\"fe_depth\":%d,\"fq\":%d,"
           "\"insts\":%llu,\"cycles\":%llu,\"ipc\":%.4f,\"cpi\":%.4f,"
           "\"branches\":%llu,\"mispred\":%llu,\"jalr_mispred\":%llu,\"ic_acc\":%llu,\"ic_misses\":%llu,"
           "\"fe_stall_icache\":%llu,\"fe_stall_redirect\":%llu,\"fe_stall_taken\":%llu",
           argv[1], cfg.model, cfg.W, cfg.rob, cfg.bp, cfg.ic_kb, cfg.ic_miss, cfg.lat_ld, cfg.lat_mul, cfg.lat_div,
           cfg.fe_depth, cfg.fq,
           (unsigned long long)N, (unsigned long long)last_done, N / cyc, cyc / N,
           (unsigned long long)n_br, (unsigned long long)n_mispred, (unsigned long long)n_jalr_mis,
           (unsigned long long)ic_acc, (unsigned long long)ic_misses,
           (unsigned long long)fe_stall[FE_ICACHE], (unsigned long long)fe_stall[FE_REDIRECT], (unsigned long long)fe_stall[FE_TAKEN]);
    printf(",\"mix\":{");
    static const char *cn[C_NCLS] = {"alu", "mul", "div", "load", "store", "branch", "jal", "jalr", "other"};
    for (int c = 0; c < C_NCLS; c++) printf("%s\"%s\":%llu", c ? "," : "", cn[c], (unsigned long long)cls_count[c]);
    printf("}");
    if (!is_ooo && !is_df) {
        printf(",\"stack\":{");
        for (int s = 0; s < S_NS; s++) printf("%s\"%s\":%llu", s ? "," : "", sname[s], (unsigned long long)stall[s]);
        printf("}");
    }
    printf("}\n");
    return 0;
}

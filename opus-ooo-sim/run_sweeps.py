#!/usr/bin/env python3
"""Run the in-order / out-of-order / dataflow experiments on Opus traces.

usage: run_sweeps.py traces/PREFIX [-j 2] [-o results/results.jsonl]
Expects PREFIX_enc.trc and PREFIX_dec.trc (written by emu/rvemu).
"""
import argparse, json, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
TSIM = os.path.join(HERE, "sim", "tsim")

ROBS = [4, 8, 16, 32, 64, 128, 256, 512]
WIDTHS = [1, 2, 4]
IC_MISS = [25, 50, 100, 200]
IC_KB = 16


def rob_for(w):
    return 64 if w <= 2 else 128   # "realistic" window used where a single ROB is needed


def experiments():
    ex = []
    # A. in-order cores (MCU-like baseline = W1, static BTFN prediction, code in IRAM)
    ex.append(("base", dict(model="inorder", W=1, bp="static")))
    ex.append(("inorder_bp", dict(model="inorder", W=1, bp="gshare")))
    for w in WIDTHS[1:]:
        ex.append(("inorder_wide", dict(model="inorder", W=w, bp="gshare")))
    # B. OoO: ROB sweep (gshare, IRAM), and near-ideal (perfect BP, big ROB)
    for w in WIDTHS:
        for r in ROBS:
            ex.append(("ooo_rob", dict(model="ooo", W=w, rob=r, bp="gshare")))
        ex.append(("ooo_perfbp", dict(model="ooo", W=w, rob=512, bp="perfect")))
        ex.append(("ooo_static", dict(model="ooo", W=w, rob=rob_for(w), bp="static")))
    # C. code executed from flash through a 16 KB I-cache, miss latency sweep
    for m in IC_MISS:
        ex.append(("ic_base", dict(model="inorder", W=1, bp="static", ic_kb=IC_KB, ic_miss=m)))
        for w in WIDTHS:
            ex.append(("ic_ooo", dict(model="ooo", W=w, rob=rob_for(w), bp="gshare", ic_kb=IC_KB, ic_miss=m)))
    # D. dataflow limit
    ex.append(("dataflow", dict(model="dataflow")))
    return ex


def run(trace, tag, kv):
    args = [TSIM, trace] + [f"{k}={v}" for k, v in kv.items()]
    out = subprocess.run(args, capture_output=True, text=True, check=True).stdout
    d = json.loads(out)
    d["exp"] = tag
    d["workload"] = "encode" if trace.endswith("_enc.trc") else "decode"
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prefix")
    ap.add_argument("-j", type=int, default=os.cpu_count() or 2)
    ap.add_argument("-o", default=os.path.join(HERE, "results", "results.jsonl"))
    a = ap.parse_args()
    jobs = [(f"{a.prefix}_{w}.trc", t, kv) for w in ("dec", "enc") for t, kv in experiments()]
    os.makedirs(os.path.dirname(a.o), exist_ok=True)
    done = 0
    with ThreadPoolExecutor(a.j) as pool, open(a.o, "w") as f:
        for d in pool.map(lambda j: run(*j), jobs):
            f.write(json.dumps(d) + "\n"); done += 1
            print(f"\r{done}/{len(jobs)} runs", end="", file=sys.stderr)
    print(f"\nwrote {a.o}", file=sys.stderr)


if __name__ == "__main__":
    main()

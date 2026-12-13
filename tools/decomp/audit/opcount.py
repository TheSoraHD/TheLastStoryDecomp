#!/usr/bin/env python3
"""opcount.py [--min P] [unit...]: arithmetic operations that one side does more often, per function.

A missing subtraction or division (`end - fadeOut` where the original has
`end - start - fadeOut`) leaves the rest of a NONMATCHING function looking like
register noise.  For the functions between P % (default 95) and 100 % this counts,
per side, the arithmetic mnemonics (integer and float add/sub/mul/div, neg, abs,
the int-to-float conversion) and prints the ones whose counts differ:
  unit  function  pct  op:orig/ours ...
Unrolled loops and common subexpressions make noise; small differences in
fsubs/subf/fdivs/divw are the ones worth a look.
"""
import json, os, subprocess, sys
from collections import Counter

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
args = sys.argv[1:]
MIN = 95.0
if args[:1] == ["--min"]:
    MIN = float(args[1])
    args = args[2:]
OPS = {"add": "add", "addc": "add", "adde": "add", "subf": "sub", "subfc": "sub", "subfe": "sub", "subfic": "sub",
       "mullw": "mul", "mulli": "mul", "divw": "div", "divwu": "div", "neg": "neg",
       "fadds": "fadd", "fadd": "fadd", "fsubs": "fsub", "fsub": "fsub", "fmuls": "fmul", "fmul": "fmul",
       "fdivs": "fdiv", "fdiv": "fdiv", "fneg": "fneg", "fabs": "fabs", "fmadds": "fmadd", "fmsubs": "fmsub",
       "fnmsubs": "fnmsub", "fnmadds": "fnmadd", "ps_add": "fadd", "ps_sub": "fsub", "ps_mul": "fmul",
       "ps_div": "fdiv", "fctiwz": "f2i", "xoris": "i2f"}


def units():
    if args:
        return args
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def count(rows):
    c = Counter()
    for r in rows:
        t = fmt(r).split()
        if not t:
            continue
        m = t[0].rstrip(".")
        if m == "xoris" and not fmt(r).endswith("0x8000"):
            continue
        if m in OPS:
            c[OPS[m]] += 1
    return c


for u in units():
    p = subprocess.run(["build/tools/objdiff-cli", "diff", "-p", ".", "-u", "main/" + u, "-o", "-",
                        "--format", "json"], capture_output=True, text=True)
    try:
        d = json.loads(p.stdout)
    except ValueError:
        continue
    right = {s["name"]: s for s in d.get("right", {}).get("symbols", [])}
    for s in d.get("left", {}).get("symbols", []):
        r = right.get(s["name"])
        if r is None or not s.get("instructions") or not r.get("instructions"):
            continue
        pct = r.get("match_percent", s.get("match_percent", 0)) or 0
        if pct >= 100 or pct < MIN:
            continue
        a, b = count(s["instructions"]), count(r["instructions"])
        if a != b:
            diff = ["%s:%d/%d" % (k, a[k], b[k]) for k in sorted(set(a) | set(b)) if a[k] != b[k]]
            print("%s\t%s\t%.2f\t%s" % (u, s["name"], pct, " ".join(diff)))

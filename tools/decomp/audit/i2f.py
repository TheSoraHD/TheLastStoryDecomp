#!/usr/bin/env python3
"""i2f.py [unit...]: signed and unsigned int-to-float conversions, per function below 100 %.

MWCC converts a signed int with `xoris rX, rY, 0x8000` and the magic double
0x4330000080000000; an unsigned one without the xoris (0x4330000000000000).  A
NONMATCHING function whose count of xoris differs from the original converts some
value with the other signedness (a `(float)u` that should be `(float)(int)u`, or
the reverse): wrong for negative values or for values over 2^31.  Prints
  unit  function  orig N  ours M
"""
import json, os, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)


def units():
    if len(sys.argv) > 1:
        return sys.argv[1:]
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def count(rows):
    n = 0
    for r in rows:
        t = fmt(r)
        if t.startswith("xoris") and t.endswith("0x8000"):
            n += 1
    return n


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
        a, b = count(s["instructions"]), count(r["instructions"])
        if a != b:
            print("%s\t%s\torig %d\tours %d" % (u, s["name"], a, b))

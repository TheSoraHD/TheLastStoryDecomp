#!/usr/bin/env python3
"""vcalls.py [unit...]: virtual calls (vtable slot) of one side only.

A virtual call is `lwz r12, OFF(rX)` followed by `mtctr r12` / `bctrl`.  objdiff only
shows a slot that differs as an argument mismatch, lost among register noise in the
functions below 100 %.  This compares the multiset of slots per function and prints
the ones that are only in the original or only in ours (a call to the wrong
`vfXX`, or one that is missing).
"""
import json, os, re, subprocess, sys
from collections import Counter

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
LWZ = re.compile(r"^lwz r12, (-?0x[0-9a-f]+|\d+)\(r\d+\)")


def units():
    if len(sys.argv) > 1:
        return sys.argv[1:]
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def slots(rows):
    text = [fmt(r) for r in rows if fmt(r)]
    out = Counter()
    for i, t in enumerate(text):
        if not t.startswith("mtctr r12") or not any(x.startswith("bctrl") for x in text[i + 1:i + 4]):
            continue
        for t2 in reversed(text[max(0, i - 4):i]):
            m = LWZ.match(t2)
            if m:
                out[int(m.group(1), 0)] += 1
                break
    return out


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
        a, b = slots(s["instructions"]), slots(r["instructions"])
        if a == b:
            continue
        only_o = a - b
        only_u = b - a
        print("%s\t%s\torig-only %s\tours-only %s" % (
            u, s["name"], ",".join("0x%X" % k + ("*%d" % v if v > 1 else "") for k, v in sorted(only_o.items())),
            ",".join("0x%X" % k + ("*%d" % v if v > 1 else "") for k, v in sorted(only_u.items()))))

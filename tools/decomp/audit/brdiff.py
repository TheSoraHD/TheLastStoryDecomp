#!/usr/bin/env python3
"""brdiff.py [unit...]: unconditional branches and returns that only one side has.

In the functions below 100 %, objdiff aligns the instructions; an unconditional `b`
or `blr` that is only in the original (DIFF_DELETE) is often a missing `break` or
`return` (the decomp falls into the next case), and one only in ours (DIFF_INSERT)
an extra one.  Register-allocation noise never adds or removes a `b`, so these rows
are worth reading.  Prints unit, function, index, side and the instruction.
Without arguments: every unit of game_units.json and libs (objdiff units).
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


def is_jump(text):
    t = text.split()
    return bool(t) and t[0] in ("b", "blr", "bctr")


for u in units():
    p = subprocess.run(["build/tools/objdiff-cli", "diff", "-p", ".", "-u", "main/" + u, "-o", "-",
                        "--format", "json"], capture_output=True, text=True)
    try:
        d = json.loads(p.stdout)
    except ValueError:
        continue
    right = {s["name"]: s for s in d.get("right", {}).get("symbols", [])}
    for s in d.get("left", {}).get("symbols", []):
        if s.get("kind") not in (None, "SYMBOL_FUNCTION") and "instructions" not in s:
            continue
        r = right.get(s["name"])
        if r is None:
            continue
        L, R = s.get("instructions", []), r.get("instructions", [])
        if not L or not R:
            continue
        for i in range(max(len(L), len(R))):
            a = L[i] if i < len(L) else {}
            b = R[i] if i < len(R) else {}
            k = a.get("diff_kind") or b.get("diff_kind")
            if k == "DIFF_DELETE" and is_jump(fmt(a)):
                print("%s\t%s\t%d\torig-only\t%s" % (u, s["name"], i, fmt(a)))
            elif k == "DIFF_INSERT" and is_jump(fmt(b)):
                print("%s\t%s\t%d\tours-only\t%s" % (u, s["name"], i, fmt(b)))

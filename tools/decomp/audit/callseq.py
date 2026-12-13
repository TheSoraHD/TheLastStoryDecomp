#!/usr/bin/env python3
"""callseq.py [--max P] [unit...]: order of the calls of a function, aligned with difflib.

callset.py compares the multisets of call targets and callorder.py the neighbour pairs; here the
whole sequence of `bl` targets of each function below P % (default 95) is aligned between the
original and ours, and the hunks that are not plain equal are printed (a call moved to another
branch or after another state change shows as a delete plus an insert).  Save/restore helpers,
runtime conversions and asserts are left out.
"""
import difflib, json, os, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
args = sys.argv[1:]
MAX = 95.0
if args[:1] == ["--max"]:
    MAX = float(args[1])
    args = args[2:]
SKIP = ("_savegpr", "_restgpr", "_savefpr", "_restfpr", "__cvt_", "__div2", "__mod2", "__shl2", "__shr2",
        "OSPanic", "fprintf", "abort", "__ptmf")


def units():
    if args:
        return args
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def calls(rows):
    out = []
    for r in rows:
        t = fmt(r)
        if t.startswith("bl ") and not any(s in t for s in SKIP):
            out.append(t[3:].split("__")[0] if t[3:].startswith("fn_") else t[3:])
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
        pct = r.get("match_percent", 0) or 0
        if pct >= MAX:
            continue
        a, b = calls(s["instructions"]), calls(r["instructions"])
        if a == b:
            continue
        sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
        hunks = [(op, a[i1:i2], b[j1:j2]) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal"]
        if hunks:
            print("## %s %s %.2f" % (u, s["name"][:70], pct))
            for op, x, y in hunks[:8]:
                print("   %-7s orig %s | ours %s" % (op, " ".join(x)[:150], " ".join(y)[:150]))

#!/usr/bin/env python3
"""randorder.py [unit...]: order of the rand() calls of a function, by what each result is used for.

MWCC evaluates call arguments from right to left, so `Vector3(rand() % a, rand() % b, rand() % c)`
or two `rand()` in one expression take the random numbers in an order the source does not show.
A NONMATCHING function that calls rand in another order gives each random number to another
component (another spread, another chance).  For every `bl rand` this takes the immediates and
constants of the next instructions (the modulo divisor, the scale) as its signature and prints the
functions where the multiset of signatures is the same in both objects but their order differs:
  unit  function  pct  orig [sig...]  ours [sig...]
With --diff: the functions where the signatures themselves differ (another divisor or scale).
"""
import json, os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
IMM = re.compile(r"(?:^|, )(-?0x[0-9a-f]+|-?\d+)$")


ARGS = sys.argv[1:]
DIFF = "--diff" in ARGS
if DIFF:
    ARGS.remove("--diff")


def units():
    if ARGS:
        return ARGS
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def sigs(rows):
    text = [fmt(r) for r in rows if fmt(r)]
    out = []
    for i, t in enumerate(text):
        if t != "bl rand":
            continue
        sig = []
        for t2 in text[i + 1:i + 9]:
            if t2.startswith("bl "):
                break
            m0 = t2.split()[0]
            if m0 in ("li", "lis", "mulli", "cmpwi", "cmplwi") or (m0 in ("addi", "subi") and ", r1," not in t2):
                m = IMM.search(t2)
                if m:
                    sig.append(m0 + ":" + m.group(1))
            elif m0 == "lfs" and "@" not in t2:
                pass
        out.append(" ".join(sig))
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
        if pct >= 100:
            continue
        a, b = sigs(s["instructions"]), sigs(r["instructions"])
        if DIFF:
            if a and sorted(a) != sorted(b):
                print("%s\t%s\t%.2f\torig %s\tours %s" % (u, s["name"], pct, a, b))
            continue
        if len(a) >= 2 and sorted(a) == sorted(b) and a != b:
            print("%s\t%s\t%.2f\torig %s\tours %s" % (u, s["name"], pct, a, b))

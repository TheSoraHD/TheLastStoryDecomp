#!/usr/bin/env python3
"""opscan.py <report.json> [--min P] [--max P] [--unit U]: for every function under 100% (between --min and
--max percent) compares the multiset of mnemonics of the original (left) and ours (right) with objdiff-cli.
Prints one line per function whose multisets differ: total extra/missing count, percent, unit, function and
the differing mnemonics (+ ours has more, - ours has fewer). Functions whose multisets are equal only differ in
registers or scheduling (estructura-20261206)."""
import json, subprocess, sys, os
from collections import Counter
root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
os.chdir(root)
args = sys.argv[1:]
def opt(n, d, conv=str):
    if n in args:
        i = args.index(n); v = args[i + 1]; del args[i:i + 2]; return conv(v)
    return d
mn = opt("--min", 0.0, float); mx = opt("--max", 100.0, float); only = opt("--unit", None)
rep = json.load(open(args[0] if args else "build/SLSP01/report.json"))
for u in rep["units"]:
    unit = u["name"].replace("main/", "", 1)
    if only and unit != only:
        continue
    for f in u.get("functions", []):
        p = f.get("fuzzy_match_percent", 0)
        if p >= 100 or p < mn or p >= mx or p == 0:
            continue
        name = f["name"]
        try:
            out = subprocess.run(["build/tools/objdiff-cli", "diff", "-p", ".", "-u", u["name"], name, "-o", "-",
                                  "--format", "json"], capture_output=True, text=True, timeout=120).stdout
            d = json.loads(out)
        except Exception:
            continue
        cs = []
        for side in ("left", "right"):
            c = Counter()
            for s in d.get(side, {}).get("symbols", []):
                if s.get("name") == name and "instructions" in s:
                    for ins in s["instructions"]:
                        t = ins.get("instruction", {}).get("formatted", "")
                        if t:
                            c[t.split()[0]] += 1
            cs.append(c)
        l, r = cs
        diff = []
        for k in sorted(set(l) | set(r)):
            if l[k] != r[k]:
                diff.append("%s%d%s" % ("+" if r[k] > l[k] else "-", abs(r[k] - l[k]), k))
        if diff:
            tot = sum(abs(l[k] - r[k]) for k in set(l) | set(r))
            print(tot, round(p, 2), unit, name[:80], " ".join(diff), flush=True)

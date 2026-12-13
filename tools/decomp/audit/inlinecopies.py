#!/usr/bin/env python3
"""inlinecopies.py: helpers with the same name and signature written in several .cpp with different bodies.

espejo-20261210 left many small inline helpers copied into several units (`static inline`).  A copy
whose body differs from the others (another member, another constant) is a logic error that objdiff
only shows in the unit of that copy, mixed with its other differences.  This groups the free inline
functions of src/ by name and parameter list and prints the groups whose bodies differ (whitespace
and comments ignored), with the files of each variant.
"""
import glob, os, re
from collections import defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
HEAD = re.compile(r"^(?:static\s+)?(?:__declspec\(noinline\)\s+)?inline\s+([^;{}()]*?)\b(\w+)\s*\(([^;{}]*?)\)\s*(const\s*)?\{", re.M)


def body(s, i):
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "{":
            depth += 1
        elif s[j] == "}":
            depth -= 1
            if depth == 0:
                return s[i:j + 1]
    return None


def norm(t):
    t = re.sub(r"//[^\n]*", "", t)
    t = re.sub(r"/\*.*?\*/", "", t, flags=re.S)
    return re.sub(r"\s+", " ", t).strip()


groups = defaultdict(lambda: defaultdict(list))
for f in sorted(glob.glob("src/**/*.cpp", recursive=True)):
    s = open(f, encoding="utf-8", errors="replace").read()
    for m in HEAD.finditer(s):
        b = body(s, m.end() - 1)
        if b is None:
            continue
        key = (m.group(2), norm(m.group(1)) + " (" + norm(m.group(3)) + ")")
        groups[key][norm(b)].append(f)

for (name, sig), variants in sorted(groups.items()):
    if len(variants) < 2:
        continue
    files = sum(len(v) for v in variants.values())
    print("== %s %s: %d variants in %d files" % (name, sig, len(variants), files))
    for b, fs in sorted(variants.items(), key=lambda x: -len(x[1])):
        print("   [%d] %s" % (len(fs), " ".join(x[4:] for x in fs[:6]) + (" ..." if len(fs) > 6 else "")))
        print("       " + b[:300])

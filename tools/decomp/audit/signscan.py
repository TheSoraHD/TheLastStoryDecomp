#!/usr/bin/env python3
"""signscan.py [units...]: signed/unsigned mismatches below 100 % (auditoria-20261212). MIT licence.

objdiff reports a cmpw for a cmplw or an lha for an lhz as one more mismatched instruction, but the
difference is a wrong type (int for unsigned, s16 for u16) that changes behaviour for large or negative
values. For each function this compares, between the original and ours, the counts of each pair
(signed, unsigned) and prints the functions where one side has more of the signed form and the other more
of the unsigned form:  unit func pct  pair  orig(s,u) ours(s,u)
"""
import json, os, subprocess, sys, collections
root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
PAIRS = [('cmpw', 'cmplw'), ('cmpwi', 'cmplwi'), ('lha', 'lhz'), ('lhax', 'lhzx'), ('lhau', 'lhzu'), ('extsb', 'clrlwi'),
         ('divw', 'divwu'), ('mulhw', 'mulhwu'), ('srawi', 'srwi'), ('sraw', 'srw'), ('extsh', 'clrlwi')]

CMPS = ('cmpw', 'cmplw', 'cmpwi', 'cmplwi')

def mn(sym):
    # compares count only when the next conditional branch (or mfcr/cror) is ordered: for == and != the
    # signed and unsigned forms are the same
    c = collections.Counter()
    ins = [i.get('instruction', {}).get('formatted', '') for i in sym.get('instructions', [])]
    ms = [f.split(' ')[0].rstrip('.') for f in ins]
    for k, m in enumerate(ms):
        if not m:
            continue
        if m in CMPS:
            nxt = next((x for x in ms[k + 1:k + 6] if x.startswith('b') and x not in ('b', 'bl', 'blr', 'bctr', 'bctrl')
                        or x in ('cror', 'crnor', 'mfcr', 'crxor', 'creqv', 'crand', 'crorc')), '')
            if nxt.rstrip('+-') in ('beq', 'bne', 'beqlr', 'bnelr', ''):
                continue
        c[m] += 1
    return c

def unit(u):
    out = subprocess.run([root + '/build/tools/objdiff-cli', 'diff', '-p', root, '-u', 'main/' + u, '-o', '-', '--format', 'json'],
                         capture_output=True, text=True).stdout
    try:
        d = json.loads(out)
    except Exception:
        return
    ours = {s['name']: s for s in d.get('right', {}).get('symbols', [])}
    for l in d.get('left', {}).get('symbols', []):
        r = ours.get(l['name'])
        if not r or 'instructions' not in l or 'instructions' not in r:
            continue
        pct = r.get('match_percent', l.get('match_percent', 0)) or 0
        if pct >= 100:
            continue
        a, b = mn(l), mn(r)
        for s, us in PAIRS:
            ds, du = a[s] - b[s], a[us] - b[us]
            if ds * du < 0:
                print('%s\t%s\t%.2f\t%s/%s\torig(%d,%d)\tours(%d,%d)' % (u, l['name'], pct, s, us, a[s], a[us], b[s], b[us]))
        sys.stdout.flush()

for u in sys.argv[1:] or [x.strip() for x in sys.stdin]:
    unit(u)

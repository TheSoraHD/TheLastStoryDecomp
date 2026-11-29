#!/usr/bin/env python3
# viewscan.py [--dups]: local _unk structs with padding (unsigned char mXX[0x..]) defined in src/*.cpp,
# by unit; --dups: names defined in more than one unit
import re, glob, collections, sys
cnt = collections.Counter(); names = collections.defaultdict(set)
for f in glob.glob('src/**/*.cpp', recursive=True):
    s = open(f, errors='ignore').read()
    for m in re.finditer(r'^(?:struct|class) (\w+_unk)\b[^;{]*\{(.*?)^\};', s, re.M | re.S):
        if re.search(r'unsigned char m\w+\[0x[0-9A-Fa-f]+', m.group(2)):
            u = f[4:-4]; cnt[u] += 1; names[m.group(1)].add(u)
print('views:', sum(cnt.values()), 'units:', len(cnt), 'names in several units:', sum(len(v) > 1 for v in names.values()))
if '--dups' in sys.argv:
    for n, v in sorted(names.items(), key=lambda x: -len(x[1])):
        if len(v) > 1:
            print(len(v), n, ' '.join(sorted(v)))
else:
    for u, c in cnt.most_common():
        print(c, u)

# rara.py <fichero con filas> [bajadas|decisiones|raras]: anade filas a la seccion
import sys
p='docs/causas6-20261224.md';s=open(p).read();t=open(sys.argv[1]).read().rstrip('\n')+'\n'
nxt={'raras':'\n## Bajadas','bajadas':'\n## Decisiones pendientes'}.get(sys.argv[2])
if nxt: i=s.index(nxt);s=s[:i].rstrip('\n')+'\n'+t+s[i:]
elif sys.argv[2]=='tomadas': i=s.index('\n## Formas raras integradas');s=s[:i].rstrip('\n')+'\n'+t+s[i:]
else: s=s.rstrip('\n')+'\n'+t
open(p,'w').write(s)

# fila.py: lee de stdin bloques "@int fila", "@A fila", "@B fila", "@baj fila", "@dec linea", "@spl linea" y los mete en docs/causas8-20261225.md
import sys
p='/home/claude/work-M/docs/causas8-20261225.md';s=open(p).read()
nx={'int':'\n## Decisiones tomadas','A':'\n## Formas raras nuevas','B':'\n## Bajadas','baj':'\n## Cambios de splits.txt','spl':'\n## Decisiones pendientes','dec':'\n## Formas raras integradas'}
for l in sys.stdin.read().strip().split('\n'):
    k,t=l[1:].split(' ',1); i=s.index(nx[k]); s=s[:i].rstrip('\n')+('\n\n' if k=='spl' and not s[:i].rstrip().endswith(')') and '- ' not in s[:i].rstrip().split('\n')[-1][:2] else '\n')+t+'\n'+s[i:]
open(p,'w').write(s)

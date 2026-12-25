# lote_nota.py <int|raras|nuevas|perdidas|bajadas|dec|splits>  (filas por stdin): las anade al final de la seccion de docs/causas9-20261225.md
import sys
S={'int':'## Integraciones','dec':'## Decisiones tomadas','perdidas':'## Perdidas a cambio','raras':'## Formas raras integradas','nuevas':'## Formas raras nuevas','bajadas':'## Bajadas','splits':'## Cambios de splits','pend':'## Decisiones pendientes'}
p='docs/causas9-20261225.md';s=open(p).read();i=s.index(S[sys.argv[1]]);j=s.find('\n## ',i+3);j=len(s) if j<0 else j
open(p,'w').write(s[:j].rstrip('\n')+('\n' if s[:j].rstrip('\n').split('\n')[-1][:1] in '|-' else '\n\n')+sys.stdin.read().rstrip('\n')+'\n'+s[j:])

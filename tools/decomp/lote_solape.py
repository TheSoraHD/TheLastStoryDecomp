#!/usr/bin/env python3
# solape.py X: quita de qX.tsv las unidades de las colas en marcha (copias sin fin-) y las deja en qX.quitadas
import sys,os,glob
A='/home/claude/agentes/';x=sys.argv[1]
def units(q):
    L=open(A+'q%s.tsv'%q).read().strip().split('\n');h=L[0].split('\t');i=h.index('unidad');return {l.split('\t')[i] for l in L[1:]}
run=[w.split('-',1)[1] for w in os.listdir('/home/claude') if w.startswith('work-')]
run=[r for r in run if r!=x and not r.startswith('V') and not os.path.exists(A+'fin-%s.ok'%r) and os.path.exists(A+'q%s.tsv'%r)]
bad=set().union(*[units(r) for r in run]) if run else set()
L=open(A+'q%s.tsv'%x).read().strip().split('\n');i=L[0].split('\t').index('unidad')
k=[L[0]]+[l for l in L[1:] if l.split('\t')[i] not in bad];q=[l for l in L[1:] if l.split('\t')[i] in bad]
open(A+'q%s.tsv'%x,'w').write('\n'.join(k)+'\n')
if q: open(A+'q%s.quitadas'%x,'a').write('\n'.join(q)+'\n')
print(x,'quedan',len(k)-1,'quitadas',len(q),sorted({l.split('\t')[i] for l in q}),'en marcha',run)

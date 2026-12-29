#!/usr/bin/env python3
"""pases.py <unidad> <funcion> <dir> [fichero.cpp]: vuelca el codigo intermedio del back end de MWCC Wii/1.3 a la entrada de
cada pase de propagacion (0x66c190 _propagateinstructions). Un fichero por pase; la primera linea es la pila: 64ac3f = copias,
64afa6 = sumas, 66d175 = alias. La funcion va por su nombre sin argumentos (fn_8053A510). Notas: git show 1712148e:docs/causas4-20261222-qB.md."""
import sys,os,shlex,subprocess,shutil
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..')
if len(sys.argv)<4:sys.exit(__doc__)
unit,fn,out=sys.argv[1:4];src=sys.argv[4] if len(sys.argv)>4 else 'src/%s.cpp'%unit;out=os.path.abspath(out)
SJ=os.environ.get('MW_SJIS','/tmp/sjis'+R.replace('/','_'));subprocess.run(['python3',D+'/sjis.py',R,SJ],capture_output=True)
c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%unit],cwd=R,capture_output=True,text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
c=c.replace('compilers/Wii/1.0/','compilers/Wii/1.3/').replace('compilers/Wii/1.1/','compilers/Wii/1.3/') if os.environ.get('CC13') else c  # CC13=1: unidades del SDK, si Wii/1.3 da el mismo .o
a=[y for y in shlex.split(c) if not y.endswith('sjiswrap.exe') and y!='-MMD'];o='/tmp/pases%d'%os.getpid();os.makedirs(o,exist_ok=True)
a[a.index('-o')+1]=o;a[a.index('-c')+1]=src;shutil.rmtree(out,ignore_errors=True);os.makedirs(out)
subprocess.run(['timeout','300','gdb','-q','-batch','-x',D+'/pases_gdb.py','--args']+a,cwd=SJ,env=dict(os.environ,MW_OUT=out,MW_FUNC=fn,BR=os.environ.get('BR','0x66c190'),MWP_ROOT=R),capture_output=True)
print(len(os.listdir(out)),'ficheros en',out);shutil.rmtree(o,ignore_errors=True)

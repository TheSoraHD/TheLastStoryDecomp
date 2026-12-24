# hdrtest.py <header in include/> <new file> <unit...>: (causas6-20261224) compiles the units with that header replaced, in $TMPDIR, and compares
# the .o with build/SLSP01/src: IGUAL, or the shift of the @N labels. MIT licence.
import sys,subprocess,os,re,shutil
h,new=sys.argv[1:3]
inc=(os.environ.get('TMPDIR','/tmp')+'/')+'inc_%d'%os.getpid(); os.makedirs(os.path.dirname(inc+'/'+h)); shutil.copy(new,inc+'/'+h)
for u in sys.argv[3:]:
    od=inc+'/o'; os.makedirs(od,exist_ok=True)
    c=subprocess.run(['ninja','-t','commands','build/SLSP01/src/%s.o'%u],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    c=c.split(' && ')[0].replace('-MMD','').replace(' -i include ',' -i %s -i include '%inc,1); c=re.sub(r'-o \S+$','-o '+od,c)
    r=subprocess.run(c,shell=True,capture_output=True,text=True); o=od+'/'+os.path.basename(u)+'.o'
    if not os.path.exists(o): print(u,'FAIL',(r.stdout+r.stderr)[-600:]); continue
    a=open(o,'rb').read(); b=open('build/SLSP01/src/%s.o'%u,'rb').read()
    lab=lambda p:sorted(int(x) for x in re.findall(r'[@$](\d+)$',subprocess.run(['build/binutils/powerpc-eabi-objdump','-t',p],capture_output=True,text=True).stdout,re.M))
    la,lb=lab(o),lab('build/SLSP01/src/%s.o'%u)
    print(u,'IGUAL' if a==b else 'distinto',len(la),len(lb),'delta',sorted(set(x-y for x,y in zip(la,lb)))[:6] if len(la)==len(lb) else '?'); os.remove(o)
shutil.rmtree(inc)

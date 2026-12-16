# sjis.py: copia de src/include/libs/build-include en Shift-JIS (solo lo cambiado); argumentos: repo destino
import os,sys
S,T=sys.argv[1:3];n=0;bad=[]
for d in('src','include','libs','build/SLSP01/include'):
    for r,_,fs in os.walk(os.path.join(S,d),followlinks=True):
        for f in fs:
            if os.path.splitext(f)[1] not in('.cpp','.c','.h','.hpp','.inc','.ipp','.cp',''):continue
            a=os.path.join(r,f);b=os.path.join(T,os.path.relpath(a,S))
            if os.path.exists(b) and os.path.getmtime(b)>=os.path.getmtime(a):continue
            os.makedirs(os.path.dirname(b),exist_ok=True);x=open(a,'rb').read()
            try:y=x.decode('utf-8').encode('cp932')
            except Exception:y=x;bad.append(a) if any(c>127 for c in x) else 0
            open(b,'wb').write(y);n+=1
print(n,'convertidos; sin convertir',len(bad),bad[:5],file=sys.stderr)

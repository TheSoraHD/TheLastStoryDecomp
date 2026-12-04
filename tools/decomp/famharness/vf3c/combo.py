import itertools,subprocess,re,os
o=open('cur.txt').read()
U='template <class T> inline T& At_unk(ArrayPtr_unk<T>& a, unsigned int i) { return a.mData[i]; }\n'
HF='inline void SetShow_unk(NewCampPartsModel_unk* m, int show) { m->mHidden = show == 0; }\ninline void SetVis_unk(atn::D3Anime* a, int show) { a->mVisible = show; }\n'
def ind(s): return ''.join('    '+l+'\n' for l in s.rstrip('\n').split('\n'))
classes={}
for acc,wrap,loop,hf,ref in itertools.product(['br','atu'],['none','ptr','mem'],['for','while','ibefore'],['no','hide','both'],['no','ref']):
    body=o
    inner=body.split('\n',1)[1].rsplit('    }',1)[0]
    if ref=='ref':
        inner=inner.replace('        if (m50[i].m3C) {','        NewCampPartsEntry_unk& e = m50[i];\n        if (e.m3C) {',1)
        inner=inner.replace('m50[i].','e.')
    if hf in('hide','both'): inner=inner.replace('XX.mModel->mHidden = show == 0;','')
    E='e.' if ref=='ref' else 'm50[i].'
    if hf in ('hide','both'): inner=inner.replace(E+'mModel->mHidden = show == 0;','SetShow_unk('+E+'mModel, show);')
    if hf=='both': inner=inner.replace(E+'mAnime->mVisible = show;','SetVis_unk('+E+'mAnime, show);')
    if acc=='atu': inner=inner.replace('m50[i]','At_unk(m50, i)')
    if loop=='for': body='    for (int i = 0; i < m4C; i++) {\n'+inner+'    }\n'
    elif loop=='while': body='    int i = 0;\n    while (i < m4C) {\n'+inner+'        i++;\n    }\n'
    else: body='    int i;\n    for (i = 0; i < m4C; i++) {\n'+inner+'    }\n'
    pre=U+HF
    if wrap=='none': b=body; mem=''
    elif wrap=='ptr':
        pre+='inline void SE_unk(NewCampPartsBase* p, int show) {\n'+re.sub(r'\b(m4C|m50)\b',r'p->\1',body)+'}\n'; b='    SE_unk(this, show);\n'; mem=''
    else:
        b='    SE2_unk(show);\n'; mem='    void SE2_unk(int show) {\n'+ind(body)+'    }\n'
    open('/tmp/b4','w').write(b);open('/tmp/p4','w').write(pre+'@@MEM\n'+mem)
    out=subprocess.run(['./run.sh','/tmp/b4','/tmp/p4'],capture_output=True,text=True,env=dict(os.environ,BASE='base_m.cpp')).stdout.strip()
    m=re.match(r'cntlzw (r\d+),r4;li (r\d+),0;li (r\d+),0;b \w+;lwz r0,80\(r3\);add (r\d+),r0,(r\d+)',out)
    key=m.groups() if m else out[:40]
    classes.setdefault(key,[]).append('%s_%s_%s_%s_%s'%(acc,wrap,loop,hf,ref))
for k,v in classes.items(): print(k,len(v),v[:3])

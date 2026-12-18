#!/usr/bin/env python3
"""short.py IN.cpp OUT.cpp "first line comment" : re-apply the release's X-macro shortening (macros taken from releases/v14M5) to an un-shortened source."""
import re,sys
root='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
src=open(sys.argv[1]).read().split('\n');rel=open(root+'/releases/v14M5/submission.cpp').read().split('\n')
xdefs=[l for l in rel if re.match(r'#define X[a-z] ',l)]
mp={'vector':'Xv','double':'Xd','const':'Xc','return':'Xr','uint64_t':'Xu','__restrict':'Xa','begin':'Xb','push_back':'Xp','float':'Xg','static':'Xs','uint8_t':'Xy','size_t':'Xt','auto':'Xw','bool':'Xo','elapsed':'Xe'}
tok=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])\'|for\(int\b|\(size_t\)|continue;|break;|\blong long\b|\b(?:'+'|'.join(mp)+r')\b')
def sh(line):
    out=[];p=0
    for m in tok.finditer(line):
        out.append(line[p:m.start()]);g=m.group(0);nx=line[m.end():m.end()+1];sp=' ' if (nx.isalnum() or nx=='_') else ''
        if g[0] in '"\'':r=g
        elif g=='for(int':r='Xf'
        elif g=='(size_t)':r='Xz'+sp
        elif g=='continue;':r='Xk'+sp
        elif g=='break;':r='Xq'+sp
        elif g=='long long':r='Xl'
        else:r=mp[g]
        out.append(r);p=m.end()
    out.append(line[p:]);return ''.join(out)
H=[i for i,l in enumerate(src) if l.startswith("struct FBIn{")][0]+1;head=src[:H];nb=[]
for l in src[H:]:
    if not l.strip():continue
    st=l.lstrip();nb.append(l if (st.startswith('#') and not st.startswith('#define')) else sh(l))
res=head+xdefs+nb;res[0]='// '+sys.argv[3]
open(sys.argv[2],'w').write('\n'.join(res)+'\n');print(sys.argv[2],len(('\n'.join(res)+'\n').encode()),'bytes')

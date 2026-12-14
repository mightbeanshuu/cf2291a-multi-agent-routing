"""Add precedence-aware fast legality and destination sampling to v8 baseline."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
s=(ROOT/'solver-v8-reference.cpp').read_text()
def change(old,new):
    global s
    assert s.count(old)==1,old
    s=s.replace(old,new)
change('const bool fastLegal=m==0&&!unconstrained;', 'const bool fastLegal=!unconstrained;')
change('int i=int(rb(uint32_t(n))),j=int(rb(uint32_t(n)));if(i==j)continue;',
'''int i=int(rb(uint32_t(n))),j=int(rb(uint32_t(n)));if(i==j)continue;
   if(rb(2)==0){
    int a=p[i],lo=l[a],hi=r[a];
    for(int u:in[a])lo=max(lo,positions[u]+1);
    for(int v:out[a])hi=min(hi,positions[v]-1);
    if(lo>hi)continue;
    j=lo+int(rb(hi-lo+1));if(i==j)continue;
   }''')
change('if(!swapMove){\n    if(i<j)', '''if(!swapMove){
    if(m){if(i<j){for(int v:out[a])if(positions[v]<=j){ok=false;break;}}
     else {for(int u:in[a])if(positions[u]>=j){ok=false;break;}}if(!ok)continue;}
    if(i<j)''')
change('if(unconstrained||fastLegal){so=prefixO[j]-prefixO[i+1];', '''if(m){for(int v:out[a])if(positions[v]<=j){ok=false;break;}
     for(int u:in[b])if(positions[u]>=i){ok=false;break;}if(!ok)continue;}
    if(unconstrained||fastLegal){so=prefixO[j]-prefixO[i+1];''')
(ROOT/'solver-v9-legal.cpp').write_text(s)
print('Built solver-v9-legal.cpp')

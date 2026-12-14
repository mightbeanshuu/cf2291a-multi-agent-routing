# mkrel.py NAME LCAP OUT : v14a1 + per-last diversity cap max(3,We/LCAP) in beam selection
import sys
name,cap,outp=sys.argv[1],int(sys.argv[2]),sys.argv[3]
src=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14a1/submission.cpp').read()
def rep(a,b):
    global src
    assert src.count(a)==1,(src.count(a),a[:80]);src=src.replace(a,b)
L0=src.split('\n')[0]
src=src.replace(L0,'// %s: v14a1 + per-last diversity cap in the beam (at most max(3,W/%d) survivors share the same last agent per layer)'%(name,cap),1)
rep('if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}',
r'''if((int)uniq.size()>We){const int cap=max(3,We/%d);const size_t M=min(uniq.size(),(size_t)(We*3/2));auto cmp=[&](int a,int b){return pm[a]>pm[b];};nth_element(uniq.begin(),uniq.begin()+M-1,uniq.end(),cmp);sort(uniq.begin(),uniq.begin()+M,cmp);
lcC.assign(n,0);vector<int> kp,rs;kp.reserve(We);for(size_t i=0;i<M&&(int)kp.size()<We;i++){const int id=uniq[i];if(lcC[props[id].t]++<cap)kp.push_back(id);else rs.push_back(id);}for(size_t i=0;i<rs.size()&&(int)kp.size()<We;i++)kp.push_back(rs[i]);uniq.swap(kp);}'''%cap)
open(outp,'w').write(src)
print(len(src.encode()))

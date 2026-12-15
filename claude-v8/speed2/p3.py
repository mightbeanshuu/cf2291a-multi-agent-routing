#!/usr/bin/env python3
# p3.py IN OUT : selection without indirect loads (exact).
#  - threshold scan: blocks of 8 scores tested with one OR-reduce, scalar compaction only in blocks that hold a hit
#  - nth_element on (score,id) pairs instead of ids with a pm[] comparator: comparator outcomes are the same, so the
#    permutation std::nth_element applies is the same (it only depends on comparison results)
#  - dedupe reads parent hashes from a compact per-level array instead of the 160-byte states
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:90], s.count(a)); s = s.replace(a, b)

rep('vector<int>sel,uniq,sB;', 'struct SV{float v;int i;};vector<SV>selv,unv;vector<uint64_t>hs;vector<int>sel,uniq,sB;')
# all-case
rep('sel.clear();if((int)P<=W2e){sel.resize(P);iota(sel. begin(),sel.end(),0);}else{',
    'selv.clear();if((int)P<=W2e){selv.resize(P);for(size_t i=0;i<P;i++)selv[i]=SV{pm[i],(int)i};}else{')
rep('{if(sB.size()<P)sB.resize(P);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}if((int)sel.size()<W2e){sel.resize(P);iota(sel. begin(),sel.end(),0);}if((int)sel.size()>W2e){nth_element(sel. begin(),sel. begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}',
    '{const float*pp=pm.data();size_t i=0;for(;i+8<=P;i+=8){bool a=false;for(int j=0;j<8;j++)a|=pp[i+j]>=thr;if(a){for(int j=0;j<8;j++)if(pp[i+j]>=thr)selv.push_back(SV{pp[i+j],(int)(i+j)});}}for(;i<P;i++)if(pp[i]>=thr)selv.push_back(SV{pp[i],(int)i});}'
    'if((int)selv.size()<W2e){selv.resize(P);for(size_t i=0;i<P;i++)selv[i]=SV{pm[i],(int)i};}if((int)selv.size()>W2e){nth_element(selv.begin(),selv.begin()+W2e,selv.end(),[](const SV&a,const SV&b){return a.v>b.v;});selv.resize(W2e);}')
rep('uniq.clear();\n\nfor(int id:sel){const FBQ q=fbQ(props[id]);const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;',
    'unv.clear();hs.resize(cur.size());for(size_t i=0;i<cur.size();i++)hs[i]=cur[i].h;\n\nfor(const SV&sv:selv){const int id=sv.i;const FBQ q=fbQ(props[id]);const uint64_t key=((hs[q.parent]^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;')
rep('if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)uniq.size()};uniq. push_back(id);}else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}',
    'if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)unv.size()};unv.push_back(sv);}else{SV&u=unv[ht[slot].val];if(u.v<sv.v)u=sv;}}')
rep('if((int)uniq.size()<We&&(int)P>W2e)', 'if((int)unv.size()<We&&(int)P>W2e)')
rep('if((int)uniq.size()>We){nth_element(uniq. begin(),uniq. begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}',
    'if((int)unv.size()>We){nth_element(unv.begin(),unv.begin()+We,unv.end(),[](const SV&a,const SV&b){return a.v>b.v;});unv.resize(We);}uniq.resize(unv.size());for(size_t i=0;i<unv.size();i++)uniq[i]=unv[i].i;')
open(sys.argv[2], 'w').write(s)
print('ok', len(s))

import sys
# canon.py SRC DST : add FBCANON verification mode (order-independent choices + order-independent checksums)
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
rep('const St&s=cur[(size_t)si*cur.size()/samples];','\n#ifdef FBCANON\nconst St&s=cur[cn_[si]];\n#else\nconst St&s=cur[(size_t)si*cur.size()/samples];\n#endif\n')
rep('const double pOff=cur[0].val-invB*(double)cur[0].cost;','\n#ifdef FBCANON\nconst double pOff=cur[cn_[0]].val-invB*(double)cur[cn_[0]].cost;\n#else\nconst double pOff=cur[0].val-invB*(double)cur[0].cost;\n#endif\n')
rep('weSum+=We;const int W2e=(int)(selMul*We);','weSum+=We;const int W2e=(int)(selMul*We);\n#ifdef FBCANON\nint cn_[4];{const int m=min<int>(4,cur.size());vector<int> ix(cur.size());iota(ix.begin(),ix.end(),0);partial_sort(ix.begin(),ix.begin()+m,ix.end(),[&](int a,int b){return cur[a].h<cur[b].h||(cur[a].h==cur[b].h&&cur[a].last<cur[b].last);});for(int i=0;i<m;i++)cn_[i]=ix[i];}\nauto KY=[&](int id){const FBQ q=fbQ(props[id]);return ((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;};auto CG=[&](int a,int b){return pm[a]>pm[b]||(pm[a]==pm[b]&&KY(a)<KY(b));};\n#endif\n')
rep('nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);','\n#ifdef FBCANON\nnth_element(sel.begin(),sel.begin()+W2e,sel.end(),CG);sel.resize(W2e);\n#else\nnth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);\n#endif\n')
rep('else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}','\n#ifdef FBCANON\nelse{int&u=uniq[ht[slot].val];if(pm[u]<pm[id]||(pm[u]==pm[id]&&(cur[props[id]>>9].h<cur[props[u]>>9].h||(cur[props[id]>>9].h==cur[props[u]>>9].h&&cur[props[id]>>9].last<cur[props[u]>>9].last))))u=id;}}\n#else\nelse{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}\n#endif\n')
rep('nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);','\n#ifdef FBCANON\nnth_element(uniq.begin(),uniq.begin()+We,uniq.end(),CG);uniq.resize(We);\n#else\nnth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);\n#endif\n')
# order-independent checksums
a='fbChk=(fbChk^s.h^v^(uint64_t)s.cost^((uint64_t)(uint16_t)s.last<<48)^((uint64_t)(uint16_t)s.dcrit<<32))*0x9E3779B97F4A7C15ULL+k;'
rep(a,'\n#ifdef FBCANON\n{uint64_t z_=(s.h^v^(uint64_t)s.cost^((uint64_t)(uint16_t)s.last<<48)^((uint64_t)(uint16_t)s.dcrit<<32))*0x9E3779B97F4A7C15ULL+k;z_^=z_>>29;fbChk+=z_*0xBF58476D1CE4E5B9ULL;}\n#else\n'+a+'\n#endif\n')
i0=s.index('{uint64_t a,b;memcpy(&a,&xD[(size_t)s.hist*2],8);');i1=s.index('}}\nFBP(8)',i0)
blk=s[i0:i1+1]
cb=blk.replace('fbChk2=(fbChk2^a^(b<<1))*0x9E3779B97F4A7C15ULL+k;','uint64_t c2_=(a^(b<<1))*0x9E3779B97F4A7C15ULL+k;').replace('fbChk2=(fbChk2^(uint16_t)g[x])*0x100000001B3ULL;','c2_=(c2_^(uint16_t)g[x])*0x100000001B3ULL;')
assert cb!=blk and cb.count('c2_')==3,cb
cb=cb[:-1]+'c2_^=c2_>>31;fbChk2+=c2_*0xBF58476D1CE4E5B9ULL;}'
s=s[:i0]+'\n#ifdef FBCANON\n'+cb+'\n#else\n'+blk+'\n#endif\n'+s[i1+1:]
open(sys.argv[2],'w').write(s)

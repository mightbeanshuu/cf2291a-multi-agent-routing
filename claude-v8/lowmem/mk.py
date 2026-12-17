#!/usr/bin/env python3
# mk.py GROUPS OUT.cpp : apply edit groups to base.cpp. Groups: R=drop proposal cost array (recompute regret for children)
#  F=branchy selection filter  P=path pool (+compaction)  A=lazy/static buffers (slots, props, hash)
import sys
g=sys.argv[1]; s=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/lowmem/base.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a));s=s.replace(a,b)
if 'R' in g:
    rep('U4*__restrict PP,long long*__restrict PR,size_t np','U4*__restrict PP,size_t np')
    rep('PR[np]=reg;PP[np++]','PP[np++]')
    rep('pm.data(),props.data(),pr.data(),np,cf)','pm.data(),props.data(),np,cf)')
    rep('c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]','{long long aO=cO2[t]-cO2[c.Kq4],aP=cP2[t]-cP2[c.Kq4];for(int v=c.Kq4>>6;v<=(t-1)>>6&&c.Kq4<t;v++){uint64_t x=c.pl[v];if(v==(c.Kq4>>6))x&=~0ULL<<(c.Kq4&63);if(v==((t-1)>>6)&&(t&63))x&=(1ULL<<(t&63))-1;while(x){const int y=(v<<6)+__builtin_ctzll(x);x&=x-1;aO-=oR[y];aP-=pR[y];}}c.cost+=oR[t]*aP-pR[t]*aO;}c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]')
    rep('c.h^=zh[t];c.cost+=pr[id];','c.h^=zh[t];')
    if 'A' in g:
        rep('vector<U4> props;vector<float> pm;vector<long long> pr;props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.reserve(props.size());','static vector<U4> props;static vector<float> pm;')
    else:
        rep('vector<long long> pr;','');rep('pr.reserve(props.size());','')
    rep('if(np+n>pr.size()){pr.resize((np+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}','if(np+n>pm.size()){pm.resize((np+n)*5/4);props.resize(pm.size());}')
elif 'A' in g:
    rep('vector<U4> props;vector<float> pm;vector<long long> pr;props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.reserve(props.size());','static vector<U4> props;static vector<float> pm;static vector<long long> pr;')
    rep('if(np+n>pr.size()){pr.resize((np+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}','if(np+n>pm.size()){pm.resize((np+n)*5/4);props.resize(pm.size());pr.resize(pm.size());}')
if 'F' in g:
    rep('{if(sB.size()<P)sB.resize(P);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}',
        '{sel.clear();const float*pp=pm.data();for(size_t i=0;i<P;i++)if(pp[i]>=thr)sel. push_back((int)i);}')
if 'P' in g:
    rep('double val;int hist;short last','double val;int hist,nd;short last')
    rep('s.cost=Csm;s.last=-1;s.hist=0;','s.cost=Csm;s.last=-1;s.hist=0;s.nd=0;')
    rep('vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);\n','static vector<U4>pool,mk;pool.assign(1,0);\n')
    rep('const int idx=(int)nxt.size()-1;hp[(size_t) k*W+idx]=q.parent;ha[(size_t) k*W+idx]=(short)t;','pool. push_back((U4)c.nd<<9|t);c.nd=(int)pool.size()-1;')
    rep('if(nxt.empty())return{};cur.swap(nxt);}','if(nxt.empty())return{};cur.swap(nxt);if((k&63)==63){mk.assign(pool.size(),~0u);mk[0]=0;for(auto&s:cur)for(U4 x=s.nd;mk[x]==~0u;x=pool[x]>>9)mk[x]=0;U4 m=1;for(size_t i=1;i<pool.size();i++)if(!mk[i]){mk[i]=m;pool[m++]=mk[pool[i]>>9]<<9|(pool[i]&511);}pool.resize(m);for(auto&s:cur)s.nd=mk[s.nd];}}')
    rep('for(int i=0;i<(int)cur.size();i++){int idx=i,nx=-1;double v=0;for(int k=n-1;k>=0;k--){const int t=ha[(size_t) k*W+idx];if(nx>=0)v+=W0[(size_t) t*n+nx];nx=t;idx=hp[(size_t) k*W+idx];}cur[i].val=v;}',
        'for(int i=0;i<(int)cur.size();i++){U4 idx=cur[i].nd;int nx=-1;double v=0;for(int k=n-1;k>=0;k--){const int t=pool[idx]&511;if(nx>=0)v+=W0[(size_t) t*n+nx];nx=t;idx=pool[idx]>>9;}cur[i].val=v;}')
    rep('vector<int>order(n);int idx=bi;for(int k=n-1;k>=0;k--){order[k]=sm[ha[(size_t) k*W+idx]];idx=hp[(size_t) k*W+idx];}',
        'vector<int>order(n);U4 idx=cur[bi].nd;for(int k=n-1;k>=0;k--){order[k]=sm[pool[idx]&511];idx=pool[idx]>>9;}')
if 'B' in g:
    # A' : like A but reserve by the planned width We0 (not the 3x controller cap W) so nothing is reallocated
    rep('vector<U4> props;vector<float> pm;vector<long long> pr;props.resize((size_t)W*min(n,D2+8));pm.resize(props.size());pr.reserve(props.size());',
        'const int We0=(fbSoft>0&&fbW0>0)?min(W,fbW0):W;static vector<U4> props;static vector<float> pm;static vector<long long> pr;{size_t e=(size_t)We0*min(n,D2+8);props.reserve(e);pm.reserve(e);pr.reserve(e);}')
    rep('if(np+n>pr.size()){pr.resize((np+n)*5/4);if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}','if(np+n>pm.size()){pm.resize((np+n)*5/4);props.resize(pm.size());pr.resize(pm.size());}')
    rep('if(inc){xF.resize((size_t) 2*W*n);xD.resize((size_t) 4*W);for(int i=2*W-1;i>0;i--)fr. push_back(i);}','if(inc){xF.reserve((size_t)2*We0*n);xD.reserve(4*We0);xF.resize(n);xD.resize(2);}')
if 'A' in g or 'B' in g:
    rep('vector<St>cur,nxt;cur.reserve(W);nxt.reserve(W);','static vector<St>cur,nxt;cur.clear();nxt.clear();')
    rep('const size_t HT=(size_t) 1<<hb;struct HE{uint64_t key;int stamp;int val;};vector<HE>ht(HT,HE{0,-1,0});vector<int>sel,uniq,sB;vector<double>samp;',
        'struct HE{uint64_t key;int stamp;int val;};static vector<HE>ht;static int hO=0;hO+=n+1;static vector<int>sel,uniq,sB;static vector<double>samp;')
    rep('vector<short>xF;vector<double>xD;vector<int>fr,pc;','static vector<short>xF;static vector<double>xD;static vector<int>fr,pc;int nS=1;fr.clear();')
    if 'A' in g:rep('if(inc){xF.resize((size_t) 2*W*n);xD.resize((size_t) 4*W);for(int i=2*W-1;i>0;i--)fr. push_back(i);}','if(inc){xF.resize(n);xD.resize(2);}')
    rep('int hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;','int hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;if(ht.size()<(1u<<hl))ht.resize(1u<<hl,HE{0,-1,0});const int hk=hO+k;')
    rep('while(ht[slot].stamp==k&&ht[slot].key!=key)','while(ht[slot].stamp==hk&&ht[slot].key!=key)')
    rep('if(ht[slot].stamp!=k){ht[slot]=HE{key,k,(int)uniq.size()};','if(ht[slot].stamp!=hk){ht[slot]=HE{key,hk,(int)uniq.size()};')
    rep('size_t z=z0;if(!own){z=fr.back();fr.pop_back();}','size_t z=z0;if(!own){if(fr.empty()){z=nS++;xF.resize(nS*(size_t)n);xD.resize(nS*2);}else{z=fr.back();fr.pop_back();}}')
open(sys.argv[2],'w').write(s)

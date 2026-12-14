#!/usr/bin/env python3
# mkfrag.py : compact/c5.cpp (= v14K1 beam source) -> frag/f1.cpp
#  + ROUTE_CLOCK clock scaling (judge-equivalent budget)
#  + ROUTE_FRAG=file : fragments (one per line, 1-based agent ids in order) are forced contiguous in the
#    prefix beam (forced successor links). Lookahead lists, AP steering, windows and precedence are made
#    fragment-aware. With ROUTE_FRAG unset the beam is unchanged.
import os
D = os.path.dirname(os.path.abspath(__file__))
s = open(D + '/../compact/c5.cpp').read()
def rep(a, b):
    global s
    assert s.count(a) == 1, a[:80]
    s = s.replace(a, b, 1)

L = s.split('\n'); s = s.replace(L[0], '// frag f1: c5 (v14K1 beam) + ROUTE_CLOCK + ROUTE_FRAG forced fragment links (oracle contraction test)', 1)
# 1. clock
rep('auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};',
    'static const double CLK=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1.0;auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};')
open(D + '/k1clk.cpp', 'w').write(s.replace('// frag f1: c5 (v14K1 beam) + ROUTE_CLOCK + ROUTE_FRAG forced fragment links (oracle contraction test)','// frag k1clk: c5 (v14K1 beam) + ROUTE_CLOCK only',1))
# 2. globals
rep('static std::vector<float> gARC;', 'static std::vector<int> gFN,gFP;static std::vector<float> gARC;')
# 3. AP steering knows fragments
rep('if(i!=j&&abs(i-j)<=band){', 'if(i!=j&&abs(i-j)<=band&&(gFN.empty()||((gFN[a]<0||gFN[a]==b)&&(gFP[b]<0||gFP[b]==a)))){')
rep('C[(size_t)n*N1+n]=BIG;', 'if(!gFN.empty())for(int a=0;a<n;a++){if(gFN[a]>=0)C[(size_t)a*N1+n]=BIG;if(gFP[a]>=0)C[(size_t)n*N1+a]=BIG;}C[(size_t)n*N1+n]=BIG;')
# 4. rank-space forced links
rep('vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;',
    'vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;\nconst bool frag=!gFN.empty();vector<int> fN(n,-1),fP(n,-1);if(frag)for(int t=0;t<n;t++){const int a=sm[t];if(gFN[a]>=0)fN[t]=rk[gFN[a]];if(gFP[a]>=0)fP[t]=rk[gFP[a]];}')
# 5. lookahead candidate lists: member's incoming = its fragment predecessor only, outgoing = successor only;
#    nobody else links into a non-head member or out of a non-tail member
rep('int c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)y*n+x]&&abs(y-x)<=fbHB&&lR[y]+1<=rR[x]&&rR[y]+1>=lR[x]){',
    'int c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)y*n+x]&&(fP[x]>=0?y==fP[x]:(fN[y]<0&&abs(y-x)<=fbHB&&lR[y]+1<=rR[x]&&rR[y]+1>=lR[x]))){')
rep('c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)x*n+y]&&abs(y-x)<=fbHB&&lR[x]+1<=rR[y]&&rR[x]+1>=lR[y]){',
    'c=0;for(int y=0;y<n;y++)if(y!=x&&adjacency[(size_t)x*n+y]&&(fN[x]>=0?y==fN[x]:(fP[y]<0&&abs(y-x)<=fbHB&&lR[x]+1<=rR[y]&&rR[x]+1>=lR[y]))){')
# 6. non-head members never generated freely
rep('vector<int> rrv(n+1,-1)', 'if(frag)for(int t=0;t<n;t++)if(fP[t]>=0)for(int d=0;d<n;d++)FM[(size_t)d*WD+(t>>6)]&=~(1ULL<<(t&63));\nvector<int> rrv(n+1,-1)')
# 7. generation: forced successor emitted directly
a = '{const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:(maxL>k?2:0))|(anyPred?4:0);long long cf[2]={0,0};'
assert s.count(a) == 1
b = ('if(frag&&last>=0&&fN[last]>=0){const int t=fN[last];bool ok=lR[t]<=k&&(!restricted||rR[t]<=dc)&&!((s.pl[t>>6]>>(t&63))&1);'
     'if(ok&&anyPred){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~s.pl[pW[j]]){ok=false;break;}}'
     'if(ok){long long aO=0,aP=0;const int m=s.minRank;for(int w=m>>6;w<=(t>>6);w++){uint64_t x=~s.pl[w];if(w==(m>>6))x&=~0ULL<<(m&63);if(w==(t>>6))x&=(1ULL<<(t&63))-1;while(x){const int y=(w<<6)+__builtin_ctzll(x);x&=x-1;aO+=oR[y];aP+=pR[y];}}'
     'const long long reg=oR[t]*aP-pR[t]*aO;if(reg<=room){pm[np]=(float)(base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*X.q*(double)aLO[t]:0.0));props[np++]=(uint32_t)pi<<9|t;}}}\nelse '
     '{const bool R=restricted||useF;const int F=(inc?1:0)|(R?8:((maxL>k||frag)?2:0))|(anyPred?4:0);long long cf[2]={0,0};')
s = s.replace(a, b, 1)
# 8. main: read fragments, tighten windows, merge precedence for the beam
a = 'FBIn FI{n,L,B,Q,o.data(),pin.data(),pout.data(),SFb.data(),RFb.data(),&in,lt.data(),rt.data()};'
b = r'''vector<vector<int>> inF=in;
if(const char*ff=getenv("ROUTE_FRAG")){FILE*fp=fopen(ff,"r");if(fp){gFN.assign(n,-1);gFP.assign(n,-1);char line[1<<14];int nf=0,nm=0;
while(fgets(line,sizeof line,fp)){vector<int> A;char*q=line;while(*q){while(*q==' '||*q=='\t')q++;if(*q<'0'||*q>'9')break;A.push_back(atoi(q)-1);while(*q>='0'&&*q<='9')q++;}
if(A.size()<2)continue;bool ok=true;for(int x:A)if(x<0||x>=n||gFN[x]>=0||gFP[x]>=0)ok=false;if(!ok)continue;
int lA=-1<<29,rA=1<<29;for(int t=0;t<(int)A.size();t++){lA=max(lA,lt[A[t]]-t);rA=min(rA,rt[A[t]]-t);}if(lA>rA)continue;
for(int t=0;t<(int)A.size();t++){lt[A[t]]=lA+t;rt[A[t]]=rA+t;if(t){gFN[A[t-1]]=A[t];gFP[A[t]]=A[t-1];inF[A[t]].push_back(A[t-1]);}}
for(int t=1;t<(int)A.size();t++)for(int z:in[A[t]]){bool inside=false;for(int x:A)inside|=x==z;if(!inside)inF[A[0]].push_back(z);}
nf++;nm+=A.size();}fclose(fp);
{vector<vector<int>> oF(n);for(int v=0;v<n;v++)for(int u:inF[v])oF[u].push_back(v);vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=inF[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:oF[top[t]])if(!--deg[v])top.push_back(v);
if((int)top.size()==n){for(int u:top)for(int v:oF[u])lt[v]=max(lt[v],lt[u]+1);for(int t=n-1;t>=0;t--)for(int v:oF[top[t]])rt[top[t]]=min(rt[top[t]],rt[v]-1);}}
if(getenv("ROUTE_FRAGV"))fprintf(stderr,"FRAG %d fragments %d members\n",nf,nm);}}
FBIn FI{n,L,B,Q,o.data(),pin.data(),pout.data(),SFb.data(),RFb.data(),&inF,lt.data(),rt.data()};'''
rep(a, b)
# 9. diagnostics (ROUTE_FRAGV): beam best score, fragment contiguity of the beam order, SA-vs-beam winner
rep('fbSecUsed=elapsed()-fb0;', 'fbSecUsed=elapsed()-fb0;if(getenv("ROUTE_FRAGV")){int br=0;if(fbHave&&!gFN.empty()){vector<int> ps(n);for(int k=0;k<n;k++)ps[fbBest[k]]=k;for(int a=0;a<n;a++)if(gFN[a]>=0&&ps[gFN[a]]!=ps[a]+1)br++;}fprintf(stderr,"BEAM %.6f broken %d sec %.3f W %d\\n",fbHave?score(fbE):-1.,br,fbSecUsed,fbWUsed);}')
rep('fbWon=1;', 'fbWon=1;if(getenv("ROUTE_FRAGV"))fprintf(stderr,"BEAMWON\\n");')
open(D + '/f1.cpp', 'w').write(s)
print('ok', len(s))

from pathlib import Path
root=Path(__file__).resolve().parent
base=(root.parent/'codex-914/baseline.cpp').read_text();a=base.index('struct FBIn{');b=base.index('typedef unsigned long long ull;',a);s=base[a:b]
s=s.replace('static double fbAuction=0;', 'static double fbLook2=0;static int fbLookK=4;\nstatic double fbAuction=0;')
marker='uniq.clear();skey.clear();'
insert=r'''if(fbLook2>0&&inc&&k+1<n){
vector<float> deltaLo(n,0.f);vector<int> touched,choices;vector<int> seen(n,-1);int serial=0;
for(int id:sel){const Pr&pr=props[id];const St&s=cur[pr.parent];int t=pr.t;const uint8_t*qi=xB.data()+(size_t)pr.parent*AB,*qo=qi+n;const float*lo=xF.data()+(size_t)pr.parent*n;
St c=s;c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);if(rR[t]==n-1)c.U++;int dc=computeD(c,k+1);if(dc<0){pm[id]=-1e100;continue;}
double inLoss=0;for(int e=rIs[t];e<rIs[t+1];e++){const int x=rIx[e],idx=rIi[e];if(placed(c,x)||qi[x]!=idx)continue;int ni=nxU(c.pl,hIC.data()+(size_t)x*HK,idx+1);inLoss+=(double)hV[(size_t)x*H1+idx]-hV[(size_t)x*H1+ni];}
auto addLo=[&](int x,float v){if(deltaLo[x]==0)touched.push_back(x);deltaLo[x]+=v;};
const short*tc=hOC.data()+(size_t)t*HK;const float*tv=hOV.data()+(size_t)t*HK;int tj=qo[t];float outBest=tj<HK?tv[tj]:hOF[t];
if(tj<HK){int j2=nxU(c.pl,tc,tj+1);addLo(tc[tj],-(tv[tj]-(j2<HK?tv[j2]:hOF[t])));}
for(int e=rOs[t];e<rOs[t+1];e++){int x=rOx[e],idx=rOi[e];if(placed(c,x))continue;int j=qo[x];const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;
if(idx==j){int j2=nxU(c.pl,oc,j+1);if(j2<HK){int j3=nxU(c.pl,oc,j2+1);addLo(oc[j2],ov[j2]-(j3<HK?ov[j3]:hOF[x]));}}
else if(idx>j){int j2=nxU(c.pl,oc,j+1);if(j2>idx)addLo(oc[j],ov[idx]-(j2<HK?ov[j2]:hOF[x]));}}
choices.clear();serial++;
auto addChoice=[&](int v){if(v<0||seen[v]==serial||placed(c,v)||lR[v]>k+1||rR[v]<k+1||rR[v]>dc)return;seen[v]=serial;
if(hasPred[v]){const uint64_t*pb=predB.data()+(size_t)v*WD;for(int w=0;w<WD;w++)if(pb[w]&~c.pl[w])return;}choices.push_back(v);};
int got=0;for(int j=tj;j<HK&&got<fbLookK;j++){int v=tc[j];if(v<0)break;if(!placed(c,v)){addChoice(v);got++;}}
int cheap=0;for(int ww=s.minRank>>6;ww<WD&&cheap<fbLookK;ww++){uint64_t bb=~c.pl[ww];while(bb&&cheap<fbLookK){int v=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;if(lR[v]<=k+1&&rR[v]<=dc){addChoice(v);cheap++;}}}
double nextBest=-1e100;for(int v:choices){long long ao=cO2[v]-cO2[s.minRank],ap=cP2[v]-cP2[s.minRank];
if(v>s.minRank)for(int ww=s.minRank>>6;ww<=(v-1)>>6;ww++){uint64_t bb=c.pl[ww];if(ww==(s.minRank>>6))bb&=~0ULL<<(s.minRank&63);if(ww==((v-1)>>6)&&(v&63))bb&=(1ULL<<(v&63))-1;while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;ao-=oR[x];ap-=pR[x];}}
long long reg=oR[v]*ap-pR[v]*ao;if(s.cost+pr.reg+reg>I.B)continue;int vi=qi[v];if(vi<HK&&hIC[(size_t)v*HK+vi]==t)vi=nxU(c.pl,hIC.data()+(size_t)v*HK,vi+1);
double value=(double)Wt[(size_t)t*n+v]-invB*(double)reg-fbHT*((double)hV[(size_t)v*H1+vi]+lo[v]+deltaLo[v]+auction[v]);nextBest=max(nextBest,value);}
if(nextBest>-1e90)pm[id]+=fbLook2*(nextBest-fbHT*(outBest+inLoss));
for(int x:touched)deltaLo[x]=0;touched.clear();
}}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
header='#include <vector>\n#include <algorithm>\n#include <numeric>\n#include <cstdint>\n#include <cmath>\n#include <cstring>\n#include <functional>\n#define FBKMIN 8\n'
(root/'beam-look2.h').write_text(header+s)
d=(root.parent/'codex-912/beam.cpp').read_text().replace('beam-dynamic.h','beam-look2.h').replace('fbDyn=setting("DB_WEIGHT",0);fbDynPeriod=setting("DB_PERIOD",8);','fbLook2=setting("DB_LOOK2",0);fbLookK=setting("DB_LK",4);fbAuction=setting("DB_AUCTION",1);fbHT=setting("DB_HT",.5);')
(root/'look2.cpp').write_text(d)
(root/'look2-full.cpp').write_text(base[:a]+s+base[b:])

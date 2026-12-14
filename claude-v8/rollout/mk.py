# mk.py base.cpp pf.cpp : prefix-portfolio variant (env ROUTE_PF* knobs), sparse family only
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:70],s.count(a));s=s.replace(a,b)
# globals
rep('static double fbKill=1e9;','static double fbKill=1e9;static std::vector<std::vector<int>> fbPre;static int fbPreK=0;static double fbNoise=0;static unsigned long long fbNS=1;')
# per-beam prefix tables (rank space) + noise rng
rep('vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);',
'''vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);
const int PK=min(n,fbPreK);vector<vector<int>> PRr;vector<vector<uint64_t>> PRh;for(const auto&P:fbPre){if((int)P.size()<PK)continue;vector<int> a(PK);vector<uint64_t> hh(PK+1,0);for(int i=0;i<PK;i++){a[i]=rk[P[i]];hh[i+1]=hh[i]^zh[a[i]];}PRr.push_back(a);PRh.push_back(hh);}
const bool usePre=PK>0&&!PRr.empty();uint64_t nzs=fbNS*0x9E3779B97F4A7C15ULL+1;auto nz=[&]()->double{if(fbNoise<=0)return 0.0;nzs^=nzs<<13;nzs^=nzs>>7;nzs^=nzs<<17;return fbNoise*(double)(nzs>>11)*(1.0/9007199254740992.0);};''')
# forced-prefix branch at the start of each state's proposal generation
rep('int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));',
'''if(usePre&&k<PK){if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}
for(size_t j=0;j<PRr.size();j++){if(s.h!=PRh[j][k]||(k>0&&last!=PRr[j][k-1]))continue;const int t=PRr[j][k];bool dup=false;for(size_t j2=0;j2<j;j2++)if(PRr[j2][k]==t&&s.h==PRh[j2][k]&&(k==0||last==PRr[j2][k-1])){dup=true;break;}if(dup||placed(s,t))continue;
long long o1=0,p1=0;for(int x=s.minRank;x<t;x++)if(!placed(s,x)){o1+=oR[x];p1+=pR[x];}const long long reg=oR[t]*p1-pR[t]*o1;
bool ok=lR[t]<=k&&rR[t]<=dc&&reg<=room;if(ok&&anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){ok=false;break;}}
if(ok){pm[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);props[np++]=Pr{reg,pi,(short)t};}}
continue;}
int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));''')
# noise in keys (2 sites)
rep('(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};','(aLO[t]+auction[t])):0.0)+nz();PP[np++]=Pr{reg,pi,(short)t};',2)
# portfolio before the main rounds (sparse iid only)
rep('const double R0F=getenv("ROUTE_R0F")?atof(getenv("ROUTE_R0F")):R0F0;',
'''const double R0F=getenv("ROUTE_R0F")?atof(getenv("ROUTE_R0F")):R0F0;
const int PF=getenv("ROUTE_PF")?atoi(getenv("ROUTE_PF")):0;const bool pfDiag=getenv("ROUTE_PFDIAG")!=nullptr;
if((spIid||getenv("ROUTE_PFALL"))&&getenv("ROUTE_PFFILE")){FILE*f=fopen(getenv("ROUTE_PFFILE"),"r");vector<int> od;int x;while(f&&fscanf(f,"%d",&x)==1)od.push_back(x-1);if(f)fclose(f);fbPre.clear();if((int)od.size()==n){fbPre.push_back(od);fbPreK=max(1,(int)((getenv("ROUTE_PFK")?atof(getenv("ROUTE_PFK")):.1)*n));}}
if((spIid||getenv("ROUTE_PFALL"))&&PF>0&&fbHave){const int PFW=getenv("ROUTE_PFW")?atoi(getenv("ROUTE_PFW")):300;const double PFK=getenv("ROUTE_PFK")?atof(getenv("ROUTE_PFK")):.1;const double PFN=getenv("ROUTE_PFN")?atof(getenv("ROUTE_PFN")):3e-4;
const int PFM=getenv("ROUTE_PFM")?atoi(getenv("ROUTE_PFM")):1;const int PFV=getenv("ROUTE_PFV")?atoi(getenv("ROUTE_PFV")):0;const double PFT=getenv("ROUTE_PFT")?atof(getenv("ROUTE_PFT")):.4;
vector<pair<double,vector<int>>> pool;pool.push_back({score(fbE),fbBest});const double sv0=score(fbE);const double tp0=elapsed();
const double svHT=fbHT,svAu=fbAuction;
for(int v=1;v<=PF&&elapsed()<fb0+FBSEC*PFT;v++){double lm=fbLam;fbNoise=0;fbNS=v;
 if(PFV==0){fbNoise=PFN;}
 else if(PFV==1){const double L[]={1.25,.8,1.5,.67,1.12,.9};lm=fbLam*L[(v-1)%6];}
 else if(PFV==2){const int c=(v-1)%3;if(c==0)fbNoise=PFN;else if(c==1)lm=fbLam*1.25;else lm=fbLam*.8;}
 else if(PFV==3){const double H[]={.25,.75,1.0,.35};fbHT=H[(v-1)%4];}
 const vector<int> od=fastBeam(FI,PFW,FBD1,FBD2,FBK,lm,Gest,[&](){return elapsed()>fbEnd;});fbNoise=0;fbHT=svHT;fbAuction=svAu;const double sc=take(od);if(sc>=0)pool.push_back({sc,od});
 if(pfDiag)fprintf(stderr,"PF v=%d sc=%.5f t=%.3f\\n",v,sc,elapsed());}
sort(pool.begin()+1,pool.end(),[](const pair<double,vector<int>>&a,const pair<double,vector<int>>&b){return a.first>b.first;});
if(const char*dd=getenv("ROUTE_PFDUMP")){for(size_t j=0;j<pool.size();j++){char fn[512];snprintf(fn,sizeof fn,"%s_%d_%.5f.out",dd,(int)j,pool[j].first);FILE*f=fopen(fn,"w");if(f){for(int x:pool[j].second)fprintf(f,"%d ",x+1);fprintf(f,"\\n");fclose(f);}}}
if(const char*st=getenv("ROUTE_PFSTUDY")){const double svL=fbLam;for(int X:{300,1000,2500}){if(!strstr(st,X==300?"a":X==1000?"b":"c"))continue;for(size_t j=0;j<pool.size();j++){fbPre.assign(1,pool[j].second);fbPreK=max(1,(int)(PFK*n));const double t0=elapsed();const vector<int> od=fastBeam(FI,X,FBD1,FBD2,FBK,svL,Gest,[&](){return false;});fbPre.clear();fbPreK=0;double sc=-1;if((int)od.size()==n){Eval z=eval(od);sc=z.c>B?-1:score(z);}fprintf(stderr,"STUDY W=%d j=%d narrow=%.5f comp=%.5f dt=%.3f\\n",X,(int)j,pool[j].first,sc,elapsed()-t0);}}fflush(stderr);exit(0);}
fbPre.clear();if(pool.size()>1&&pool[1].first>sv0){for(int j=1;j<(int)pool.size()&&(int)fbPre.size()<PFM;j++)fbPre.push_back(pool[j].second);if(getenv("ROUTE_PFINC0"))fbPre.push_back(pool[0].second);fbPreK=max(1,(int)(PFK*n));}
if(pfDiag)fprintf(stderr,"PF pool=%d base=%.5f best=%.5f forced=%d tpf=%.3f\\n",(int)pool.size(),sv0,pool.size()>1?pool[1].first:0.0,(int)fbPre.size(),elapsed()-tp0);}''')
rep('fbHG=0;fbHM=0;\nfbSecUsed=elapsed()-fb0;','fbHG=0;fbHM=0;fbPre.clear();fbPreK=0;\nfbSecUsed=elapsed()-fb0;')
rep('if(wall&&sr<0)fbLam*=1.3;','if(wall&&sr<0)fbLam*=1.3;if(getenv("ROUTE_PFDIAG"))fprintf(stderr,"MAIN rd=%d sr=%.5f Wm=%d t=%.3f wavg=%.0f\\n",rd,sr,Wm,elapsed(),fbWavg);')
open(sys.argv[2],'w').write(s)

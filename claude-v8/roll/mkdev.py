# builds dev.cpp (rollout autopsy instrumentation) from base.cpp (= releases/v14a1)
import sys
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/roll/'
s=open(D+'base.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:80],s.count(a))
    s=s.replace(a,b)
rep('static std::vector<float> gARC;','''static int rlArm=0,rlK=120,rlMode=0;static std::vector<int> rlPre;static int rlD[3]={-1,-1,-1};static double rlSkipC=0,rlSkipW=0;
struct RLS{int d,rank,idx,We;double pm,val;long long cost;std::vector<int> pre;};static std::vector<RLS> rlOut;static int rlWinRank[3]={-1,-1,-1};static std::vector<int> rlTrR,rlTrW;static std::vector<double> rlTrG;
static std::vector<float> gARC;''')
rep('vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;\n','vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;\nconst bool dump=rlArm;rlArm=0;vector<int> preR;for(int x:rlPre)preR.push_back(rk[x]);const int FL=(int)preR.size();vector<vector<int>> dRank(3);vector<double> npm;vector<vector<int>> aRank;vector<double> aGap;if(dump&&(rlMode&2)){aRank.resize(n);aGap.assign(n,0);}\n')
rep('for(int pi=0;pi<(int)cur.size();pi++){\nconst St&s=cur[pi];',
 'for(int pi=0;pi<(int)cur.size();pi++){\nif(k<FL){const St&s=cur[pi];const int t=preR[k];if(placed(s,t))continue;long long aO=0,aP=0;for(int y=0;y<t;y++)if(!placed(s,y)){aO+=oR[y];aP+=pR[y];}const long long reg=oR[t]*aP-pR[t]*aO;if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}pm[np]=0;props[np++]=Pr{reg,pi,(short)t};continue;}\nconst St&s=cur[pi];')
rep('nxt.clear();\nif(fbSelA)','nxt.clear();npm.clear();\nif(fbSelA)')
rep('c.hist=idx;\n','c.hist=idx;if(dump)npm.push_back(pm[id]);\n')
rep('cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}\n','''cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}
if(dump&&(rlMode&2)){const int m=(int)cur.size();vector<int> ord(m);iota(ord.begin(),ord.end(),0);sort(ord.begin(),ord.end(),[&](int a,int b){return npm[a]>npm[b];});aRank[k].assign(m,0);for(int r=0;r<m;r++)aRank[k][ord[r]]=r;aGap[k]=npm[ord[0]]-npm[ord[m-1]];}
if(dump&&(rlMode&1))for(int j=0;j<3;j++)if(k+1==rlD[j]){const int m=(int)cur.size();vector<int> ord(m);iota(ord.begin(),ord.end(),0);sort(ord.begin(),ord.end(),[&](int a,int b){return npm[a]>npm[b];});
vector<int>&RR=dRank[j];RR.assign(m,0);for(int r=0;r<m;r++)RR[ord[r]]=r;vector<int> picks;for(int r=0;r<min(m,20);r++)picks.push_back(r);
const int rest=rlK-20;if(m>20&&rest>0)for(int i=0;i<rest;i++){int r=(int)llround(20.0*pow((m-1)/20.0,(i+1.0)/rest));if(r>=m)r=m-1;if(r>picks.back())picks.push_back(r);}
for(int r:picks){const int idx=ord[r];RLS e;e.d=k+1;e.rank=r;e.idx=idx;e.We=m;e.pm=npm[idx];e.val=cur[idx].val;e.cost=cur[idx].cost;e.pre.resize(k+1);int ix=idx;for(int kk=k;kk>=0;kk--){e.pre[kk]=sm[ha[(size_t)kk*W+ix]];ix=hp[(size_t)kk*W+ix];}rlOut.push_back(e);}}
''')
rep('if(bi<0)return {};\n','if(bi<0)return {};\nif(dump){int ix=bi;for(int kk=n-1;kk>=0;kk--){for(int j=0;j<3;j++)if(kk+1==rlD[j]&&!dRank[j].empty())rlWinRank[j]=dRank[j][ix];ix=hp[(size_t)kk*W+ix];}}\nif(dump&&(rlMode&2)){rlTrR.assign(n,-1);rlTrW.assign(n,0);rlTrG.assign(n,0);int ix=bi;for(int kk=n-1;kk>=0;kk--){if(!aRank[kk].empty()){rlTrR[kk]=aRank[kk][ix];rlTrW[kk]=(int)aRank[kk].size();rlTrG[kk]=aGap[kk];}ix=hp[(size_t)kk*W+ix];}}\n')
rep('return max(processCpuSeconds()-cpu0,wall*limit/wallCap);','return max(processCpuSeconds()-cpu0-rlSkipC,(wall-rlSkipW)*limit/wallCap);')
rep('FastInput fi;int n=fi.number();','FastInput fi;int n=fi.number();rlMode=getenv("ROUTE_ROLL")?atoi(getenv("ROUTE_ROLL")):0;if(getenv("ROUTE_ROLLK"))rlK=atoi(getenv("ROUTE_ROLLK"));rlD[0]=n/4;rlD[1]=n/2;rlD[2]=3*n/4;')
old='fbRd=rd;const double tr0=elapsed();const double sr=take(fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;},nullptr,rd>0?FBDUAL:0,.2,.5));'
new='''fbRd=rd;const double tr0=elapsed();rlArm=(rlMode!=0);rlOut.clear();for(int j=0;j<3;j++)rlWinRank[j]=-1;const vector<int> rlRes=fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){return elapsed()>fbHard;},nullptr,rd>0?FBDUAL:0,.2,.5);const double sr=take(rlRes);
if(rlMode){const double c0=processCpuSeconds();const auto w0=Clock::now();const double fsS=fbSoft,fwS=fbWavg;fbSoft=0;
auto tobj=[&](const vector<int>&cp)->double{if((int)cp.size()!=n)return -99;Eval z=eval(cp);if(z.c>B)return -98;return log(max(1e-100,Q+z.g))-double(z.c)/B-.002*z.e;};
if(rlMode&2){cerr<<"RLTRACE "<<rd<<" "<<n;for(int kk=0;kk<n;kk++)cerr<<" "<<rlTrR[kk]<<"/"<<rlTrW[kk];cerr<<"\\n";}
cerr<<"RLROUND "<<rd<<" lam "<<fbLam<<" Gest "<<Gest<<" Wavg "<<fbWavg<<" beamobj "<<tobj(rlRes)<<" win "<<rlWinRank[0]<<" "<<rlWinRank[1]<<" "<<rlWinRank[2]<<" n "<<n<<"\\n";
vector<int> rlWs;{const char*q=getenv("ROUTE_ROLLW");string sw=q?q:"400";size_t a=0;while(a<sw.size()){size_t b=sw.find(',',a);if(b==string::npos)b=sw.size();rlWs.push_back(atoi(sw.substr(a,b-a).c_str()));a=b+1;}}
for(const RLS&e:rlOut){double sg=0,se=0;for(size_t i=1;i<e.pre.size();i++){sg+=S[e.pre[i-1]][e.pre[i]];se+=R[e.pre[i-1]][e.pre[i]];}
cerr<<"RL "<<rd<<" "<<e.d<<" "<<e.rank<<" "<<e.We<<" "<<e.pm<<" "<<e.val<<" "<<e.cost<<" "<<sg<<" "<<se;
for(int wc:rlWs){rlPre=e.pre;const vector<int> res=fastBeam(FI,wc,FBD1,FBD2,FBK,fbLam,Gest,[](){return false;},nullptr,rd>0?FBDUAL:0,.2,.5);rlPre.clear();cerr<<" "<<wc<<":"<<tobj(res);}
cerr<<"\\n";}
fbSoft=fsS;fbWavg=fwS;rlOut.clear();rlSkipC+=processCpuSeconds()-c0;rlSkipW+=chrono::duration<double>(Clock::now()-w0).count();}'''
rep(old,new)
print('ok')
# ---- step 2: late rollout rerank (LRR), env ROUTE_LRM (states), ROUTE_LRW (rollout width), ROUTE_LRB (beta, x100), ROUTE_LRD (depth, % of n)
rep('static std::vector<float> gARC;','struct NoTimeUp{bool operator()()const{return false;}};static int lrrArm=0,lrrM=0,lrrW=16,lrrDP=50;static double lrrB=1.0;static std::vector<int> lrrSol;static double lrrSolV=-1e300;static long long lrrCnt=0;\nstatic std::vector<float> gARC;')
rep('const bool dump=rlArm;rlArm=0;','const bool dump=rlArm;rlArm=0;const bool lrr=lrrArm&&lrrM>0;lrrArm=0;const int lrrD=max(1,n*lrrDP/100);')
rep('c.hist=idx;if(dump)npm.push_back(pm[id]);','c.hist=idx;if(dump||lrr)npm.push_back(pm[id]);')
LRR=r"""if(lrr&&k+1==lrrD&&k+1<n){const int m=(int)cur.size();vector<int> ord(m);iota(ord.begin(),ord.end(),0);const int M=min(m,lrrM);partial_sort(ord.begin(),ord.begin()+M,ord.end(),[&](int a,int b){return npm[a]>npm[b];});
auto tob=[&](const vector<int>&a)->double{if((int)a.size()!=n)return NAN;long long tok=I.L0,c=0;double g=0,e=0;for(int q=0;q<n;q++){const int u=a[q];c+=I.pin[u]*tok+I.pout[u]*I.o[u];tok+=I.o[u];if(q){g+=I.S[(size_t)a[q-1]*n+u];e+=I.R[(size_t)a[q-1]*n+u];}}if(c>I.B)return NAN;return log(max(1e-100,I.Q+g))-double(c)/I.B-.002*e;};
vector<double> ro(M,NAN);const double sSC=fbSC,sSF=fbSF,sWa=fbWavg,sSo=fbSoft;fbSoft=0;
for(int i=0;i<M;i++){const int idx=ord[i];vector<int> pre(k+1);int ix=idx;for(int kk=k;kk>=0;kk--){pre[kk]=sm[ha[(size_t)kk*W+ix]];ix=hp[(size_t)kk*W+ix];}
rlPre=pre;const vector<int> res=fastBeam(I,lrrW,D1,D2,K,LAM,Gest,NoTimeUp(),nullptr,dualMode,dualBand,dualMix,potIn,potReg);rlPre.clear();lrrCnt++;
ro[i]=tob(res);if(ro[i]==ro[i]&&ro[i]>lrrSolV){lrrSolV=ro[i];lrrSol=res;}}
fbSC=sSC;fbSF=sSF;fbWavg=sWa;fbSoft=sSo;
double mu=0,mn=1e300;int cnt=0;for(double v:ro)if(v==v){mu+=v;cnt++;mn=min(mn,v);}
if(cnt>0){mu/=cnt;for(int i=0;i<M;i++){const double v=ro[i]==ro[i]?ro[i]:mn;cur[ord[i]].val+=lrrB*(v-mu);}}}
if(dump&&(rlMode&2)){const int m=(int)cur.size();"""
rep('if(dump&&(rlMode&2)){const int m=(int)cur.size();',LRR)
rep('fbRd=rd;const double tr0=elapsed();rlArm=(rlMode!=0);','fbRd=rd;const double tr0=elapsed();rlArm=(rlMode!=0);lrrArm=1;')
rep('const double sr=take(rlRes);','double sr=take(rlRes);if(!lrrSol.empty()){const double s2=take(lrrSol);sr=max(sr,s2);lrrSol.clear();lrrSolV=-1e300;}')
rep('rlD[0]=n/4;','rlD[0]=n/4;if(getenv("ROUTE_LRM"))lrrM=atoi(getenv("ROUTE_LRM"));if(getenv("ROUTE_LRW"))lrrW=max(1,atoi(getenv("ROUTE_LRW")));if(getenv("ROUTE_LRB"))lrrB=atof(getenv("ROUTE_LRB"))/100.0;if(getenv("ROUTE_LRD"))lrrDP=atoi(getenv("ROUTE_LRD"));')
open(D+'dev.cpp','w').write(s)
print('ok2')

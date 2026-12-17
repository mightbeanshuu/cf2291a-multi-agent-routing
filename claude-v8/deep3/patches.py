# patches for deep3 (anchor, replacement) applied to basin/big.cpp by mk.py
G0='static double BIGSEC=getenv("BIGSEC")?atof(getenv("BIGSEC")):4.5;'

# greedy rollout lambda body (shared). Defined right after cur.swap(nxt) of level k: cur = states at depth k+1.
ROLL=r'''vector<short>RL(n);vector<int>RP;
auto roll=[&](int i,double*key,vector<int>*path)->double{St c=cur[i];short*lo=RL.data();double D[2]={0,0};if(inc)fbFull(X,c.pl,c.minRank,lo,D);if(key)*key=c.val-invB*(double)c.cost+(inc?fbHT*(D[0]+D[1]):0);
double v=c.val;if(steer||path){v=0;int idx=i,nx=-1;if(path)path->clear();for(int kk=k;kk>=0;kk--){const int t=ha[(size_t)kk*W+idx];if(path)path->push_back(t);if(nx>=0)v+=(steer?W0:Wt)[(size_t)t*n+nx];nx=t;idx=hp[(size_t)kk*W+idx];}if(path)reverse(path->begin(),path->end());}
for(int kk=k+1;kk<n;kk++){const int dc=c.dcrit;const bool R=dc<n-1;const int F=(inc?1:0)|(R?8:(maxL>kk?2:0))|(anyPred?4:0);long long cf[2]={0,0};
size_t m=gTab[F](c.pl,c.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)dc*WD:nullptr,FM.data()+(size_t)kk*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),c.last>=0?Wt.data()+(size_t)c.last*n:Z.data(),lo,0.0,inc?fbHT*(D[0]+D[1]):0.0,invB,fbHT*X.q,I.B-c.cost,D2,0,pm.data(),props.data(),pr.data(),0,cf);
int ok=0;while(m&&!ok){size_t j=0;for(size_t q=1;q<m;q++)if(pm[q]>pm[j])j=q;const int t=props[j]&511;St b=c;b.pl[t>>6]|=1ULL<<(t&63);b.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);b.cost+=pr[j];b.last=(short)t;if(rR[t]==n-1)b.U++;int mr=b.minRank;while(mr<n&&((b.pl[mr>>6]>>(mr&63))&1))mr++;b.minRank=(short)mr;
if(kk+1<n){int d=computeD(b,kk+1);if(d<0){--m;pm[j]=pm[m];props[j]=props[m];pr[j]=pr[m];continue;}b.dcrit=(short)d;}
if(c.last>=0){v+=(steer?W0:Wt)[(size_t)c.last*n+t];b.val+=Wt[(size_t)c.last*n+t];}c=b;ok=1;if(path)path->push_back(t);if(inc&&kk+1<n)fbUpd(X,c.pl,t,lo,D);}
if(!ok)return -1e300;}
return c.cost>I.B?-1e300:v-(double)c.cost/(double)I.B;};
'''

# measurement: dump key, rollout value and prefix of every state at depth RCK*n (last fastBeam call wins)
dumproll=[(G0,G0+'static double gRK=getenv("RCK")?atof(getenv("RCK")):0;'),
('cur.swap(nxt);}if(steer){','cur.swap(nxt);if(gRK>0&&k+1==(int)(gRK*n)&&getenv("DUMP_F")){'+ROLL+
r'''FILE*df=fopen(getenv("DUMP_F"),"w");fprintf(df,"invB %.12g W %d k %d\n",invB,(int)cur.size(),k+1);auto T0=std::chrono::steady_clock::now();
for(int i=0;i<(int)cur.size();i++){double key;const double r=roll(i,&key,&RP);fprintf(df,"%d %.6f %.6f |",i,key,r);for(int j=0;j<=k;j++)fprintf(df," %d",sm[RP[j]]);fprintf(df," |");for(int j=k+1;j<(int)RP.size();j++)fprintf(df," %d",sm[RP[j]]);fprintf(df,"\n");}
fprintf(stderr,"ROLLT %d states %.4f s\n",(int)cur.size(),std::chrono::duration<double>(std::chrono::steady_clock::now()-T0).count());fclose(df);}
}if(steer){''')]

# ---- pilot: at checkpoint depths, roll out the top-RM states (by key) with a width-RW mini-beam; keep the top RKEEP
# of them by rollout value (RKEEP 0 = keep the whole beam); best rollout completion is a candidate answer.
GP='''
#include <vector>
static std::vector<int> gRCK;static int gRM=getenv("RM")?atoi(getenv("RM")):32,gRW=getenv("RW")?atoi(getenv("RW")):16,gRKEEP=getenv("RKEEP")?atoi(getenv("RKEEP")):0,gRMINW=getenv("RMINW")?atoi(getenv("RMINW")):1000;static double gRDBG=getenv("RDBG")?1:0;'''
MROLL=r'''vector<St>RA,RB;vector<short>LA,LB,RT;vector<double>DA,DB,VA,VB;vector<int>RH,SI;vector<short>RL(n);
auto mroll=[&](int i,int w,vector<int>*path)->double{const int L=n-k-1;RA.assign(1,cur[i]);LA.resize((size_t)w*n);LB.resize((size_t)w*n);DA.assign(2*w,0);DB.assign(2*w,0);VA.assign(w,0);VB.assign(w,0);RH.resize((size_t)L*w);RT.resize((size_t)L*w);
if(inc)fbFull(X,RA[0].pl,RA[0].minRank,LA.data(),DA.data());
{double v=0;int idx=i,nx=-1;for(int kk=k;kk>=0;kk--){const int t=ha[(size_t)kk*W+idx];if(nx>=0)v+=(steer?W0:Wt)[(size_t)t*n+nx];nx=t;idx=hp[(size_t)kk*W+idx];}VA[0]=v;}
if(pr.size()<(size_t)(w+1)*n){pr.resize((size_t)(w+1)*n);props.resize(pr.size());pm.resize(pr.size());}
for(int kk=k+1;kk<n;kk++){size_t np=0;const double off=RA[0].val-invB*(double)RA[0].cost;
for(int a=0;a<(int)RA.size();a++){const St&c=RA[a];const int dc=c.dcrit;const bool R=dc<n-1;const int F=(inc?1:0)|(R?8:(maxL>kk?2:0))|(anyPred?4:0);long long cf[2]={0,0};
np=gTab[F](c.pl,c.minRank,WD,oR.data(),pR.data(),R?EM.data()+(size_t)dc*WD:nullptr,FM.data()+(size_t)kk*WD,cO2.data(),cP2.data(),OPv.data(),pS.data(),pW.data(),pM.data(),c.last>=0?Wt.data()+(size_t)c.last*n:Z.data(),LA.data()+(size_t)a*n,c.val-invB*(double)c.cost-off,inc?fbHT*(DA[2*a]+DA[2*a+1]):0.0,invB,fbHT*X.q,I.B-c.cost,D2,a,pm.data(),props.data(),pr.data(),np,cf);}
if(!np)return -1e300;SI.resize(np);iota(SI.begin(),SI.end(),0);auto cmp=[&](int a,int b){return pm[a]>pm[b];};if(np>(size_t)4*w){nth_element(SI.begin(),SI.begin()+4*w,SI.end(),cmp);SI.resize(4*w);}sort(SI.begin(),SI.end(),cmp);
RB.clear();for(int id:SI){if((int)RB.size()==w)break;const FBQ q=fbQ(props[id]);const int t=q.t,p=q.parent;const uint64_t h=RA[p].h^zh[t];bool dup=false;for(const St&o:RB)if(o.h==h&&o.last==t){dup=true;break;}if(dup)continue;
St b=RA[p];b.pl[t>>6]|=1ULL<<(t&63);b.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);b.h=h;b.cost+=pr[id];if(b.last>=0)b.val+=Wt[(size_t)b.last*n+t];b.last=(short)t;if(rR[t]==n-1)b.U++;int mr=b.minRank;while(mr<n&&((b.pl[mr>>6]>>(mr&63))&1))mr++;b.minRank=(short)mr;
if(kk+1<n){int d=computeD(b,kk+1);if(d<0)continue;b.dcrit=(short)d;}const int j=RB.size();RB.push_back(b);VB[j]=VA[p]+(RA[p].last>=0?(steer?W0:Wt)[(size_t)RA[p].last*n+t]:0.f);RH[(size_t)(kk-k-1)*w+j]=p;RT[(size_t)(kk-k-1)*w+j]=(short)t;
if(inc&&kk+1<n){memcpy(LB.data()+(size_t)j*n+b.minRank,LA.data()+(size_t)p*n+b.minRank,(n-b.minRank)*2);DB[2*j]=DA[2*p];DB[2*j+1]=DA[2*p+1];fbUpd(X,b.pl,t,LB.data()+(size_t)j*n,DB.data()+2*j);}}
if(RB.empty())return -1e300;swap(RA,RB);swap(LA,LB);swap(DA,DB);swap(VA,VB);}
int bj=-1;double bv=-1e300;for(int j=0;j<(int)RA.size();j++)if(RA[j].cost<=I.B&&VA[j]-(double)RA[j].cost/(double)I.B>bv){bv=VA[j]-(double)RA[j].cost/(double)I.B;bj=j;}
if(path&&bj>=0){path->assign(n,0);int j=bj;for(int kk=n-1;kk>k;kk--){(*path)[kk]=RT[(size_t)(kk-k-1)*w+j];j=RH[(size_t)(kk-k-1)*w+j];}int idx=i;for(int kk=k;kk>=0;kk--){(*path)[kk]=ha[(size_t)kk*W+idx];idx=hp[(size_t)kk*W+idx];}}
return bv;};
'''
HOOK=r'''if(W>=gRMINW&&count(gRCK.begin(),gRCK.end(),k+1)&&(int)cur.size()>gRM){auto T0=std::chrono::steady_clock::now();'''+MROLL+r'''
vector<pair<double,int>>ks;for(int i=0;i<(int)cur.size();i++){double D[2]={0,0};if(inc)fbFull(X,cur[i].pl,cur[i].minRank,RL.data(),D);ks.push_back({-(cur[i].val-invB*(double)cur[i].cost+(inc?fbHT*(D[0]+D[1]):0)),i});}
partial_sort(ks.begin(),ks.begin()+gRM,ks.end());vector<pair<double,int>>rv;vector<int>pth;
for(int r=0;r<gRM;r++){const int i=ks[r].second;const double v=mroll(i,gRW,&pth);rv.push_back({-v,i});if(v>gRV){gRV=v;gRP=pth;}}
if(gRDBG){for(int r=0;r<gRM;r++)fprintf(stderr,"RV k %d keyrank %d key %.6f roll %.6f\n",k+1,r,-ks[r].first,-rv[r].first);}
if(gRKEEP>0){sort(rv.begin(),rv.end());vector<St>nc;vector<int>th;vector<short>ta;for(int r=0;r<gRKEEP&&r<(int)rv.size();r++){const int i=rv[r].second;nc.push_back(cur[i]);th.push_back(hp[(size_t)k*W+i]);ta.push_back(ha[(size_t)k*W+i]);}
vector<char>kp(cur.size(),0);for(int r=0;r<gRKEEP&&r<(int)rv.size();r++)kp[rv[r].second]=1;if(inc)for(size_t i=0;i<cur.size();i++)if(!kp[i])fr.push_back(cur[i].hist);
for(size_t j=0;j<nc.size();j++){hp[(size_t)k*W+j]=th[j];ha[(size_t)k*W+j]=ta[j];}cur.swap(nc);}
if(gRDBG)fprintf(stderr,"ROLL k %d W %d M %d w %d best %.6f  %.4f s\n",k+1,W,gRM,gRW,gRV,std::chrono::duration<double>(std::chrono::steady_clock::now()-T0).count());}
'''
pilot=[(G0,G0+GP),
('cur.swap(nxt);}if(steer){','cur.swap(nxt);'+HOOK+'}if(steer){'),
# per-call rollout incumbent
('vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);','vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);double gRV=-1e300;vector<int>gRP;if(gRCK.empty()&&getenv("RCK")){char*s=getenv("RCK");while(*s){gRCK.push_back((int)(atof(s)*n));while(*s&&*s!=44)s++;if(*s)s++;}}'),
('if(bi<0)return{};vector<int>order(n);','if(gRV>bo&&(int)gRP.size()==n){if(gRDBG)fprintf(stderr,"ROLLWIN %.6f > %.6f\\n",gRV,bo);vector<int>order(n);for(int k=0;k<n;k++)order[k]=sm[gRP[k]];return order;}if(bi<0)return{};vector<int>order(n);'),
]

# ---- featdump: at depth RCK (first value) in calls with W>=RMINW: features of every state + width-RW rollout of a random sample
FHOOK=r'''if(W>=gRMINW&&count(gRCK.begin(),gRCK.end(),k+1)&&getenv("DUMP_F")){'''+MROLL+r'''
FILE*df=fopen(getenv("DUMP_F"),"a");const int SAMP=getenv("RSAMP")?atoi(getenv("RSAMP")):300;uint64_t rs=12345;
for(int i=0;i<(int)cur.size();i++){const St&c=cur[i];double D[2]={0,0};if(inc)fbFull(X,c.pl,c.minRank,RL.data(),D);int holes=0,lag=0,mx=0;for(int t=0;t<n;t++)if((c.pl[t>>6]>>(t&63))&1)mx=t;for(int t=0;t<mx;t++)if(!((c.pl[t>>6]>>(t&63))&1)){holes++;lag+=mx-t;}
rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;const bool sm_=(rs%cur.size())<(uint64_t)SAMP;const double r=sm_?mroll(i,gRW,nullptr):-2e300;
fprintf(df,"%d %d %.8f %.8f %.8f %.8f %.8f %d %d %d %d %d %.8f\n",k+1,i,c.val,invB*(double)c.cost,(double)c.cost/(double)I.B,fbHT*D[0],fbHT*D[1],(int)c.minRank,(int)c.last,mx,holes,lag,r);}
fclose(df);}
'''
featdump=[(G0,G0+GP),('cur.swap(nxt);}if(steer){','cur.swap(nxt);'+FHOOK+'}if(steer){'),
('vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);','vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);if(gRCK.empty()&&getenv("RCK")){char*s=getenv("RCK");while(*s){gRCK.push_back((int)(atof(s)*n));while(*s&&*s!=44)s++;if(*s)s++;}}')]

# ---- split lookahead weights: incoming-link lookahead x HA, outgoing x HB (key = val - cost/B + fbHT*(HA*Hin + HB*Hout))
hsplit=[(G0,G0+'static double gHA=getenv("HA")?atof(getenv("HA")):1,gHB=getenv("HB")?atof(getenv("HB")):1;'),
('bool anyPred=false;','if(useH&&(gHA!=1||gHB!=1)){for(auto&x:hV)x*=(float)gHA;for(auto&x:hOV)x*=(float)gHB;for(auto&x:hOF)x*=(float)gHB;}bool anyPred=false;')]

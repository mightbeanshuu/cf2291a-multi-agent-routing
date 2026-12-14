// lsra INSTANCE ORDER D0 [W] : Layer-Shared Residual Assignment tail beam (from why/tailbeam.cpp).
// Keep the first D0 agents of ORDER, re-solve the rest with a prefix beam. State score = exact prefix value - LAMA * AP_est,
// AP_est = DualSum + ALPHA * M (sandwich: DualSum <= AP*(s) <= DualSum + M when M uses listed arcs only), computed from ONE
// shared min-cost assignment per layer (rows = U = union of unplaced sets, cols = U + dummy, sparse top-K arcs), warm-started.
// env: TB_LAM (1.0) TB_COST (0) TB_CW (1.0) TB_WF (1) as tailbeam; LS_K (20) arcs per row; LS_PEN (20) penalty S-units;
//      LS_ALPHA (1) weight of M; LS_UN (3) U from the top LS_UN*W candidates by bound; LS_HK (12) exact Hungarian up to this many broken;
//      LS_CHECK (0) probability to verify a scored state against the exact AP (from scratch), LS_CHKFILE dump file; LS_VERB.
#include <bits/stdc++.h>
#include <random>
#include <map>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <array>
#include <sys/resource.h>
using namespace std;
static double cpu(){struct rusage u;getrusage(RUSAGE_SELF,&u);return u.ru_utime.tv_sec+u.ru_utime.tv_usec*1e-6+u.ru_stime.tv_sec+u.ru_stime.tv_usec*1e-6;}
static const double INFC=1e18;
static int m,MM,WDn;
static vector<double> cs;                       // (MM x MM) sparse min-form cost, INFC when the arc is not listed
static vector<vector<pair<int,double>>> arcs;   // listed arcs per row (rows 0..m-1 tail agents, row m = start); col m = dummy
static inline bool inb(const uint64_t*b,int j){return (b[j>>6]>>(j&63))&1;}
// ---------------- shared assignment ----------------
static vector<double> U_u,U_v;static vector<int> RMx,CMx;static uint64_t UB[8];static double SU;static vector<int> freeCols,unmRows;
static vector<double> dist;static vector<int> way,cseen,cfin,rseen;static int stampv=0;static vector<int> finList;
static long long g_aug=0,g_fail=0,g_dsteps=0;
static inline bool colIn(int j){return j==m||inb(UB,j);}
static bool augmentShared(int r){
 stampv++;g_aug++;finList.clear();
 typedef pair<double,int> PD;priority_queue<PD,vector<PD>,greater<PD>> pq;
 auto relax=[&](int i,double di){const double ui=U_u[i];for(auto&a:arcs[i]){const int j=a.first;if(!colIn(j)||cfin[j]==stampv)continue;const double nd=di+a.second-ui-U_v[j];if(cseen[j]!=stampv||nd<dist[j]){cseen[j]=stampv;dist[j]=nd;way[j]=i;pq.push({nd,j});}}};
 rseen[r]=stampv;relax(r,0);int jt=-1;double dT=0;
 while(!pq.empty()){auto [d,j]=pq.top();pq.pop();if(cfin[j]==stampv||d>dist[j])continue;cfin[j]=stampv;finList.push_back(j);g_dsteps++;
  if(CMx[j]<0){jt=j;dT=d;break;}const int i=CMx[j];if(rseen[i]!=stampv){rseen[i]=stampv;relax(i,d);}}
 if(jt<0){g_fail++;return false;}
 for(int j:finList)if(j!=jt){const double e=dT-dist[j];if(e>0){U_v[j]-=e;U_u[CMx[j]]+=e;}}
 U_u[r]+=dT;
 for(int j0=jt;;){const int i=way[j0];const int nx=RMx[i];RMx[i]=j0;CMx[j0]=i;if(i==r)break;j0=nx;}
 return true;}
static void sharedFinish(){SU=0;freeCols.clear();unmRows.clear();
 for(int w=0;w<WDn;w++){uint64_t bb=UB[w];while(bb){const int x=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;SU+=U_u[x]+U_v[x];if(CMx[x]<0)freeCols.push_back(x);if(RMx[x]<0)unmRows.push_back(x);}}
 if(CMx[m]<0)freeCols.push_back(m);}
static void sharedInit(){U_u.assign(MM,0);U_v.assign(MM,0);RMx.assign(MM,-1);CMx.assign(MM,-1);memset(UB,0,sizeof UB);for(int i=0;i<m;i++)UB[i>>6]|=1ULL<<(i&63);
 for(int i=0;i<m;i++){double mn=INFC;for(auto&a:arcs[i])mn=min(mn,a.second);U_u[i]=mn;}
 for(int i=0;i<m;i++)augmentShared(i);sharedFinish();}
static void sharedUpdate(const uint64_t*Un){
 for(int w=0;w<WDn;w++){uint64_t bb=UB[w]&~Un[w];while(bb){const int x=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;
   const int c=RMx[x];if(c>=0){CMx[c]=-1;RMx[x]=-1;}const int r=CMx[x];if(r>=0){RMx[r]=-1;CMx[x]=-1;}}}
 for(int w=0;w<WDn;w++)UB[w]=Un[w];
 for(int w=0;w<WDn;w++){uint64_t bb=UB[w];while(bb){const int x=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;if(RMx[x]<0)augmentShared(x);}}
 sharedFinish();}
// ---------------- small Hungarian (min, square k) ----------------
static double hung(int k,const vector<double>&a,vector<int>&asg){ // a: k*k row-major; returns min cost, asg[row]=col
 static vector<double> u,v,mv;static vector<int> p,wy;static vector<char> used;u.assign(k+1,0);v.assign(k+1,0);p.assign(k+1,0);wy.assign(k+1,0);
 for(int i=1;i<=k;i++){p[0]=i;int j0=0;mv.assign(k+1,1e300);used.assign(k+1,0);
  do{used[j0]=1;int i0=p[j0],j1=0;double dl=1e300;for(int j=1;j<=k;j++)if(!used[j]){double cur=a[(size_t)(i0-1)*k+j-1]-u[i0]-v[j];if(cur<mv[j]){mv[j]=cur;wy[j]=j0;}if(mv[j]<dl){dl=mv[j];j1=j;}}
   for(int j=0;j<=k;j++)if(used[j]){u[p[j]]+=dl;v[j]-=dl;}else mv[j]-=dl;j0=j1;}while(p[j0]!=0);
  do{int j1=wy[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 asg.assign(k,-1);double s=0;for(int j=1;j<=k;j++){asg[p[j]-1]=j-1;s+=a[(size_t)(p[j]-1)*k+j-1];}return s;}
// ---------------- per-state sandwich estimate ----------------
static double PEN=20,ALPHA=1;static int HK=12,TIGHT=1,MODE=0;
static long long e_cnt=0,e_X=0,e_k=0,e_big=0,e_pen=0,e_dij=0;static double e_tight=0;
static vector<vector<pair<int,double>>> rarcs;  // in-arcs per column
struct Est{double ds,M,uL,dvs;bool pen;int k,X;};
static vector<int> BR,BC;static vector<double> mat,duR,dvC;static vector<char> isPen;static vector<int> asg,tstamp;static int tst=0;
// residual shortest-path distances from a row over the shared AP (lazy, cached per layer)
static vector<vector<float>> dcache;static vector<int> dstamp;static vector<double> dref;static int layerStamp=1;
static const float FINF=1e30f;
static const vector<float>& rowDist(int i){
 if(dstamp[i]==layerStamp)return dcache[i];dstamp[i]=layerStamp;e_dij++;
 vector<float>&D=dcache[i];D.assign(MM,FINF);
 double ur;if(i<m&&inb(UB,i))ur=U_u[i];else{ur=INFC;for(auto&a:arcs[i])if(colIn(a.first))ur=min(ur,a.second-U_v[a.first]);}dref[i]=ur;
 stampv++;typedef pair<double,int> PD;priority_queue<PD,vector<PD>,greater<PD>> pq;
 auto relax=[&](int r,double di,double ui){for(auto&a:arcs[r]){const int j=a.first;if(!colIn(j)||cfin[j]==stampv)continue;const double nd=di+a.second-ui-U_v[j];if(cseen[j]!=stampv||nd<dist[j]){cseen[j]=stampv;dist[j]=nd;pq.push({nd,j});}}};
 relax(i,0,ur);
 while(!pq.empty()){auto [d,j]=pq.top();pq.pop();if(cfin[j]==stampv||d>dist[j])continue;cfin[j]=stampv;D[j]=(float)d;const int r=CMx[j];if(r>=0&&r!=i&&rseen[r]!=stampv){rseen[r]=stampv;relax(r,d,U_u[r]);}}
 return D;}
static Est estimate(const uint64_t*R,int last){
 Est E;E.dvs=0;e_cnt++;
 double uL=INFC;for(auto&a:arcs[last]){const int j=a.first;if(j==m||inb(R,j)){const double t=a.second-U_v[j];if(t<uL)uL=t;}}
 double ds=SU+uL+U_v[m];BR.clear();BC.clear();BR.push_back(last);int X=0;
 for(int w=0;w<WDn;w++){uint64_t bb=UB[w]&~R[w];while(bb){const int x=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;X++;ds-=U_u[x]+U_v[x];
   const int r=CMx[x];if(r>=0&&inb(R,r))BR.push_back(r);const int c=RMx[x];if(c>=0&&(c==m||inb(R,c)))BC.push_back(c);}}
 for(int r:unmRows)if(inb(R,r))BR.push_back(r);
 for(int c:freeCols)if(c==m||inb(R,c))BC.push_back(c);
 const int k=(int)BR.size();if((int)BC.size()!=k){fprintf(stderr,"BROKEN COUNT MISMATCH %d %zu\n",k,BC.size());exit(2);}
 e_X+=X;e_k+=k;
 duR.assign(k,0);dvC.assign(k,0);
 auto uOf=[&](int a){return a==0?uL:U_u[BR[a]]+duR[a];};
 if(TIGHT){double gain=0;tst++;
  for(int a=1;a<k;a++){const int i=BR[a];double mn=INFC;for(auto&q:arcs[i]){const int j=q.first;if(j==m||inb(R,j)){const double t=q.second-U_u[i]-U_v[j];if(t<mn)mn=t;}}
   if(mn<INFC/2&&mn>0){duR[a]=mn;gain+=mn;}tstamp[i]=tst;}
  // column tightening over rows of the state ({last} + R), using tightened row duals
  for(int b=0;b<k;b++){const int j=BC[b];double mn=INFC;
   for(auto&q:rarcs[j]){const int i=q.first;double ui;if(i==last)ui=uL;else if(i<m&&inb(R,i)){ui=U_u[i];if(tstamp[i]==tst){for(int a=1;a<k;a++)if(BR[a]==i){ui+=duR[a];break;}}}else continue;
    const double t=q.second-ui-U_v[j];if(t<mn)mn=t;}
   if(mn<INFC/2&&mn>0){dvC[b]=mn;gain+=mn;E.dvs+=mn;}}
  ds+=gain;e_tight+=gain;}
 mat.assign((size_t)k*k,0);isPen.assign((size_t)k*k,0);bool anyPen=false;
 for(int a=0;a<k;a++){const int i=BR[a];const double ui=uOf(a);double rowmin=-1;const vector<float>*Dp=nullptr;double shift=0;
  if(MODE==1){Dp=&rowDist(i);shift=dref[i]-ui;}
  for(int b=0;b<k;b++){const int j=BC[b];const double vj=U_v[j]+dvC[b];const double c=cs[(size_t)i*MM+j];double val=1e300;bool pn=false;
   if(c<INFC/2)val=c-ui-vj;
   if(MODE==1){const float dd=(*Dp)[j];if(dd<FINF/2){const double pv=max(0.0,(double)dd+shift-dvC[b]);if(pv<val)val=pv;}}
   if(val>=1e299){if(rowmin<0){if(a==0)rowmin=0;else{rowmin=INFC;for(auto&q:arcs[i]){const int jj=q.first;if(jj==m||inb(R,jj))rowmin=min(rowmin,q.second-ui-U_v[jj]);}if(rowmin>=INFC/2)rowmin=0;}}
    val=rowmin+PEN;pn=true;}
   mat[(size_t)a*k+b]=val;isPen[(size_t)a*k+b]=pn;}}
 double M=0;
 if(k==1){M=mat[0];anyPen=isPen[0];}
 else if(k<=HK){M=hung(k,mat,asg);for(int a=0;a<k;a++)if(isPen[(size_t)a*k+asg[a]])anyPen=true;}
 else{e_big++;static vector<char> used;used.assign(k,0);for(int a=0;a<k;a++){int bj=-1;double bv=1e300;for(int b=0;b<k;b++)if(!used[b]&&mat[(size_t)a*k+b]<bv){bv=mat[(size_t)a*k+b];bj=b;}used[bj]=1;M+=bv;if(isPen[(size_t)a*k+bj])anyPen=true;}}
 if(anyPen)e_pen++;
 E.ds=ds;E.M=M;E.uL=uL;E.pen=anyPen||MODE==1;E.k=k;E.X=X;return E;}
// exact AP from scratch on rows {last}+R, cols R+dummy, cost from matrix cm (dense MMxMM)
static double exactAP(const uint64_t*R,int last,const vector<double>&cm,double big){
 vector<int> rows{last},cols;for(int w=0;w<WDn;w++){uint64_t bb=R[w];while(bb){const int x=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;rows.push_back(x);cols.push_back(x);}}cols.push_back(m);
 const int k=(int)rows.size();vector<double> a((size_t)k*k);for(int i=0;i<k;i++)for(int j=0;j<k;j++){double c=cm[(size_t)rows[i]*MM+cols[j]];if(c>=big)c=big;a[(size_t)i*k+j]=c;}
 vector<int> as;return hung(k,a,as);}
struct St{uint64_t un[8];uint64_t hU;double f,C,DS,uL,sc;int last,par;};static int ORD=0;
int main(int argc,char**argv){
 if(argc<4){fprintf(stderr,"usage: lsra INSTANCE ORDER D0 [W]\n");return 1;}
 auto envd=[](const char*k,double d){const char*s=getenv(k);return s?atof(s):d;};
 const double LAMA=envd("TB_LAM",1.0),CW=envd("TB_CW",1.0);const int CMODE=(int)envd("TB_COST",0),VERB=(int)envd("LS_VERB",0);
 const int K=(int)envd("LS_K",20);PEN=envd("LS_PEN",20);ALPHA=envd("LS_ALPHA",1);HK=(int)envd("LS_HK",12);const double UNF=envd("LS_UN",3);TIGHT=(int)envd("LS_TIGHT",1);MODE=(int)envd("LS_MODE",0);ORD=(int)envd("LS_ORD",0);const int EXACT=(int)envd("LS_EXACT",0);const double EMAX=envd("LS_EMAX",0);
 const double CHK=envd("LS_CHECK",0);FILE*chf=nullptr;if(CHK>0){const char*fn=getenv("LS_CHKFILE");chf=fopen(fn?fn:"lsra_check.txt","w");}
 FILE*fi=fopen(argv[1],"r");if(!fi)return 1;int n;long long L0,Bl;if(fscanf(fi,"%d %lld %lld",&n,&L0,&Bl)!=3)return 1;const double B=(double)Bl;
 vector<long long> o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){double q;if(fscanf(fi,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i])!=4)return 1;Q+=q;}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)if(fscanf(fi,"%lf",&x)!=1)return 1;for(auto&x:R)if(fscanf(fi,"%lf",&x)!=1)return 1;
 int me;if(fscanf(fi,"%d",&me)!=1)return 1;vector<pair<int,int>> E(me);for(auto&e:E){if(fscanf(fi,"%d %d",&e.first,&e.second)!=2)return 1;e.first--;e.second--;}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){if(fscanf(fi,"%d %d",&l[i],&r[i])!=2)return 1;l[i]--;r[i]--;}fclose(fi);
 vector<int> p(n);{FILE*f=fopen(argv[2],"r");if(!f)return 1;for(int k=0;k<n;k++){if(fscanf(f,"%d",&p[k])!=1)return 1;p[k]--;}fclose(f);}
 int D0=atoi(argv[3]);if(D0<1)D0=1;if(D0>n-1)D0=n-1;const int W=argc>4?atoi(argv[4]):1000;
 auto objective=[&](const vector<int>&q,double*Gout=nullptr)->double{double G=0,Er=0,C=0,T=(double)L0;for(int k=0;k<n;k++){const int a=q[k];if(k){G+=S[(size_t)q[k-1]*n+a];Er+=R[(size_t)q[k-1]*n+a];}C+=(double)pin[a]*T+(double)pout[a]*(double)o[a];T+=(double)o[a];}if(Gout)*Gout=G;return log(Q+G)-C/B-.002*Er;};
 double G0;const double obj0=objective(p,&G0);const double D=Q+G0,lamR=.002*D,kap=D/B;
 const double t0=cpu();
 m=n-D0;MM=m+1;if(m>512){fprintf(stderr,"tail too long\n");return 1;}WDn=(m+63)/64;
 vector<int> ag(p.begin()+D0,p.end());sort(ag.begin(),ag.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});
 const int start=p[D0-1];vector<int> idx(n,-1);for(int i=0;i<m;i++)idx[ag[i]]=i;
 auto Wl=[&](int a,int b){return S[(size_t)a*n+b]-lamR*R[(size_t)a*n+b];};
 auto regp=[&](int x,int y)->double{return max(0.0,(double)pin[ag[x]]*(double)o[ag[y]]-(double)o[ag[x]]*(double)pin[ag[y]]);};
 vector<double> wl((size_t)MM*MM,0.0),cfull((size_t)MM*MM,0.0);
 const int WF=(int)envd("TB_WF",1);vector<vector<char>> before(n);if(WF&&me>0){vector<vector<int>> out(n);for(auto&e:E)out[e.first].push_back(e.second);for(int a=0;a<n;a++){before[a].assign(n,0);vector<int> st{a};while(!st.empty()){int x=st.back();st.pop_back();for(int y:out[x])if(!before[a][y]){before[a][y]=1;st.push_back(y);}}}}
 auto feas=[&](int a,int b)->bool{if(!WF)return true;const int la=max(l[a],D0),lb=max(l[b],D0);if(lb-1>r[a]||la+1>r[b])return false;if(me>0&&before[b][a])return false;return true;};
 // precedence among tail agents
 vector<array<uint64_t,8>> pred(m);for(auto&x:pred)x.fill(0);for(auto&e:E)if(idx[e.first]>=0&&idx[e.second]>=0)pred[idx[e.second]][idx[e.first]>>6]|=1ULL<<(idx[e.first]&63);
 vector<char> hasPred(m,0);for(int i=0;i<m;i++)for(int w=0;w<8;w++)if(pred[i][w])hasPred[i]=1;
 for(int i=0;i<MM;i++)for(int c=0;c<MM;c++){double w;if(c==m)w=0;else if(i==m)w=(l[ag[c]]<=D0&&!hasPred[c]?Wl(start,ag[c]):-1e7);else if(i==c)w=-1e7;else w=Wl(ag[i],ag[c]);wl[(size_t)i*MM+c]=w;if(i<m&&c<m&&i!=c&&!feas(ag[i],ag[c]))w=-1e7;
  double pen=0;if(CMODE&&i<m&&c<m&&i!=c){if(i>c)pen=regp(c,i);if(CMODE==2){const int a=min(i,c),b=max(i,c);for(int k=a+1;k<b;k++)pen+=min(regp(a,k),regp(k,b));}}
  cfull[(size_t)i*MM+c]=(w<=-1e6)?1e7:-(w-CW*kap*pen);}
 // sparse lists: top-K feasible successors by cost + dummy
 cs.assign((size_t)MM*MM,INFC);arcs.assign(MM,{});
 {vector<pair<double,int>> tmp;for(int i=0;i<MM;i++){tmp.clear();for(int c=0;c<m;c++){const double v=cfull[(size_t)i*MM+c];if(v<1e6)tmp.push_back({v,c});}
   const int kk=min((int)tmp.size(),K);partial_sort(tmp.begin(),tmp.begin()+kk,tmp.end());for(int a=0;a<kk;a++){arcs[i].push_back({tmp[a].second,tmp[a].first});cs[(size_t)i*MM+tmp[a].second]=tmp[a].first;}
   arcs[i].push_back({m,0.0});cs[(size_t)i*MM+m]=0.0;}}
 vector<int> lt(m),rt(m),byR(m);for(int i=0;i<m;i++){lt[i]=l[ag[i]];rt[i]=r[ag[i]];byR[i]=i;}sort(byR.begin(),byR.end(),[&](int a,int b){return rt[a]<rt[b];});
 vector<uint64_t> zh(MM),zl(MM+1);{uint64_t z=0x243F6A8885A308D3ULL;auto zr=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return z;};for(auto&x:zh)x=zr();for(auto&x:zl)x=zr();}
 dist.assign(MM,0);way.assign(MM,0);tstamp.assign(MM,0);dstamp.assign(MM,0);dcache.assign(MM,{});dref.assign(MM,0);rarcs.assign(MM,{});for(int i=0;i<MM;i++)for(auto&a:arcs[i])rarcs[a.first].push_back({i,a.second});cseen.assign(MM,0);cfin.assign(MM,0);rseen.assign(MM,0);
 // root
 sharedInit();
 vector<St> cur,nxt;
 {St s;memset(&s,0,sizeof s);for(int i=0;i<m;i++){s.un[i>>6]|=1ULL<<(i&63);s.hU^=zh[i];}s.f=0;s.last=m;s.par=-1;
  Est e=estimate(s.un,m);s.DS=e.ds-e.dvs;s.uL=e.uL;s.C=e.ds+ALPHA*e.M;s.sc=-LAMA*s.C;cur.push_back(s);
  if(VERB)fprintf(stderr,"n %d D0 %d m %d W %d K %d | root DS %.1f M %.2f (k %d) shared fails %lld | per link %.2f\n",n,D0,m,W,K,e.ds,e.M,e.k,g_fail,-s.C/m);}
 vector<vector<pair<int,short>>> hist(m);
 struct Cd{double bound,fch;int s;short t;};vector<Cd> cd;
 long long totCand=0,totEst=0,totSkipU=0,sumU=0;bool dead=false;mt19937_64 rng(12345);
 long long chkN=0,vioLo=0,vioHi=0,chkPen=0,chkInf=0;
 for(int d=0;d<m&&!dead;d++){const int pos=D0+d;cd.clear();
  for(int si=0;si<(int)cur.size();si++){const St&s=cur[si];const double base=(ORD?s.C:s.DS)-s.uL;double aO=0,aP=0;const double*wr=wl.data()+(size_t)s.last*MM;
   for(int w=0;w<WDn;w++){uint64_t bb=s.un[w];while(bb){const int t=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;const int a=ag[t];
    const double reg=(double)o[a]*aP-(double)pin[a]*aO;aO+=(double)o[a];aP+=(double)pin[a];
    if(lt[t]>pos||rt[t]<pos)continue;bool bl=false;for(int q=0;q<WDn;q++)if(pred[t][q]&s.un[q]){bl=true;break;}if(bl)continue;
    const double fch=s.f+wr[t]-kap*reg;cd.push_back(Cd{fch-LAMA*(base-U_v[t]),fch,si,(short)t});}}}
  totCand+=cd.size();if(cd.empty()){dead=true;break;}
  auto byB=[](const Cd&a,const Cd&b){return a.bound>b.bound;};
  // next-layer U from the top NU candidates by bound
  const size_t NU=min(cd.size(),(size_t)max(1.0,UNF*W));
  if(NU<cd.size())nth_element(cd.begin(),cd.begin()+NU,cd.end(),byB);
  {uint64_t Ux[8]={0};for(size_t ci=0;ci<NU;ci++){const St&s=cur[cd[ci].s];uint64_t un[8];for(int w=0;w<WDn;w++)un[w]=s.un[w];un[cd[ci].t>>6]&=~(1ULL<<(cd[ci].t&63));for(int w=0;w<WDn;w++)Ux[w]|=un[w];}
   sharedUpdate(Ux);layerStamp++;}
  {int cU=0;for(int w=0;w<WDn;w++)cU+=__builtin_popcountll(UB[w]);sumU+=cU;}
  size_t sorted=min(cd.size(),(size_t)3*W+64);
  if(sorted<cd.size())nth_element(cd.begin(),cd.begin()+sorted,cd.end(),byB);
  sort(cd.begin(),cd.begin()+sorted,byB);
  long long estL=0;nxt.clear();priority_queue<double,vector<double>,greater<double>> heap;unordered_map<uint64_t,int> seen;seen.reserve(4*W);
  for(size_t ci=0;ci<cd.size();ci++){
   if(ci==sorted){sort(cd.begin()+sorted,cd.end(),byB);sorted=cd.size();}
   const Cd&c=cd[ci];const bool full=(int)heap.size()>=W;if(full&&c.bound<=heap.top())break;if(EMAX>0&&full&&estL>=EMAX*W)break;
   const St&s=cur[c.s];const int t=c.t;uint64_t un[8];for(int w=0;w<8;w++)un[w]=s.un[w];un[t>>6]&=~(1ULL<<(t&63));
   {bool out=false;for(int w=0;w<WDn;w++)if(un[w]&~UB[w]){out=true;break;}if(out){totSkipU++;continue;}}
   const uint64_t hU=s.hU^zh[t];const uint64_t key=hU^zl[t];
   auto it=seen.find(key);
   if(it!=seen.end()){if(it->second>=0){St&a=nxt[it->second];const double sc=c.fch-LAMA*a.C;if(sc>a.sc){a.sc=sc;a.f=c.fch;a.par=c.s;}}continue;}
   Est e=estimate(un,t);totEst++;estL++;double C=e.ds+ALPHA*e.M;if(EXACT){const double ap=exactAP(un,t,EXACT==2?cfull:cs,EXACT==2?1e7:1e9);if(ap<1e6)C=ap;}const double sc=c.fch-LAMA*C;
   if(chf&&uniform_real_distribution<double>(0,1)(rng)<CHK){chkN++;const double aps=exactAP(un,t,cs,1e9),apd=exactAP(un,t,cfull,1e7);
    if(aps>=1e8)chkInf++;else{if(e.ds>aps+1e-6)vioLo++;if(!e.pen&&aps>e.ds+e.M+1e-6)vioHi++;}if(e.pen)chkPen++;
    fprintf(chf,"%d %.6f %.6f %.6f %.6f %.6f %d %d %d\n",d,e.ds,e.M,C,aps,apd,(int)e.pen,e.k,e.X);}
   if(full&&sc<=heap.top()){seen[key]=-1;continue;}
   {bool ok=true;int j=0;for(int q=0;q<m&&ok;q++){const int x=byR[q];if((un[x>>6]>>(x&63))&1){if(rt[x]<pos+1+j)ok=false;j++;}}if(!ok){seen[key]=-1;continue;}}
   St a;memcpy(a.un,un,sizeof un);a.hU=hU;a.f=c.fch;a.C=C;a.DS=e.ds-e.dvs;a.uL=e.uL;a.sc=sc;a.last=t;a.par=c.s;
   seen[key]=(int)nxt.size();nxt.push_back(a);heap.push(sc);if((int)heap.size()>W)heap.pop();}
  if(nxt.empty()){dead=true;break;}
  if((int)nxt.size()>W){nth_element(nxt.begin(),nxt.begin()+W,nxt.end(),[](const St&a,const St&b){return a.sc>b.sc;});nxt.resize(W);}
  hist[d].resize(nxt.size());for(size_t i=0;i<nxt.size();i++)hist[d][i]={nxt[i].par,(short)nxt[i].last};
  if(VERB&&(d%20==0||d==m-1)){double bs=-1e300,ws=1e300;for(auto&a:nxt){bs=max(bs,a.sc);ws=min(ws,a.sc);}int cU=0;for(int w=0;w<WDn;w++)cU+=__builtin_popcountll(UB[w]);
   fprintf(stderr,"depth %d states %zu cands %zu |U| %d est %lld avgX %.1f avgk %.2f big %lld pen %lld skipU %lld aug %lld fail %lld dsteps %lld | best %.1f worst %.1f\n",d,nxt.size(),cd.size(),cU,e_cnt,(double)e_X/max(1LL,e_cnt),(double)e_k/max(1LL,e_cnt),e_big,e_pen,totSkipU,g_aug,g_fail,g_dsteps,bs,ws);}
  cur.swap(nxt);}
 vector<int> best=p;double bobj=obj0,tobj=-1e300;
 if(!dead){for(int i=0;i<(int)cur.size();i++){vector<int> q(p.begin(),p.begin()+D0);q.resize(n);int id=i;for(int d=m-1;d>=0;d--){q[D0+d]=ag[hist[d][id].second];id=hist[d][id].first;}
   const double ob=objective(q);tobj=max(tobj,ob);if(ob>bobj){bobj=ob;best=q;}}}
 const double Uq=Q+100.0*(n-1);
 if(chf){fclose(chf);fprintf(stderr,"CHECK n %lld lower-violations %lld upper-violations %lld (non-pen) pen %lld infeasible-sparse %lld\n",chkN,vioLo,vioHi,chkPen,chkInf);}
 fprintf(stderr,"lsra n %d D0 %d m %d W %d K %d lam %.2f cost %d cw %.2f alpha %.2f | input %.4f beam-best %.4f output %.4f pts | gain %+.3f %% | cpu %.3f s | cands %lld est %lld (%.2f/state) avgX %.1f avgk %.2f big %.3f pen %.3f skipU %lld avgU %.1f aug %lld fail %lld tight/est %.2f dij %lld mode %d%s\n",
  n,D0,m,W,K,LAMA,CMODE,CW,ALPHA,100*exp(obj0)/Uq,dead?0.0:100*exp(tobj)/Uq,100*exp(bobj)/Uq,100*(exp(bobj-obj0)-1),cpu()-t0,totCand,totEst,(double)totEst/max(1,m*W),(double)e_X/max(1LL,e_cnt),(double)e_k/max(1LL,e_cnt),(double)e_big/max(1LL,e_cnt),(double)e_pen/max(1LL,e_cnt),totSkipU,(double)sumU/max(1,m),g_aug,g_fail,e_tight/max(1LL,e_cnt),e_dij,MODE,dead?" DEAD":"");
 for(int k=0;k<n;k++)printf("%d%c",best[k]+1,k+1==n?'\n':' ');
 return 0;}

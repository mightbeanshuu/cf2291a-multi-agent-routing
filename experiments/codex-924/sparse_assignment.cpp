// tailbeam INSTANCE ORDER D0 [W] : keep the first D0 agents of ORDER, re-solve the rest with a prefix beam whose state score is
//   exact value so far (links - kappa*regret, linearised at the input order's G) + TB_LAM * exact max-weight assignment over what is left
//   (rows = current last agent + unplaced, cols = unplaced + one dummy "path ends here" column).
// Children inherit the parent's matching and duals; bound = parent value - u[last] - v[t]; one augmenting path repairs it.
// env: TB_LAM (1.0) weight of the assignment term; TB_COST 0 none | 1 backward-pair regret | 2 between-rank surrogate (static over the tail);
//      TB_CW (1.0) weight of that cost term; TB_VERB 1 per-layer stats. Output: the better of (input order, best beam order) by true objective.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <numeric>
#include <vector>
#include <functional>
#include <queue>
#include <unordered_map>
#include <array>
#include <sys/resource.h>
using namespace std;
static double cpu(){struct rusage u;getrusage(RUSAGE_SELF,&u);return u.ru_utime.tv_sec+u.ru_utime.tv_usec*1e-6+u.ru_stime.tv_sec+u.ru_stime.tv_usec*1e-6;}
static int m,MM;                 // tail size, MM=m+1 (row m = start row, col m = dummy)
static vector<double> cost;      // (m+1)x(m+1), min form
static vector<double> minv;static vector<int> way,cols,ucols;static vector<char> usedc;
static long long g_aug=0,g_steps=0;
// one shortest augmenting path from free row r1 over column list cols (present columns). returns sum of deltas (increase of min cost).
static vector<double> dcol,vloc;static vector<int> scn,act;
static double augment(double*u,double*v,short*RM,short*CM,int r1){
 const int nc=(int)cols.size();g_aug++;scn.clear();int na=nc,bi=-1;double best=1e300;const int*cl=cols.data();
 {const double ui=u[r1];const double*cr=cost.data()+(size_t)r1*MM;for(int a=0;a<nc;a++){const int c=cl[a];const double vv=v[c];vloc[a]=vv;const double dv=cr[c]-ui-vv;dcol[a]=dv;way[a]=-1;act[a]=a;if(dv<best){best=dv;bi=a;}}}
 int jt=-1;double dT=0;
 for(;;){if(bi<0)return 1e300;const int j1=act[bi];const double dj=best;act[bi]=act[--na];g_steps++;const int cj=cl[j1];if(CM[cj]<0){jt=j1;dT=dj;break;}
  scn.push_back(j1);const int i=CM[cj];const double base=dj-u[i];const double*cr=cost.data()+(size_t)i*MM;best=1e300;bi=-1;
  for(int q=0;q<na;q++){const int a=act[q];const double nd=base+cr[cl[a]]-vloc[a];double dv=dcol[a];if(nd<dv){dv=nd;dcol[a]=nd;way[a]=j1;}if(dv<best){best=dv;bi=q;}}}
 for(int a:scn){const int c=cl[a];const double e=dT-dcol[a];u[CM[c]]+=e;v[c]-=e;}u[r1]+=dT;
 for(int j0=jt;;){const int jp=way[j0];const int c=cl[j0];if(jp<0){CM[c]=(short)r1;RM[r1]=(short)c;break;}const int cp=cl[jp];CM[c]=CM[cp];RM[CM[c]]=(short)c;j0=jp;}
 return dT;}
static vector<vector<pair<short,double>>> apEdges;
static vector<double> apFallback;
static double sparseAugment(double*u,double*v,short*RM,short*CM,int r1){
 g_aug++;scn.clear();double vmax=-1e300;for(int c:cols)vmax=max(vmax,v[c]);
 fill(dcol.begin(),dcol.end(),1e300);fill(usedc.begin(),usedc.end(),0);
 priority_queue<pair<double,int>,vector<pair<double,int>>,greater<pair<double,int>>>heap;
 double hd=1e300;int hp=-1;bool hubUsed=false;
 auto row=[&](int i,double base,int from){
   for(auto [c,co]:apEdges[i])if(CM[c]!=-2&&!usedc[c]){
      double nd=base+max(0.,co-u[i]-v[c]);if(nd<dcol[c]){dcol[c]=nd;way[c]=from;heap.emplace(nd,c);}
   }
   double nd=base+max(0.,apFallback[i]-u[i]-vmax);if(!hubUsed&&nd<hd){hd=nd;hp=from;heap.emplace(nd,MM);}
 };
 row(r1,0,-1);int target=-1;double D=0;
 while(!heap.empty()){
   auto [d,c]=heap.top();heap.pop();
   if(c==MM){if(hubUsed||d!=hd)continue;hubUsed=true;
      for(int j:cols)if(!usedc[j]){double nd=d+vmax-v[j];if(nd<dcol[j]){dcol[j]=nd;way[j]=hp;heap.emplace(nd,j);}}
      continue;
   }
   if(usedc[c]||d!=dcol[c])continue;g_steps++;
   if(CM[c]<0){target=c;D=d;break;}
   usedc[c]=1;scn.push_back(c);row(CM[c],d,c);
 }
 if(target<0)return 1e300;
 for(int c:scn){double d=D-dcol[c];u[CM[c]]+=d;v[c]-=d;}u[r1]+=D;
 for(int j=target;;){int p=way[j];if(p<0){CM[j]=r1;RM[r1]=j;break;}CM[j]=CM[p];RM[CM[j]]=j;j=p;}
#ifdef SPARSE_AUDIT
 static int calls=0;if((++calls%127)==0){
   for(int c:cols)if(CM[c]>=0){int i=CM[c];if(abs(cost[(size_t)i*MM+c]-u[i]-v[c])>1e-6)abort();
      for(int j:cols)if(cost[(size_t)i*MM+j]-u[i]-v[j]<-1e-6)abort();}
 }
#endif
 return D;
}

struct St{uint64_t un[4];double f,C,sc;int last,par,slot;};
int main(int argc,char**argv){
 if(argc<4){fprintf(stderr,"usage: tailbeam INSTANCE ORDER D0 [W]\n");return 1;}
 const double LAMA=getenv("TB_LAM")?atof(getenv("TB_LAM")):1.0,CW=getenv("TB_CW")?atof(getenv("TB_CW")):1.0;const int CMODE=getenv("TB_COST")?atoi(getenv("TB_COST")):0,VERB=getenv("TB_VERB")?atoi(getenv("TB_VERB")):0;
 FILE*fi=fopen(argv[1],"r");if(!fi)return 1;int n;long long L0,Bl;if(fscanf(fi,"%d %lld %lld",&n,&L0,&Bl)!=3)return 1;const double B=(double)Bl;
 vector<long long> o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){double q;if(fscanf(fi,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i])!=4)return 1;Q+=q;}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)if(fscanf(fi,"%lf",&x)!=1)return 1;for(auto&x:R)if(fscanf(fi,"%lf",&x)!=1)return 1;
 int me;if(fscanf(fi,"%d",&me)!=1)return 1;vector<pair<int,int>> E(me);for(auto&e:E){if(fscanf(fi,"%d %d",&e.first,&e.second)!=2)return 1;e.first--;e.second--;}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){if(fscanf(fi,"%d %d",&l[i],&r[i])!=2)return 1;l[i]--;r[i]--;}fclose(fi);
 vector<int> p(n);{FILE*f=fopen(argv[2],"r");if(!f)return 1;for(int k=0;k<n;k++){if(fscanf(f,"%d",&p[k])!=1)return 1;p[k]--;}fclose(f);}
 int D0=atoi(argv[3]);if(D0<1)D0=1;if(D0>n-1)D0=n-1;const int W=argc>4?atoi(argv[4]):1000;
 auto objective=[&](const vector<int>&q,double*Gout=nullptr)->double{double G=0,Er=0,C=0,T=(double)L0;for(int k=0;k<n;k++){const int a=q[k];if(k){G+=S[(size_t)q[k-1]*n+a];Er+=R[(size_t)q[k-1]*n+a];}C+=(double)pin[a]*T+(double)pout[a]*(double)o[a];T+=(double)o[a];}if(Gout)*Gout=G;return log(Q+G)-C/B-.002*Er;};
 double G0;const double obj0=objective(p,&G0);const double D=Q+G0,lamR=.002*D,kap=D/B;   // S-units
 const double t0=cpu();
 // tail agents sorted by Smith rank
 m=n-D0;MM=m+1;vector<int> ag(p.begin()+D0,p.end());sort(ag.begin(),ag.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});
 const int start=p[D0-1];vector<int> idx(n,-1);for(int i=0;i<m;i++)idx[ag[i]]=i;
 auto Wl=[&](int a,int b){return S[(size_t)a*n+b]-lamR*R[(size_t)a*n+b];};
 auto regp=[&](int x,int y)->double{return max(0.0,(double)pin[ag[x]]*(double)o[ag[y]]-(double)o[ag[x]]*(double)pin[ag[y]]);}; // x<y in rank: regret if y is placed before x
 vector<double> wl((size_t)MM*MM,0.0);   // link values among tail agents (row m = start)
 cost.assign((size_t)MM*MM,0.0);
 const int WF=getenv("TB_WF")?atoi(getenv("TB_WF")):1;vector<vector<char>> before(n);if(WF&&me>0){/* reach: u must precede v (transitive) among all agents */vector<vector<int>> out(n);for(auto&e:E)out[e.first].push_back(e.second);for(int a=0;a<n;a++){before[a].assign(n,0);vector<int> st{a};while(!st.empty()){int x=st.back();st.pop_back();for(int y:out[x])if(!before[a][y]){before[a][y]=1;st.push_back(y);}}}}
 auto feas=[&](int a,int b)->bool{if(!WF)return true;const int la=max(l[a],D0),lb=max(l[b],D0);if(lb-1>r[a]||la+1>r[b])return false;if(me>0&&before[b][a])return false;return true;};
 for(int i=0;i<MM;i++)for(int c=0;c<MM;c++){double w;if(c==m)w=0;else if(i==m)w=(l[ag[c]]<=D0?Wl(start,ag[c]):-1e7);else if(i==c)w=-1e7;else w=Wl(ag[i],ag[c]);wl[(size_t)i*MM+c]=w;if(i<m&&c<m&&i!=c&&!feas(ag[i],ag[c]))w=-1e7;
  double pen=0;if(CMODE&&i<m&&c<m&&i!=c){if(i>c)pen=regp(c,i);if(CMODE==2){const int a=min(i,c),b=max(i,c);for(int k=a+1;k<b;k++)pen+=min(regp(a,k),regp(k,b));}}
  cost[(size_t)i*MM+c]=-(w-CW*kap*pen);}
const int sparseK=getenv("TB_K")?atoi(getenv("TB_K")):24;
apEdges.resize(MM);apFallback.assign(MM,0.);
for(int i=0;i<MM;i++){
 vector<pair<double,int>> choices;for(int j=0;j<MM;j++)if(cost[(size_t)i*MM+j]<0)choices.emplace_back(cost[(size_t)i*MM+j],j);
 sort(choices.begin(),choices.end());if((int)choices.size()>sparseK)choices.resize(sparseK);
 for(int j=0;j<MM;j++)cost[(size_t)i*MM+j]=apFallback[i];
 for(auto [co,j]:choices){cost[(size_t)i*MM+j]=co;apEdges[i].emplace_back(j,co);}
}
 // precedence among tail agents, windows
 const int WD=4;if(m>250){fprintf(stderr,"tail too long\n");return 1;}
 vector<array<uint64_t,4>> pred(m);for(auto&x:pred)x={0,0,0,0};for(auto&e:E)if(idx[e.first]>=0&&idx[e.second]>=0)pred[idx[e.second]][idx[e.first]>>6]|=1ULL<<(idx[e.first]&63);
 vector<int> lt(m),rt(m),byR(m);for(int i=0;i<m;i++){lt[i]=l[ag[i]];rt[i]=r[ag[i]];byR[i]=i;}sort(byR.begin(),byR.end(),[&](int a,int b){return rt[a]<rt[b];});
 vector<uint64_t> zh(MM),zl(MM);{uint64_t z=0x243F6A8885A308D3ULL;auto zr=[&](){z^=z<<13;z^=z>>7;z^=z<<17;return z;};for(auto&x:zh)x=zr();for(auto&x:zl)x=zr();}
 minv.assign(MM,0);way.assign(MM,0);usedc.assign(MM,0);dcol.assign(MM,0);vloc.assign(MM,0);act.assign(MM,0);
 // pools
 vector<short> RMp[2],CMp[2];vector<double> up[2],vp[2];
 auto ensure=[&](int z,size_t cnt){if(RMp[z].size()<cnt*MM){size_t ns=max(cnt*MM,RMp[z].size()*2);RMp[z].resize(ns);CMp[z].resize(ns);up[z].resize(ns);vp[z].resize(ns);}};
 // root
 vector<St> cur,nxt;int pz=0;ensure(0,1);
 {St s;memset(&s,0,sizeof s);for(int i=0;i<m;i++)s.un[i>>6]|=1ULL<<(i&63);s.f=0;s.last=m;s.par=-1;s.slot=0;
  short*RM=RMp[0].data(),*CM=CMp[0].data();double*u=up[0].data(),*v=vp[0].data();
  for(int i=0;i<MM;i++){RM[i]=-1;CM[i]=-1;u[i]=0;}for(int c=0;c<MM;c++){double mn=1e300;for(int i=0;i<MM;i++)mn=min(mn,cost[(size_t)i*MM+c]);v[c]=mn;}
  cols.clear();for(int c=0;c<MM;c++)cols.push_back(c);for(int i=0;i<MM;i++)sparseAugment(u,v,RM,CM,i);
  double C=0;for(int i=0;i<MM;i++)C+=u[i]+v[i];s.C=C;s.sc=-LAMA*C;cur.push_back(s);
  if(VERB)fprintf(stderr,"n %d D0 %d m %d W %d | root assignment %.1f S-units = %.2f per link | input order tail links %.2f per link\n",n,D0,m,W,-C,-C/m,[&](){double g=0;for(int k=D0;k<n;k++)g+=Wl(p[k-1],p[k]);return g/m;}());}
 vector<vector<pair<int,short>>> hist(m);   // per depth: (parent index, agent idx)
 struct Cd{double bound,fch;int s;short t;};vector<Cd> cd;vector<short> sRM(MM),sCM(MM);vector<double> su(MM),sv(MM);
 long long totCand=0,totExact=0;bool dead=false;
 for(int d=0;d<m&&!dead;d++){const int pos=D0+d;cd.clear();
  for(int si=0;si<(int)cur.size();si++){const St&s=cur[si];const double*u=up[pz].data()+(size_t)s.slot*MM,*v=vp[pz].data()+(size_t)s.slot*MM;const double ul=u[s.last];
   double aO=0,aP=0;const double*wr=wl.data()+(size_t)s.last*MM;
   for(int w=0;w<WD;w++){uint64_t bb=s.un[w];while(bb){const int t=(w<<6)+__builtin_ctzll(bb);bb&=bb-1;const int a=ag[t];
    const double reg=(double)o[a]*aP-(double)pin[a]*aO;aO+=(double)o[a];aP+=(double)pin[a];
    if(lt[t]>pos||rt[t]<pos)continue;if((pred[t][0]&s.un[0])|(pred[t][1]&s.un[1])|(pred[t][2]&s.un[2])|(pred[t][3]&s.un[3]))continue;
    const double fch=s.f+wr[t]-kap*reg;cd.push_back(Cd{fch-LAMA*(s.C-ul-v[t]),fch,si,(short)t});}}}
  totCand+=cd.size();if(cd.empty()){dead=true;break;}
  size_t sorted=min(cd.size(),(size_t)3*W+64);
  if(sorted<cd.size())nth_element(cd.begin(),cd.begin()+sorted,cd.end(),[](const Cd&a,const Cd&b){return a.bound>b.bound;});
  sort(cd.begin(),cd.begin()+sorted,[](const Cd&a,const Cd&b){return a.bound>b.bound;});
  nxt.clear();const int nz=pz^1;priority_queue<double,vector<double>,greater<double>> heap;unordered_map<uint64_t,int> seen;seen.reserve(4*W);
  for(size_t ci=0;ci<cd.size();ci++){
   if(ci==sorted){sort(cd.begin()+sorted,cd.end(),[](const Cd&a,const Cd&b){return a.bound>b.bound;});sorted=cd.size();}
   const Cd&c=cd[ci];const bool full=(int)heap.size()>=W;if(full&&c.bound<=heap.top())break;
   const St&s=cur[c.s];const int t=c.t;uint64_t un[4]={s.un[0],s.un[1],s.un[2],s.un[3]};un[t>>6]&=~(1ULL<<(t&63));
   uint64_t key=zl[t];for(int w=0;w<WD;w++){uint64_t bb=un[w];while(bb){key^=zh[(w<<6)+__builtin_ctzll(bb)];bb&=bb-1;}}
   auto it=seen.find(key);
   if(it!=seen.end()){if(it->second>=0){St&a=nxt[it->second];const double sc=c.fch-LAMA*a.C;if(sc>a.sc){a.sc=sc;a.f=c.fch;a.par=c.s;}}continue;}
   // exact: repair the parent's assignment
   const size_t off=(size_t)s.slot*MM;memcpy(sRM.data(),RMp[pz].data()+off,MM*sizeof(short));memcpy(sCM.data(),CMp[pz].data()+off,MM*sizeof(short));memcpy(su.data(),up[pz].data()+off,MM*sizeof(double));memcpy(sv.data(),vp[pz].data()+off,MM*sizeof(double));
   const int c1=sRM[s.last],r1=sCM[t];double C=s.C-su[s.last]-sv[t];sRM[s.last]=-2;sCM[t]=-2;totExact++;
   if(c1!=t){sCM[c1]=-1;sRM[r1]=-1;cols.clear();for(int w=0;w<WD;w++){uint64_t bb=un[w];while(bb){cols.push_back((w<<6)+__builtin_ctzll(bb));bb&=bb-1;}}cols.push_back(m);C+=sparseAugment(su.data(),sv.data(),sRM.data(),sCM.data(),r1);}
   const double sc=c.fch-LAMA*C;
   if(full&&sc<=heap.top()){seen[key]=-1;continue;}
   // window feasibility (earliest-deadline check)
   {bool ok=true;int j=0;for(int q=0;q<m&&ok;q++){const int x=byR[q];if((un[x>>6]>>(x&63))&1){if(rt[x]<pos+1+j)ok=false;j++;}}if(!ok){seen[key]=-1;continue;}}
   St a;a.un[0]=un[0];a.un[1]=un[1];a.un[2]=un[2];a.un[3]=un[3];a.f=c.fch;a.C=C;a.sc=sc;a.last=t;a.par=c.s;a.slot=(int)nxt.size();
   ensure(nz,nxt.size()+1);const size_t no=(size_t)a.slot*MM;memcpy(RMp[nz].data()+no,sRM.data(),MM*sizeof(short));memcpy(CMp[nz].data()+no,sCM.data(),MM*sizeof(short));memcpy(up[nz].data()+no,su.data(),MM*sizeof(double));memcpy(vp[nz].data()+no,sv.data(),MM*sizeof(double));
   seen[key]=(int)nxt.size();nxt.push_back(a);heap.push(sc);if((int)heap.size()>W)heap.pop();}
  if(nxt.empty()){dead=true;break;}
  if((int)nxt.size()>W){nth_element(nxt.begin(),nxt.begin()+W,nxt.end(),[](const St&a,const St&b){return a.sc>b.sc;});nxt.resize(W);}
  hist[d].resize(nxt.size());for(size_t i=0;i<nxt.size();i++)hist[d][i]={nxt[i].par,(short)nxt[i].last};
  if(VERB&&(d%20==0||d==m-1)){double bs=-1e300,ws=1e300;for(auto&a:nxt){bs=max(bs,a.sc);ws=min(ws,a.sc);}fprintf(stderr,"depth %d states %zu cands %zu exact so far %lld augments %lld steps %lld | score best %.1f worst %.1f\n",d,nxt.size(),cd.size(),totExact,g_aug,g_steps,bs,ws);}
  cur.swap(nxt);pz=nz;}
 vector<int> best=p;double bobj=obj0,tobj=-1e300;
 if(!dead){for(int i=0;i<(int)cur.size();i++){vector<int> q(p.begin(),p.begin()+D0);q.resize(n);int id=i;for(int d=m-1;d>=0;d--){q[D0+d]=ag[hist[d][id].second];id=hist[d][id].first;}
   const double ob=objective(q);tobj=max(tobj,ob);if(ob>bobj){bobj=ob;best=q;}}}
 const double U=Q+100.0*(n-1);
 fprintf(stderr,"tailbeam n %d D0 %d m %d W %d lam %.2f cost %d cw %.2f | input %.4f beam-best %.4f output %.4f pts | gain %+.3f %% | cpu %.3f s | cands %lld exact %lld augments %lld%s\n",n,D0,m,W,LAMA,CMODE,CW,100*exp(obj0)/U,dead?0.0:100*exp(tobj)/U,100*exp(bobj)/U,100*(exp(bobj-obj0)-1),cpu()-t0,totCand,totExact,g_aug,dead?" DEAD":"");
 for(int k=0;k<n;k++)printf("%d%c",best[k]+1,k+1==n?'\n':' ');
 return 0;}

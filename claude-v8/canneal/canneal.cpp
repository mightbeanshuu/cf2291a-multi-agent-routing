// canneal.cpp -- compressed-annealing polisher (Ohlmann & Thomas 2007 style) for CF 2291A.
// usage: canneal INSTANCE INIT_ORDER OUT_ORDER [key=value ...]
//  mode=hard|ca   time=CPU seconds   seed   T0 T1 (S units)  lam0 lam1 (S units per violation unit)
//  kp (prec edge weight relative to 1 position of window violation)  cycles  pg (prob guided move)
//  D (max offset of local moves)  desc (fraction of time for final feasible descent)  cw0 (initial cost weight, variant 3)
//  adapt=1 -> lambda adapted to keep infeasible share near target (tgt0 -> 0)
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <vector>
#include <map>
#include <string>
#include <random>
#include <algorithm>
using namespace std;
typedef long long ll;

int n; ll L0, B; double Qs;
vector<double> Qv; vector<ll> Ov, Pin, Pout;
vector<float> S, R; // n*n
vector<vector<int>> outE, inE;
vector<int> lo, hi; // 0-based allowed position range
map<string,string> P;
double par(const char* k, double d){ auto it=P.find(k); return it==P.end()?d:atof(it->second.c_str()); }

struct St {
  vector<int> ord, pos;
  vector<ll> PO, PP; // prefix sums over positions: PO[k] = sum O[ord[0..k-1]]
  double G, E; ll C; ll W, Pv;
};
St s;
mt19937_64 rng;
inline double ur(){ return (rng()>>11)*(1.0/9007199254740992.0); }
inline int ri(int m){ return (int)(rng()%m); }
inline double sv(int a,int b){ return S[(size_t)a*n+b]; }
inline double rv(int a,int b){ return R[(size_t)a*n+b]; }
inline ll wviol(int a,int k){ return k<lo[a]? lo[a]-k : (k>hi[a]? k-hi[a] : 0); }

void rebuild(St& t){
  t.pos.assign(n,0); t.PO.assign(n+1,0); t.PP.assign(n+1,0);
  for(int k=0;k<n;k++){ int a=t.ord[k]; t.pos[a]=k; t.PO[k+1]=t.PO[k]+Ov[a]; t.PP[k+1]=t.PP[k]+Pin[a]; }
}
void full(St& t){
  rebuild(t);
  t.G=t.E=0; t.C=0; ll ctx=L0; t.W=0; t.Pv=0;
  for(int k=0;k<n;k++){ int a=t.ord[k]; t.C+=Pin[a]*ctx+Pout[a]*Ov[a]; ctx+=Ov[a]; t.W+=wviol(a,k);
    if(k+1<n){ t.G+=sv(a,t.ord[k+1]); t.E+=rv(a,t.ord[k+1]); } }
  for(int u=0;u<n;u++) for(int v:outE[u]) if(t.pos[u]>t.pos[v]) t.Pv++;
}
inline double objOf(double G,double E,ll C){ return log(Qs+G)-(double)C/B-0.002*E; }

// move: segment A=[i,i+len-1]; J=[j0,j1] adjacent to A (forward: j0=i+len; backward: j1=i-1)
struct Mv { int i,len,j0,j1; bool fwd; double dG,dE; ll dC,dW,dP; };

inline void linkd(int a,int b,double sg,double& dG,double& dE){ if(a<0||b<0) return; dG+=sg*sv(a,b); dE+=sg*rv(a,b); }

void evalMove(Mv& m, bool needViol=true){
  const vector<int>& o=s.ord; int i=m.i,len=m.len,j0=m.j0,j1=m.j1;
  double dG=0,dE=0;
  int A0=o[i], Ae=o[i+len-1], J0=o[j0], Je=o[j1];
  if(m.fwd){ int p=i>0?o[i-1]:-1, nx=j1+1<n?o[j1+1]:-1;
    linkd(p,A0,-1,dG,dE); linkd(Ae,J0,-1,dG,dE); linkd(Je,nx,-1,dG,dE);
    linkd(p,J0,1,dG,dE); linkd(Je,A0,1,dG,dE); linkd(Ae,nx,1,dG,dE);
  } else { int p=j0>0?o[j0-1]:-1, nx=i+len<n?o[i+len]:-1;
    linkd(p,J0,-1,dG,dE); linkd(Je,A0,-1,dG,dE); linkd(Ae,nx,-1,dG,dE);
    linkd(p,A0,1,dG,dE); linkd(Ae,J0,1,dG,dE); linkd(Je,nx,1,dG,dE);
  }
  m.dG=dG; m.dE=dE;
  ll OA=s.PO[i+len]-s.PO[i], PA=s.PP[i+len]-s.PP[i], OJ=s.PO[j1+1]-s.PO[j0], PJ=s.PP[j1+1]-s.PP[j0];
  m.dC = m.fwd ? PA*OJ-PJ*OA : PJ*OA-PA*OJ;
  if(!needViol) return;
  int lj=j1-j0+1; ll dW=0;
  int shA = m.fwd? lj : -lj, shJ = m.fwd? -len : len;
  for(int k=i;k<i+len;k++){ int a=o[k]; dW+=wviol(a,k+shA)-wviol(a,k); }
  for(int k=j0;k<=j1;k++){ int a=o[k]; dW+=wviol(a,k+shJ)-wviol(a,k); }
  ll ab=0,ba=0; // edges A->J and J->A
  for(int k=i;k<i+len;k++){ int a=o[k];
    for(int v:outE[a]){ int pv=s.pos[v]; if(pv>=j0&&pv<=j1) ab++; }
    for(int u:inE[a]){ int pu=s.pos[u]; if(pu>=j0&&pu<=j1) ba++; } }
  m.dW=dW; m.dP = m.fwd? ab-ba : ba-ab;
}
void apply(const Mv& m){
  vector<int>& o=s.ord; vector<int> tmp;
  int lo_=min(m.i,m.j0), hi_=max(m.i+m.len-1,m.j1);
  if(m.fwd){ for(int k=m.j0;k<=m.j1;k++) tmp.push_back(o[k]); for(int k=m.i;k<m.i+m.len;k++) tmp.push_back(o[k]); }
  else { for(int k=m.i;k<m.i+m.len;k++) tmp.push_back(o[k]); for(int k=m.j0;k<=m.j1;k++) tmp.push_back(o[k]); }
  for(int k=lo_;k<=hi_;k++){ o[k]=tmp[k-lo_]; s.pos[o[k]]=k; s.PO[k+1]=s.PO[k]+Ov[o[k]]; s.PP[k+1]=s.PP[k]+Pin[o[k]]; }
  s.G+=m.dG; s.E+=m.dE; s.C+=m.dC; s.W+=m.dW; s.Pv+=m.dP;
}
vector<vector<int>> succL, predL;
// build segment move putting segment starting at y right after x (succ) or segment ending at y right before x (pred)
bool genGuided(Mv& m){
  int x=ri(n); int L=1+ri(3);
  if(ri(2)==0){ if(succL[x].empty()) return false; int y=succL[x][ri(succL[x].size())];
    int px=s.pos[x], py=s.pos[y]; if(py+L>n) L=n-py; m.i=py; m.len=L;
    if(px>=py && px<py+L) return false;
    if(px<py){ if(px+1==py) return false; m.fwd=false; m.j0=px+1; m.j1=py-1; }
    else { m.fwd=true; m.j0=py+L; m.j1=px; }
  } else { if(predL[x].empty()) return false; int y=predL[x][ri(predL[x].size())];
    int px=s.pos[x], py=s.pos[y]; if(py-L+1<0) L=py+1; m.i=py-L+1; m.len=L;
    if(px>=m.i && px<=py) return false;
    if(px>py){ if(px==py+1) return false; m.fwd=true; m.j0=py+1; m.j1=px-1; }
    else { m.fwd=false; m.j0=px; m.j1=m.i-1; }
  }
  return true;
}
bool genLocal(Mv& m, int D){
  int L=1+ri(3); if(L>n-1) return false; int i=ri(n-L+1); int d=1+ri(D);
  m.i=i; m.len=L;
  if(ri(2)){ if(i+L+d-1>=n) return false; m.fwd=true; m.j0=i+L; m.j1=i+L+d-1; }
  else { if(i-d<0) return false; m.fwd=false; m.j0=i-d; m.j1=i-1; }
  return true;
}
double cpu(){ return (double)clock()/CLOCKS_PER_SEC; }

int main(int argc,char** argv){
  if(argc<4){ fprintf(stderr,"usage\n"); return 1; }
  for(int k=4;k<argc;k++){ string a=argv[k]; auto e=a.find('='); P[a.substr(0,e)]=a.substr(e+1); }
  FILE* f=fopen(argv[1],"r"); if(!f) return 2;
  if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3) return 2;
  Qv.resize(n); Ov.resize(n); Pin.resize(n); Pout.resize(n); Qs=0;
  for(int i=0;i<n;i++){ double q; fscanf(f,"%lf %lld %lld %lld",&q,&Ov[i],&Pin[i],&Pout[i]); Qv[i]=q; Qs+=q; }
  S.resize((size_t)n*n); R.resize((size_t)n*n);
  for(size_t k=0;k<(size_t)n*n;k++){ double x; fscanf(f,"%lf",&x); S[k]=x; }
  for(size_t k=0;k<(size_t)n*n;k++){ double x; fscanf(f,"%lf",&x); R[k]=x; }
  int M; fscanf(f,"%d",&M); outE.assign(n,{}); inE.assign(n,{});
  for(int k=0;k<M;k++){ int u,v; fscanf(f,"%d %d",&u,&v); u--; v--; outE[u].push_back(v); inE[v].push_back(u); }
  lo.resize(n); hi.resize(n); for(int i=0;i<n;i++){ int a,b; fscanf(f,"%d %d",&a,&b); lo[i]=a-1; hi[i]=b-1; }
  fclose(f);
  s.ord.resize(n); FILE* g=fopen(argv[2],"r"); for(int k=0;k<n;k++){ int a; fscanf(g,"%d",&a); s.ord[k]=a-1; } fclose(g);
  full(s);
  rng.seed((unsigned long long)par("seed",1)*0x9E3779B97F4A7C15ULL+7);
  string mode = P.count("mode")?P["mode"]:"ca";
  double TL=par("time",20), T0=par("T0",5), T1=par("T1",0.3), lam0=par("lam0",1), lam1=par("lam1",200);
  double kp=par("kp",3), pg=par("pg",0.5), descF=par("desc",0.1), cw0=par("cw0",1.0);
  int cycles=(int)par("cycles",1), D=(int)par("D",12), K=(int)par("K",8); bool adapt=par("adapt",0)>0; double tgt0=par("tgt0",0.3);
  // successor/predecessor lists by linearised weight at the start (Q+G)
  double QG=Qs+s.G;
  succL.assign(n,{}); predL.assign(n,{});
  for(int a=0;a<n;a++){ vector<pair<double,int>> v1,v2;
    for(int b=0;b<n;b++) if(b!=a){ v1.push_back({-(sv(a,b)-0.002*QG*rv(a,b)),b}); v2.push_back({-(sv(b,a)-0.002*QG*rv(b,a)),b}); }
    int k=min(K,(int)v1.size()); partial_sort(v1.begin(),v1.begin()+k,v1.end()); partial_sort(v2.begin(),v2.begin()+k,v2.end());
    for(int t=0;t<k;t++){ succL[a].push_back(v1[t].second); predL[a].push_back(v2[t].second); } }
  double obj0=objOf(s.G,s.E,s.C);
  fprintf(stderr,"init obj=%.6f W=%lld P=%lld C/B=%.4f QG=%.2f\n",obj0,s.W,s.Pv,(double)s.C/B,QG);
  St best=s; double bestObj = (s.W==0&&s.Pv==0&&s.C<=B)? obj0 : -1e18;
  double t0=cpu();
  ll props=0, acc=0, near=0, nearRejInf=0, nearRejBud=0, impr=0, imprRejInf=0, imprRejBud=0, nearFeasRej=0, infeasVisits=0, visits=0, bestUpd=0;
  auto score_move=[&](Mv& m,double cw)->double{ double QGc=Qs+s.G; double d=log(QGc+m.dG)-log(QGc)-cw*(double)m.dC/B-0.002*m.dE; return d*QGc; };
  auto tryBest=[&](){ if(s.W==0&&s.Pv==0&&s.C<=B){ double ob=objOf(s.G,s.E,s.C); if(ob>bestObj+1e-12){ bestObj=ob; best=s; bestUpd++; } } };
  if(mode=="eject"){
    // exact depth-2 test: every Or-opt move m1 (len 1-3, any target) that is improving but window/prec-infeasible,
    // followed by every repair Or-opt move of a segment containing a violating agent; report best feasible pair.
    double vmax=par("vmax",12); St base=s; ll n1=0,n1imp=0,n1inf=0,pairs=0,feasPairs=0,imprPairs=0; double bestPair=-1e18;
    auto enumMoves=[&](int i,int len,auto&& fn){ for(int t=0;t<n;t++){ Mv m; m.i=i; m.len=len;
        if(t>=i+len){ m.fwd=true; m.j0=i+len; m.j1=t; } else if(t<i){ m.fwd=false; m.j0=t; m.j1=i-1; } else continue; fn(m);} };
    vector<Mv> cand;
    for(int len=1;len<=3;len++) for(int i=0;i+len<=n;i++) enumMoves(i,len,[&](Mv& m){ evalMove(m); n1++;
        if(s.C+m.dC>B) return; double d=score_move(m,1.0); if(d<=1e-9) return; n1imp++;
        if(m.dW==0&&m.dP==0){ return; } n1inf++; if(m.dW+kp*m.dP<=vmax) cand.push_back(m); });
    fprintf(stderr,"EJECT moves=%lld improving=%lld improving_infeasible=%lld cand(viol<=%.0f)=%zu\n",n1,n1imp,n1inf,vmax,cand.size());
    for(auto& m1:cand){ s=base; apply(m1);
      vector<char> bad(n,0); for(int k=0;k<n;k++){ int a=s.ord[k]; if(wviol(a,k)) bad[k]=1; for(int v:outE[a]) if(s.pos[v]<k){ bad[k]=1; bad[s.pos[v]]=1; } }
      for(int len=1;len<=3;len++) for(int i=0;i+len<=n;i++){ bool hit=false; for(int k=i;k<i+len;k++) if(bad[k]) hit=true; if(!hit) continue;
        enumMoves(i,len,[&](Mv& m2){ evalMove(m2); pairs++; if(s.C+m2.dC>B) return; if(s.W+m2.dW!=0||s.Pv+m2.dP!=0) return; feasPairs++;
          double ob=objOf(s.G+m2.dG,s.E+m2.dE,s.C+m2.dC); if(ob>bestPair) bestPair=ob;
          if(ob>bestObj+1e-12){ imprPairs++; St keep=s; apply(m2); bestObj=ob; best=s; bestUpd++; s=keep; } }); }
    }
    fprintf(stderr,"EJECT pairs=%lld feasible=%lld improving=%lld bestPairObj=%.6f (obj0 %.6f) cpu=%.1f\n",pairs,feasPairs,imprPairs,bestPair,obj0,cpu());
  } else
  if(mode=="hard"){
    // fixed-temperature SA with hard constraints; diagnostic counters
    double T=T0; ll hist[6]={0},histF[6]={0};
    while(true){
      if((props&255)==0 && cpu()-t0>TL) break;
      Mv m; bool ok = ur()<pg ? genGuided(m) : genLocal(m,D); if(!ok) continue; props++;
      evalMove(m); double d=score_move(m,1.0);
      bool inf = (m.dW!=0||m.dP!=0); bool bud = s.C+m.dC>B;
      { int b = d>0?5: d>-2?4: d>-10?3: d>-100?2: d>-1000?1:0; hist[b]++; if(!inf&&!bud) histF[b]++; }
      if(d>-10 && par("dbg",0)>0 && ri(20)==0) fprintf(stderr,"mv i=%d len=%d j=[%d,%d] fwd=%d dG=%.3f dE=%.4f dC=%lld d=%.4f dW=%lld dP=%lld\n",m.i,m.len,m.j0,m.j1,(int)m.fwd,m.dG,m.dE,m.dC,d,m.dW,m.dP);
      if(d>-T){ near++; if(inf) nearRejInf++; else if(bud) nearRejBud++; }
      if(d>1e-9){ impr++; if(inf) imprRejInf++; else if(bud) imprRejBud++; }
      if(inf||bud) continue;
      if(d>=0 || ur()<exp(d/T)){ apply(m); acc++; tryBest(); }
    }
    fprintf(stderr,"HIST all: <-1000 %lld | -1000..-100 %lld | -100..-10 %lld | -10..-2 %lld | -2..0 %lld | >0 %lld\n",hist[0],hist[1],hist[2],hist[3],hist[4],hist[5]);
    fprintf(stderr,"HIST feas: %lld | %lld | %lld | %lld | %lld | %lld\n",histF[0],histF[1],histF[2],histF[3],histF[4],histF[5]);
    fprintf(stderr,"DIAG props=%lld acc=%lld near=%lld nearRejInf=%lld (%.2f%%) nearRejBud=%lld impr=%lld imprRejInf=%lld (%.2f%%) imprRejBud=%lld\n",
      props,acc,near,nearRejInf,100.0*nearRejInf/max(1LL,near),nearRejBud,impr,imprRejInf,100.0*imprRejInf/max(1LL,impr),imprRejBud);
  } else {
    double tCA = TL*(1-descF)/cycles;
    for(int cy=0;cy<cycles;cy++){
      if(cy>0){ s=best; }
      double cs=cpu(); double lamA=lam0; ll winI=0, winV=0;
      while(true){
        double el=cpu()-cs; if(el>tCA) break;
        for(int it=0;it<256;it++){
          double fr=el/tCA; double T=T0*pow(T1/T0,fr);
          double lam = adapt? lamA : lam0*pow(lam1/lam0,fr);
          double cw = cw0*pow(1.0/cw0,fr);
          Mv m; bool ok = ur()<pg ? genGuided(m) : genLocal(m,D); if(!ok) continue; props++;
          evalMove(m); if(s.C+m.dC>B) continue;
          double d=score_move(m,cw) - lam*((double)m.dW + kp*(double)m.dP);
          if(d>=0 || ur()<exp(d/T)){ apply(m); acc++; tryBest(); }
          visits++; winV++; if(s.W||s.Pv){ infeasVisits++; winI++; }
          if(adapt && winV>=2000){ double tg=tgt0*(1-fr); double sh=(double)winI/winV; if(sh>tg) lamA*=1.15; else lamA/=1.15; lamA=max(1e-3,min(lamA,1e4)); winV=winI=0; }
        }
      }
      // force feasibility: if current infeasible, keep raising lambda at low T until feasible (bounded)
      fprintf(stderr,"cycle %d end: curObj=%.6f W=%lld P=%lld best=%.6f lamA=%.3f\n",cy,objOf(s.G,s.E,s.C),s.W,s.Pv,bestObj,lamA);
    }
    // final feasible-only descent from best feasible (and from current if feasible)
    double tD = TL*descF; vector<St> starts; starts.push_back(best); if(s.W==0&&s.Pv==0) starts.push_back(s);
    for(size_t z=0; z<starts.size(); z++){ s=starts[z]; double ds=cpu();
      while(cpu()-ds < tD/starts.size()){
        for(int it=0;it<256;it++){ Mv m; bool ok = ur()<pg ? genGuided(m) : genLocal(m,D); if(!ok) continue; props++;
          evalMove(m); if(m.dW||m.dP||s.C+m.dC>B) continue; double d=score_move(m,1.0);
          if(d>1e-9){ apply(m); acc++; tryBest(); } }
      }
    }
    fprintf(stderr,"CA props=%lld acc=%lld infeasShare=%.3f bestUpd=%lld\n",props,acc,(double)infeasVisits/max(1LL,visits),bestUpd);
  }
  // verify best
  St chk=best; full(chk);
  fprintf(stderr,"FINAL obj0=%.6f best=%.6f gain=%+.4f%% W=%lld P=%lld C<=B=%d cpu=%.2f\n",obj0,objOf(chk.G,chk.E,chk.C),
     100*(exp(objOf(chk.G,chk.E,chk.C)-obj0)-1),chk.W,chk.Pv,(int)(chk.C<=B),cpu());
  FILE* o=fopen(argv[3],"w"); for(int k=0;k<n;k++) fprintf(o,"%d%c",best.ord[k]+1,k+1<n?' ':'\n'); fclose(o);
}

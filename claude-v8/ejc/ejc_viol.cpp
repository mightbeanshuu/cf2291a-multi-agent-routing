// ejc.cpp - Lin-Kernighan style variable-depth searches for 2291A orders.
// Mode A: cyclic ejection chain (agents rotated along a chain of positions, LK gain criterion).
// Mode B: or-opt LK (chain of block moves, each next move must break a link forced by the previous one).
// usage: ejc IN START(file|smith) OUT mode(A|B) seconds [seed] [maxDepth] [K] [Lmax] [tol]
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static chrono::steady_clock::time_point T0;
static double el(){return chrono::duration<double>(chrono::steady_clock::now()-T0).count();}

int n; ll L0,B; double Qsum; vector<double> Qv; vector<ll> O,pin,pout; vector<double> S,R;
vector<vector<int>> preds,succs; vector<int> lw,rw; int M;
vector<int> srank;
int VIRT;
vector<double> W; // (n+1)^2, VIRT row/col = 0
vector<double> bestOut;
double kC,kR;
int noEsc=0; int K=8, Lmax=30, maxDepth=8; double tol=0;
vector<vector<int>> topSucc,topPred;

struct Eval{double G,E;ll C;double F;bool feas;};
Eval exact(const vector<int>&o){
  Eval e{0,0,0,0,true}; ll T=L0;
  for(int k=0;k<n;k++){int a=o[k]; e.C+=pin[a]*T+pout[a]*O[a]; T+=O[a]; if(k+1<n){e.G+=S[(size_t)a*n+o[k+1]]; e.E+=R[(size_t)a*n+o[k+1]];}}
  vector<int> p(n); for(int k=0;k<n;k++)p[o[k]]=k;
  for(int a=0;a<n;a++){ if(p[a]<lw[a]||p[a]>rw[a]) e.feas=false; for(int u:preds[a]) if(p[u]>p[a]) e.feas=false;}
  if(e.C>B) e.feas=false;
  e.F=log(Qsum+e.G)-(double)e.C/(double)B-0.002*e.E; return e;
}
double points(const Eval&e){double U=Qsum+100.0*(n-1);return 100*(Qsum+e.G)/U*exp(-(double)e.C/(double)B-0.002*e.E);}

void buildW(double QG){
  kC=QG/(double)B; kR=0.002*QG; int N1=n+1;
  W.assign((size_t)N1*N1,0.0);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++) W[(size_t)a*N1+b]= a==b? -1e9 : S[(size_t)a*n+b]-kR*R[(size_t)a*n+b];
  bestOut.assign(N1,0);
  for(int a=0;a<n;a++){double m=-1e18;for(int b=0;b<n;b++)if(b!=a)m=max(m,W[(size_t)a*N1+b]);bestOut[a]=m;}
  topSucc.assign(n,{});topPred.assign(n,{});
  for(int a=0;a<n;a++){
    vector<pair<double,int>> v,w;
    for(int b=0;b<n;b++) if(b!=a&&abs(srank[a]-srank[b])<=100){v.push_back({-W[(size_t)a*N1+b],b});w.push_back({-W[(size_t)b*N1+a],b});}
    int kk=min((int)v.size(),K);
    partial_sort(v.begin(),v.begin()+kk,v.end());partial_sort(w.begin(),w.begin()+kk,w.end());
    for(int i=0;i<kk;i++){topSucc[a].push_back(v[i].second);topPred[a].push_back(w[i].second);}
  }
}
inline double Wf(int a,int b){return W[(size_t)a*(n+1)+b];}
inline double cst(int a,int b){return bestOut[a]-Wf(a,b);} // reduced (>=0 for real a)

vector<int> ord,pos; vector<ll> PO,PP; // prefix over positions
void rebuildPrefix(){PO.assign(n+1,0);PP.assign(n+1,0);for(int k=0;k<n;k++){PO[k+1]=PO[k]+O[ord[k]];PP[k+1]=PP[k]+pin[ord[k]];pos[ord[k]]=k;}}
inline int Aat(int p){return (p<0||p>=n)?VIRT:ord[p];}

// ---------------- stats
double bestByViol[6]={-1e18,-1e18,-1e18,-1e18,-1e18,-1e18}; double bestInfG=-1e18; int bestInfNV=0,bestInfTV=0,bestInfDepth=0; long long posInfeas=0; double maxClosedNeg=-1e18; long long nImp=0, nRejExact=0; map<int,int> depthHist; vector<int> spans; double sumGainLin=0;
struct ImpRec{int depth,span; double dF; string what;}; vector<ImpRec> imps;

// =============== Mode A: cyclic ejection chain =================
vector<int> P; // chain positions
int bestDepthA; double bestGA; vector<int> bestPA; bool foundA;
vector<int> brA={8,5,3,2,2,1,1,1,1,1,1,1,1,1,1,1};
long long evalsA=0;
// new agent at chain index j: idx j>=1 gets ord[P[j-1]], idx0 gets ord[P[last]]
inline int newAgentIdx(int j,int last){return j==0? ord[P[last]] : ord[P[j-1]];}
int agentAtNew(int q,int last){for(int j=0;j<=last;j++) if(P[j]==q) return newAgentIdx(j,last); return Aat(q);}
int curPosA(int a,int last){ // position of agent a in closed state
  int p=pos[a]; for(int j=0;j<=last;j++) if(P[j]==p){ // a moved
      int nj = (j==last)?0:j+1; return P[nj]; }
  return p;
}
double closedGainA(int last,double&dC_out){
  evalsA++;
  int k=last+1; static double dO[64],dp[64]; static int pp[64];
  double dC=0;
  for(int j=0;j<k;j++){int p=P[j];int na=newAgentIdx(j,last),oa=ord[p];dO[j]=(double)(O[na]-O[oa]);dp[j]=(double)(pin[na]-pin[oa]);pp[j]=p;
    dC+=dO[j]*(double)(PP[n]-PP[p+1]) + dp[j]*(double)PO[p];}
  for(int a=0;a<k;a++)for(int b=0;b<k;b++) if(pp[a]<pp[b]) dC+=dO[a]*dp[b];
  // links
  static int lk[128];int nl=0;
  for(int j=0;j<k;j++){int p=P[j]; for(int q=p-1;q<=p;q++){ if(q<-1||q>=n) continue; bool dup=false; for(int t=0;t<nl;t++) if(lk[t]==q){dup=true;break;} if(!dup) lk[nl++]=q; }}
  double dW=0;
  for(int t=0;t<nl;t++){int q=lk[t]; dW+=Wf(agentAtNew(q,last),agentAtNew(q+1,last))-Wf(Aat(q),Aat(q+1));}
  dC_out=dC; return dW-kC*dC;
}
bool feasA(int last,ll Ccur,double dC){
  if((double)Ccur+dC>(double)B) return false;
  for(int j=0;j<=last;j++){int a=newAgentIdx(j,last);int np=P[j]; if(np<lw[a]||np>rw[a]) return false;
    for(int u:preds[a]) if(curPosA(u,last)>np) return false; for(int v:succs[a]) if(curPosA(v,last)<np) return false;}
  return true;
}
ll Ccur;
void dfsA(int last){ // chain P[0..last], floating = ord[P[last]]
  if(foundA) return;
  int depth=last; if(depth>=maxDepth) return;
  int f=ord[P[last]];
  // candidate positions
  vector<pair<double,int>> cand;
  auto tryq=[&](int q){
    if(q<0||q>=n) return; for(int j=0;j<=last;j++) if(P[j]==q) return;
    int y=ord[q]; if(abs(q-pos[f])>200) return; (void)y;
    P.push_back(q); int nl=last+1; double dC; double G=closedGainA(nl,dC);
    // open gain: closure links at P[0]
    int f2=ord[P[nl]]; int p0=P[0];
    double open=G + cst(agentAtNew(p0-1,nl),f2) + (p0+1<n? cst(f2,agentAtNew(p0+1,nl)):0);
    if(G>bestGA+1e-9){ if(feasA(nl,Ccur,dC)){bestGA=G;bestPA=P;bestDepthA=nl;} else posInfeas++; }
    if(G>maxClosedNeg) maxClosedNeg=G;
    P.pop_back();
    if(open>-tol) cand.push_back({-open,q});
  };
  for(int u:topPred[f]){int pu=curPosA(u,last); tryq(pu+1);}
  for(int v:topSucc[f]){int pv=curPosA(v,last); tryq(pv-1);}
  sort(cand.begin(),cand.end()); cand.erase(unique(cand.begin(),cand.end()),cand.end());
  int br=brA[min(depth,(int)brA.size()-1)];
  for(int i=0;i<(int)cand.size()&&i<br;i++){P.push_back(cand[i].second);dfsA(last+1);P.pop_back(); if(bestGA>1e-7){foundA=true;return;}}
}
void applyRotationA(const vector<int>&PB,vector<int>&o){ // closed state of chain PB
  int last=PB.size()-1; vector<int> na(PB.size());
  for(int j=0;j<=last;j++) na[j]= j==0? o[PB[last]] : o[PB[j-1]];
  for(int j=0;j<=last;j++) o[PB[j]]=na[j];
}

// =============== Mode B: or-opt LK ================
struct Mv{int i,j,t;};
struct Lnk{int u,v;};
vector<Lnk> remL,addL; // chain-wide tabu
vector<int> brB={6,4,3,2,1,1,1,1,1,1,1,1};
double bestGB; vector<Mv> bestSeqB, seqB; bool foundB; long long evalsB=0;
inline bool inL(const vector<Lnk>&L,int u,int v,int from=0){for(size_t t=from;t<L.size();t++) if(L[t].u==u&&L[t].v==v) return true; return false;}
// gain of move on current ord; fills links
inline double evalMove(int i,int j,int t,double&dC,Lnk*rm,Lnk*ad){
  evalsB++;
  double OX=PO[j+1]-PO[i],PX=PP[j+1]-PP[i];
  if(t<=i){double OY=PO[i]-PO[t],PY=PP[i]-PP[t]; dC=OX*PY-OY*PX;}
  else {double OY=PO[t]-PO[j+1],PY=PP[t]-PP[j+1]; dC=OY*PX-OX*PY;}
  int a=Aat(i-1),b=Aat(i),c=Aat(j),d=Aat(j+1),e=Aat(t-1),f=Aat(t);
  rm[0]={a,b};rm[1]={c,d};rm[2]={e,f}; ad[0]={a,d};ad[1]={e,b};ad[2]={c,f};
  double dW=Wf(a,d)+Wf(e,b)+Wf(c,f)-Wf(a,b)-Wf(c,d)-Wf(e,f);
  return dW-kC*dC;
}
void applyMove(const Mv&m){
  int i=m.i,j=m.j,t=m.t;
  if(t<=i) rotate(ord.begin()+t,ord.begin()+i,ord.begin()+j+1); else rotate(ord.begin()+i,ord.begin()+j+1,ord.begin()+t);
  int lo=min(i,t),hi=max(j+1,t); for(int k=lo;k<hi;k++){pos[ord[k]]=k;PO[k+1]=PO[k]+O[ord[k]];PP[k+1]=PP[k]+pin[ord[k]];}
}
Mv inverse(const Mv&m){int L=m.j-m.i+1; if(m.t<=m.i) return Mv{m.t,m.t+L-1,m.j+1}; return Mv{m.t-L,m.t-1,m.i};}
long long whyB[3]={0,0,0};
bool feasFull(ll C){
  if(C>B) {whyB[0]++;return false;}
  for(int a=0;a<n;a++){int p=pos[a]; if(p<lw[a]||p>rw[a]) {whyB[1]++;return false;}}
  for(int a=0;a<n;a++){int p=pos[a]; for(int u:preds[a]) if(pos[u]>p) {whyB[2]++;return false;}}
  return true;
}
struct CandB{double key,G,dC; Mv m; Lnk ad[3]; Lnk rm[3]; int chosen;};
void genBreak(int k,double G,vector<CandB>&out,const vector<Lnk>&frontierAdded){
  // break link between positions k and k+1
  int u=Aat(k),v=Aat(k+1);
  auto consider=[&](int i,int j,int t,int chosen){
    if(i<0||j>=n||i>j) return; if(j-i+1>Lmax) return;
    if(!(t<i || t>j+1)) return;
    if(t<0||t>n) return;
    CandB c; double dC; double g=evalMove(i,j,t,dC,c.rm,c.ad);
    // tabu: removed links must not be chain-added unless in frontier; added must not be chain-removed
    for(int z=0;z<3;z++){ if(c.rm[z].u==VIRT&&c.rm[z].v==VIRT) continue;
      if(inL(addL,c.rm[z].u,c.rm[z].v) && !inL(frontierAdded,c.rm[z].u,c.rm[z].v)) return;
      if(inL(remL,c.ad[z].u,c.ad[z].v)) return; }
    c.G=G+g;c.dC=dC;c.m={i,j,t};c.chosen=chosen;
    double mx=0; for(int z=0;z<3;z++) if(z!=chosen) mx=max(mx,cst(c.ad[z].u,c.ad[z].v));
    c.key=c.G+mx; out.push_back(c);
  };
  if(u!=VIRT){
    for(int a:topSucc[u]){int pa=pos[a]; for(int L=1;L<=Lmax;L++) consider(pa,pa+L-1,k+1,1);} // T1 chosen (u,a)=ad[1]
    for(int s:topSucc[u]){int ps=pos[s]; for(int L=1;L<=Lmax&&k-L+1>=0;L++) consider(k-L+1,k,ps,2);} // T4 block ending at u before s: chosen (u,s)=ad[2]
  }
  if(v!=VIRT){
    for(int b:topPred[v]){int pb=pos[b]; for(int L=1;L<=Lmax&&pb-L+1>=0;L++) consider(pb-L+1,pb,k+1,2);} // T2 chosen (b,v)=ad[2]
    for(int p:topPred[v]){int pp_=pos[p]; for(int L=1;L<=Lmax;L++) consider(k+1,k+L,pp_+1,1);} // T3 block starting at v after p: chosen (p,v)=ad[1]
  }
}
int repairOn=0, repLmax=8; long long nRepairNodes=0, repairImp=0; bool lastWasRepair=false;
void genRepair(int v,double G,vector<CandB>&out,const vector<Lnk>&frontierAdded){
  int p=pos[v];
  auto consider=[&](int i,int j,int t){
    if(i<0||j>=n||i>j) return; if(!(t<i||t>j+1)) return; if(t<0||t>n) return;
    CandB c; double dC; double g=evalMove(i,j,t,dC,c.rm,c.ad);
    for(int z=0;z<3;z++){ if(inL(remL,c.ad[z].u,c.ad[z].v)) return; }
    c.G=G+g;c.dC=dC;c.m={i,j,t};c.chosen=-1;
    double mx=0; for(int z=0;z<3;z++) mx=max(mx,cst(c.ad[z].u,c.ad[z].v));
    c.key=c.G+mx; out.push_back(c);
  };
  int lo=lw[v],hi=rw[v];
  for(int L=1;L<=repLmax;L++){
    if(p>hi){ // move left
      for(int np=lo;np<=hi;np++){ consider(p,p+L-1,np); consider(p-L+1,p,np-L+1); }
    } else if(p<lo){
      for(int np=lo;np<=hi;np++){ consider(p,p+L-1,np+L); consider(p-L+1,p,np+1); }
    }
  }
}
void dfsB(int depth,double G,ll C,vector<Lnk> frontier){
  if(foundB||depth>=maxDepth) return;
  vector<CandB> cands;
  if(repairOn){ vector<int> viol; for(int a=0;a<n;a++){int p=pos[a]; if(p<lw[a]||p>rw[a]) viol.push_back(a);}
    if(!viol.empty()){ nRepairNodes++; if(viol.size()<=4) for(int v:viol) genRepair(v,G,cands,frontier); if(repairOn==1) frontier.clear(); } }
  for(auto&f:frontier){
    if(G+cst(f.u,f.v)<=-tol) continue; // LK open-gain gate
    int k; if(f.u==VIRT) k=-1; else {k=pos[f.u]; if(Aat(k+1)!=f.v) continue;}
    genBreak(k,G,cands,frontier);
  }
  sort(cands.begin(),cands.end(),[](const CandB&a,const CandB&b){return a.key>b.key;});
  int br=brB[min(depth,(int)brB.size()-1)]; int taken=0;
  for(size_t ci=0;ci<cands.size()&&taken<br;ci++){
    CandB&c=cands[ci]; if(c.key<=-tol) break;
    // skip near-duplicate moves
    taken++;
    applyMove(c.m); seqB.push_back(c.m);
    ll C2=C+(ll)llround(c.dC);
    size_t r0=remL.size(),a0=addL.size();
    for(int z=0;z<3;z++){remL.push_back(c.rm[z]);addL.push_back(c.ad[z]);}
    if(c.G>bestGB+1e-9){ if(feasFull(C2)){bestGB=c.G;bestSeqB=seqB;} else { posInfeas++;
        int nv=0,tv=0; for(int a=0;a<n;a++){int p=pos[a]; int d= p<lw[a]? lw[a]-p : (p>rw[a]? p-rw[a]:0); if(d){nv++;tv+=d;}}
        for(int b=0;b<6;b++){int lim= b==0?1: b==1?2: b==2?3: b==3?5: b==4?10:1000000; if(tv<=lim && c.G>bestByViol[b]) bestByViol[b]=c.G;}
        if(c.G>bestInfG){bestInfG=c.G;bestInfNV=nv;bestInfTV=tv;bestInfDepth=depth+1;} } }
    if(c.G>maxClosedNeg) maxClosedNeg=c.G;
    vector<Lnk> nf; for(int z=0;z<3;z++) if(z!=c.chosen) nf.push_back(c.ad[z]);
    dfsB(depth+1,c.G,C2,nf);
    remL.resize(r0);addL.resize(a0);
    seqB.pop_back(); applyMove(inverse(c.m));
    if(bestGB>1e-7){foundB=true;return;}
  }
}

int main(int argc,char**argv){
  T0=chrono::steady_clock::now();
  if(argc<6){fprintf(stderr,"usage\n");return 1;}
  FILE*fi=fopen(argv[1],"r");
  auto rd=[&](){double x;if(fscanf(fi,"%lf",&x)!=1) x=0;return x;};
  n=(int)rd();L0=(ll)llround(rd());B=(ll)llround(rd());
  Qv.resize(n);O.resize(n);pin.resize(n);pout.resize(n);Qsum=0;
  for(int i=0;i<n;i++){Qv[i]=rd();O[i]=(ll)llround(rd());pin[i]=(ll)llround(rd());pout[i]=(ll)llround(rd());Qsum+=Qv[i];}
  S.resize((size_t)n*n);R.resize((size_t)n*n);
  for(auto&x:S)x=rd(); for(auto&x:R)x=rd();
  M=(int)rd(); preds.assign(n,{});succs.assign(n,{});
  for(int e=0;e<M;e++){int u=(int)rd()-1,v=(int)rd()-1;preds[v].push_back(u);succs[u].push_back(v);}
  lw.resize(n);rw.resize(n);for(int i=0;i<n;i++){lw[i]=(int)rd()-1;rw[i]=(int)rd()-1;}
  fclose(fi);
  string mode=argv[4]; double secs=atof(argv[5]); unsigned seed=argc>6?atoi(argv[6]):1;
  if(argc>7) maxDepth=atoi(argv[7]); if(argc>8) K=atoi(argv[8]); if(argc>9) Lmax=atoi(argv[9]); if(argc>10) tol=atof(argv[10]);
  VIRT=n;
  auto parseBr=[&](const char*env,vector<int>&v){const char*e=getenv(env);if(!e)return;v.clear();string x=e;stringstream ss(x);string t;while(getline(ss,t,','))v.push_back(atoi(t.c_str()));};
  parseBr("BRA",brA);parseBr("BRB",brB);
  if(getenv("NOESC")) noEsc=1; if(getenv("REPAIR")) repairOn=atoi(getenv("REPAIR")); if(getenv("REPL")) repLmax=atoi(getenv("REPL"));
  vector<int> sm(n);iota(sm.begin(),sm.end(),0);
  stable_sort(sm.begin(),sm.end(),[&](int a,int b){return (__int128)O[a]*pin[b]<(__int128)O[b]*pin[a];});
  srank.resize(n);for(int k=0;k<n;k++)srank[sm[k]]=k;
  ord.resize(n);pos.resize(n);
  string st=argv[2];
  if(st=="smith"){
    // greedy feasible Smith construction with tightened windows
    vector<int> l2=lw,r2=rw,indeg(n,0),topo;for(int v=0;v<n;v++)indeg[v]=preds[v].size();
    for(int v=0;v<n;v++)if(!indeg[v])topo.push_back(v);
    for(size_t z=0;z<topo.size();z++)for(int v:succs[topo[z]])if(!--indeg[v])topo.push_back(v);
    for(int u:topo)for(int v:succs[u])l2[v]=max(l2[v],l2[u]+1);
    for(int z=n-1;z>=0;z--){int u=topo[z];for(int v:succs[u])r2[u]=min(r2[u],r2[v]-1);}
    vector<char> placed(n,0);vector<int> npred(n);for(int v=0;v<n;v++)npred[v]=preds[v].size();
    for(int k=0;k<n;k++){
      vector<int> cnt(n,0);for(int a=0;a<n;a++)if(!placed[a])cnt[max(r2[a],0)]++;
      for(int d=1;d<n;d++)cnt[d]+=cnt[d-1];
      int dmin=n;for(int d=k;d<n;d++)if(cnt[d]>d-k){dmin=d;break;}
      int best=-1;
      for(int a=0;a<n;a++)if(!placed[a]&&!npred[a]&&l2[a]<=k&&r2[a]<=dmin){if(best<0||srank[a]<srank[best])best=a;}
      if(best<0)for(int a=0;a<n;a++)if(!placed[a]&&!npred[a]&&(best<0||r2[a]<r2[best]))best=a;
      placed[best]=1;ord[k]=best;for(int v:succs[best])npred[v]--;
    }
  } else {
    FILE*fs=fopen(argv[2],"r");for(int k=0;k<n;k++){int x;if(fscanf(fs,"%d",&x)!=1){fprintf(stderr,"bad start\n");return 1;}ord[k]=x-1;}fclose(fs);
  }
  Eval e0=exact(ord);
  fprintf(stderr,"start: feas=%d points=%.6f F=%.9f G=%.1f E=%.2f C/B=%.6f\n",e0.feas,points(e0),e0.F,e0.G,e0.E,(double)e0.C/B);
  buildW(Qsum+e0.G); rebuildPrefix(); Eval cur=e0; Ccur=e0.C;
  mt19937 rng(seed);
  int pass=0; double lastImpT=0;
  int baseDepth=maxDepth; vector<int> brA0=brA,brB0=brB; int esc=0;
  while(el()<secs){
    pass++; bool any=false; vector<int> starts(mode=="A"? n : n+1); iota(starts.begin(),starts.end(), mode=="A"?0:-1); shuffle(starts.begin(),starts.end(),rng);
    for(int s:starts){
      if(el()>=secs) break;
      bool imp=false; vector<int> newOrd; int depth=0;
      if(mode=="A"){
        P.assign(1,s);bestGA=1e-7;bestPA.clear();foundA=false; dfsA(0);
        if(!bestPA.empty()){newOrd=ord;applyRotationA(bestPA,newOrd);depth=bestPA.size();imp=true;}
      } else {
        // starting link k=s between s and s+1; frontier = that link
        int u=Aat(s),v=Aat(s+1); bestGB=1e-7;bestSeqB.clear();foundB=false;remL.clear();addL.clear();seqB.clear();
        vector<Lnk> fr={{u,v}};
        dfsB(0,0.0,Ccur,fr);
        if(!bestSeqB.empty()){ // apply sequence to a copy
          vector<int> save=ord; for(auto&m:bestSeqB) applyMove(m); newOrd=ord; ord=save; rebuildPrefix(); depth=bestSeqB.size(); imp=true;}
      }
      if(imp){
        Eval ne=exact(newOrd);
        if(ne.feas && ne.F>cur.F+1e-12){
          int lo=n,hi=-1;for(int k=0;k<n;k++)if(newOrd[k]!=ord[k]){lo=min(lo,k);hi=max(hi,k);}
          nImp++;depthHist[depth]++; imps.push_back({depth,hi-lo+1,ne.F-cur.F,""});
          ord=newOrd;cur=ne;Ccur=ne.C;buildW(Qsum+ne.G);rebuildPrefix();any=true;lastImpT=el();
        } else nRejExact++;
      }
    }
    fprintf(stderr,"pass %d t=%.2f points=%.6f imps=%lld rej=%lld depth=%d esc=%d\n",pass,el(),points(cur),nImp,nRejExact,maxDepth,esc);
    if(!any){ if(noEsc) break; // escalate
      esc++; if(esc>4) { // restart widths but keep deeper
        if(maxDepth>=baseDepth+8) break; }
      maxDepth+=2; for(int z=0;z<3;z++){brA[z]+=3;brB[z]+=2;}
    }
  }
  FILE*fo=fopen(argv[3],"w");for(int k=0;k<n;k++)fprintf(fo,"%d\n",ord[k]+1);fclose(fo);
  Eval ef=exact(ord);
  printf("RESULT start=%.6f final=%.6f pct=%+.4f imps=%lld rejExact=%lld passes=%d t=%.1f lastImp=%.2f evalsA=%lld evalsB=%lld feas=%d\n",points(e0),points(ef),100*(points(ef)/points(e0)-1),nImp,nRejExact,pass,el(),lastImpT,evalsA,evalsB,ef.feas);
  printf("VIOL bestInf G=%.2f nviol=%d totviol=%d depth=%d | best G with totviol<=1:%.2f <=2:%.2f <=3:%.2f <=5:%.2f <=10:%.2f any:%.2f  (Q+G=%.0f)\n",bestInfG,bestInfNV,bestInfTV,bestInfDepth,bestByViol[0],bestByViol[1],bestByViol[2],bestByViol[3],bestByViol[4],bestByViol[5],kC*B);printf("REPAIRNODES %lld\n",nRepairNodes);printf("WHY budget=%lld window=%lld prec=%lld\n",whyB[0],whyB[1],whyB[2]);printf("POSINFEAS %lld maxClosedLinGain %.3f (W units; kC=%.3e)\n",posInfeas,maxClosedNeg,kC);printf("DEPTHS");for(auto&kv:depthHist)printf(" d%d:%d",kv.first,kv.second);printf("\n");
  // top improvements
  sort(imps.begin(),imps.end(),[](const ImpRec&a,const ImpRec&b){return a.dF>b.dF;});
  printf("TOPIMP");for(size_t i=0;i<imps.size()&&i<8;i++)printf(" [d%d span%d dF%.2e]",imps[i].depth,imps[i].span,imps[i].dF);printf("\n");
  return 0;
}

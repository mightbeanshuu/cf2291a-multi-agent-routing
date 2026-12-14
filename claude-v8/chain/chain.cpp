// chain.cpp : simulated annealing in CHAIN space for CF 2291A.
// State = successor function (disjoint chains). Order = chains sorted by composite Smith ratio sum(o)/sum(pin).
// Objective = log(Q+G) - C/B - 0.002E - penalty(windows, precedence, budget), all exact for the induced order
// (junction links between consecutive chains are counted).
// env: ROUTE_SECONDS (default 4.7), ROUTE_SEED, CH_K (cand list size), CH_T0, CH_T1, CH_PW (penalty weight),
//      CH_INIT=<file> optional start order (1-based perm) -> decomposed into PAV chains.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static chrono::steady_clock::time_point T0;
static double el(){return chrono::duration<double>(chrono::steady_clock::now()-T0).count();}
static uint64_t rs=88172645463325252ULL;
static inline uint64_t rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline double urand(){return (rnd()>>11)*(1.0/9007199254740992.0);}

int n; ll L,B; vector<double> q; vector<ll> o,pin,pout; vector<double> S,R; // S[i*n+j]
vector<pair<int,int>> E; vector<int> lw,rw; double Qs; ll Cconst;
vector<vector<int>> outc,inc;
// chain store
struct Ch{vector<int> s; ll O=0,P=0,Cin=0; double G=0,Rk=0; int lo=0,hi=0; bool alive=false;};
vector<Ch> ch; vector<int> freeIds; vector<int> cid,idx,suc,pre;
vector<int> sorted_; // alive chain ids sorted by ratio
static inline bool lessR(int x,int y){ // O_x/P_x < O_y/P_y
  __int128 a=(__int128)ch[x].O*ch[y].P, b=(__int128)ch[y].O*ch[x].P; if(a!=b) return a<b; return x<y;}
int newId(){int id; if(!freeIds.empty()){id=freeIds.back();freeIds.pop_back();} else {id=ch.size();ch.emplace_back();} return id;}
void killChain(int id){ // remove from sorted
  auto it=lower_bound(sorted_.begin(),sorted_.end(),id,lessR); // ratios unchanged since insertion
  while(*it!=id) ++it; sorted_.erase(it); ch[id].alive=false; ch[id].s.clear(); freeIds.push_back(id);}
int buildFrom(int h){ // build chain starting at head h
  int id=newId(); Ch&c=ch[id]; c.s.clear(); c.O=c.P=c.Cin=0; c.G=c.Rk=0; c.lo=INT_MIN/2; c.hi=INT_MAX/2;
  for(int a=h,t=0;a>=0;a=suc[a],t++){
    c.s.push_back(a); cid[a]=id; idx[a]=t; c.Cin+=c.O*pin[a]; c.O+=o[a]; c.P+=pin[a];
    if(suc[a]>=0){c.G+=S[(size_t)a*n+suc[a]]; c.Rk+=R[(size_t)a*n+suc[a]];}
    c.lo=max(c.lo,lw[a]-t); c.hi=min(c.hi,rw[a]-t);
  }
  c.alive=true; sorted_.insert(lower_bound(sorted_.begin(),sorted_.end(),id,lessR),id); return id;}
// evaluation
double PW=1.0; // penalty per unit (log-score units scaled)
vector<int> startPos;
struct Ev{double f,obj; double pen; ll C; double G,Rk;};
int DEC=0; double GREF=0, RW=0; vector<int> ord_;
static inline double lw_(int a,int b){ if(a<0||b<0) return 0; return S[(size_t)a*n+b]/GREF-0.002*R[(size_t)a*n+b];}
void decode(){ ord_=sorted_; if(!DEC) return; int k=ord_.size();
  for(int pass=0;pass<DEC;pass++){ bool ch_=false;
    for(int i=0;i+1<k;i++){ int X=ord_[i],Y=ord_[i+1]; int pv=i>0?ch[ord_[i-1]].s.back():-1; int nx=i+2<k?ch[ord_[i+2]].s[0]:-1;
      int xh=ch[X].s[0],xt=ch[X].s.back(),yh=ch[Y].s[0],yt=ch[Y].s.back();
      double d=-(double)(ch[Y].O*ch[X].P-ch[X].O*ch[Y].P)/B + lw_(pv,yh)+lw_(yt,xh)+lw_(xt,nx)-lw_(pv,xh)-lw_(xt,yh)-lw_(yt,nx);
      if(d>1e-12){swap(ord_[i],ord_[i+1]); ch_=true;} }
    if(!ch_) break; } }
Ev evaluate(){
  decode();
  Ev e; ll C=Cconst, Opre=0; double G=0,Rk=0; double pen=0; int pos=1; int prevTail=-1;
  for(int id:ord_){Ch&c=ch[id]; C+=c.Cin+Opre*c.P; Opre+=c.O; G+=c.G; Rk+=c.Rk;
    if(prevTail>=0){int h=c.s[0]; G+=S[(size_t)prevTail*n+h]; Rk+=R[(size_t)prevTail*n+h];}
    prevTail=c.s.back(); startPos[id]=pos;
    if(pos<c.lo) pen+=c.lo-pos; if(pos>c.hi) pen+=pos-c.hi; pos+=c.s.size();}
  int pv=0; for(auto&ed:E){int a=ed.first,b=ed.second; int pa=startPos[cid[a]]+idx[a],pb=startPos[cid[b]]+idx[b]; if(pa>=pb) pv++;}
  pen+=pv*4; double cpen=C>B?(double)(C-B)/B*50:0;
  e.obj=log(Qs+G)-(double)C/B-0.002*Rk; e.pen=pen; e.f=e.obj-PW*pen*1e-3-cpen; e.C=C;e.G=G;e.Rk=Rk; return e;}
// moves via succ/pred edits with undo log
vector<array<int,3>> ulog; // agent, oldsuc, oldpre
vector<int> touched; vector<char> mark;
void setS(int a,int b){ // a->b (b may be -1), a may be -1
  if(a>=0){ulog.push_back({a,suc[a],pre[a]});} if(b>=0) ulog.push_back({b,suc[b],pre[b]});
  if(a>=0) suc[a]=b; if(b>=0) pre[b]=a;}
void cut(int a){int b=suc[a]; if(b<0) return; ulog.push_back({a,suc[a],pre[a]}); ulog.push_back({b,suc[b],pre[b]}); suc[a]=-1; pre[b]=-1;}
vector<int> killedIds,builtIds;
void rebuild(){ // rebuild chains of all agents in ulog
  killedIds.clear(); builtIds.clear();
  for(auto&u:ulog){int id=cid[u[0]]; if(id>=0&&ch[id].alive&&!mark[id+0]){}}
  // collect affected chain ids (old) and agents
  vector<int> ag; for(auto&u:ulog) ag.push_back(u[0]);
  for(int a:ag){int id=cid[a]; if(id>=0 && ch[id].alive){ // kill old chain, mark its agents
      for(int x:ch[id].s) cid[x]=-1; killChain(id); killedIds.push_back(id);} }
  // find heads among affected agents (all agents of killed chains have cid=-1)
  for(int a:ag){ if(cid[a]>=0) continue; int h=a; int guard=0; while(pre[h]>=0){h=pre[h]; if(++guard>n){fprintf(stderr,"cycle!\n");exit(1);}}
    builtIds.push_back(buildFrom(h)); }
}
bool cyc(int a,int b){ // would a->b create a cycle given current succ? (walk from b forward to see if reach a)
  for(int x=b;x>=0;x=suc[x]) if(x==a) return true; return false;}

int main(){
  T0=chrono::steady_clock::now();
  double limit=4.7; if(const char*s=getenv("ROUTE_SECONDS")) limit=atof(s);
  uint64_t seed=2291; if(const char*s=getenv("ROUTE_SEED")) seed=strtoull(s,0,10); rs^=seed*0x9E3779B97F4A7C15ULL; for(int i=0;i<10;i++)rnd();
  int K=getenv("CH_K")?atoi(getenv("CH_K")):24; double Tst=getenv("CH_T0")?atof(getenv("CH_T0")):3e-3, Ten=getenv("CH_T1")?atof(getenv("CH_T1")):3e-5;
  PW=getenv("CH_PW")?atof(getenv("CH_PW")):1.0; DEC=getenv("CH_DEC")?atoi(getenv("CH_DEC")):0;
  if(scanf("%d %lld %lld",&n,&L,&B)!=3) return 0;
  q.resize(n);o.resize(n);pin.resize(n);pout.resize(n); Qs=0;
  for(int i=0;i<n;i++){scanf("%lf %lld %lld %lld",&q[i],&o[i],&pin[i],&pout[i]); Qs+=q[i];}
  S.resize((size_t)n*n);R.resize((size_t)n*n);
  for(auto&x:S) scanf("%lf",&x); for(auto&x:R) scanf("%lf",&x);
  int m; scanf("%d",&m); E.resize(m); for(auto&e:E){scanf("%d %d",&e.first,&e.second); e.first--; e.second--;}
  lw.resize(n);rw.resize(n); for(int i=0;i<n;i++) scanf("%d %d",&lw[i],&rw[i]);
  ll sp=0; Cconst=0; for(int i=0;i<n;i++){sp+=pin[i]; Cconst+=pout[i]*o[i];} Cconst+=L*sp;
  double Gest=0; {vector<double> best(n,-1e18); for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) best[i]=max(best[i],S[(size_t)i*n+j]); for(int i=0;i<n;i++) Gest+=best[i]*0.75;}
  double rw_=0.002*(Qs+Gest); GREF=Qs+Gest;
  // forbidden links: b must precede a (edge b->a) makes a->b impossible
  set<pair<int,int>> forb; for(auto&e:E) forb.insert({e.second,e.first});
  outc.assign(n,{});inc.assign(n,{});
  for(int i=0;i<n;i++){vector<pair<double,int>> v; for(int j=0;j<n;j++) if(j!=i && !forb.count({i,j})) v.push_back({-(S[(size_t)i*n+j]-rw_*R[(size_t)i*n+j]),j});
    int k=min((int)v.size(),K); partial_sort(v.begin(),v.begin()+k,v.end()); for(int t=0;t<k;t++) outc[i].push_back(v[t].second);}
  for(int j=0;j<n;j++){vector<pair<double,int>> v; for(int i=0;i<n;i++) if(j!=i && !forb.count({i,j})) v.push_back({-(S[(size_t)i*n+j]-rw_*R[(size_t)i*n+j]),i});
    int k=min((int)v.size(),K); partial_sort(v.begin(),v.begin()+k,v.end()); for(int t=0;t<k;t++) inc[j].push_back(v[t].second);}
  cid.assign(n,-1); idx.assign(n,0); suc.assign(n,-1); pre.assign(n,-1); mark.assign(4*n+10,0);
  // init
  if(const char*f=getenv("CH_INIT")){ FILE*fp=fopen(f,"r"); vector<int> perm(n); for(int i=0;i<n;i++){fscanf(fp,"%d",&perm[i]); perm[i]--;} fclose(fp);
    // PAV decomposition
    vector<array<ll,3>> bl; // O,P,len
    for(int i=0;i<n;i++){int a=perm[i]; bl.push_back({o[a],pin[a],1});
      while(bl.size()>1){auto&x=bl[bl.size()-2];auto&y=bl.back(); if((__int128)x[0]*y[1]>(__int128)y[0]*x[1]){x[0]+=y[0];x[1]+=y[1];x[2]+=y[2];bl.pop_back();} else break;}}
    int p=0; for(auto&b:bl){for(int t=0;t+1<b[2];t++){suc[perm[p+t]]=perm[p+t+1]; pre[perm[p+t+1]]=perm[p+t];} p+=b[2];}
  }
  for(int a=0;a<n;a++) if(pre[a]<0) buildFrom(a);
  startPos.assign(2*n+10,0); startPos.resize(max((size_t)2*n+10,ch.size()+n));
  Ev cur=evaluate(); Ev best=cur; vector<int> bestOrd; bool bestFeas=false; double bestF=-1e18;
  auto snapshot=[&](){bestOrd.clear(); decode(); for(int id:ord_) for(int x:ch[id].s) bestOrd.push_back(x);};
  if(cur.pen==0 && cur.C<=B){bestFeas=true; bestF=cur.obj; snapshot();}
  ll it=0,acc=0; double T=Tst, tt=0; double tstart=el(); double dur=max(0.01,limit-tstart-0.03);
  while(true){
    if((it&127)==0){ tt=(el()-tstart)/dur; if(tt>=1) break; T=Tst*pow(Ten/Tst,tt);
      double opw=PW; if(cur.pen>0) PW*=1.02; else PW=max(0.2,PW*0.995); if(PW!=opw) cur=evaluate(); }
    it++; ulog.clear();
    int mv=rnd()%100;
    if(mv<40){ // out move: a->b
      int a=rnd()%n; int b=outc[a][rnd()%outc[a].size()]; if(suc[a]==b) continue;
      int a2=suc[a], p=pre[b];
      cut(a); if(p>=0) cut(p);
      if(cyc(a,b)){ for(int i=ulog.size()-1;i>=0;i--){suc[ulog[i][0]]=ulog[i][1];pre[ulog[i][0]]=ulog[i][2];} continue;}
      setS(a,b);
      if(a2>=0 && p>=0 && (rnd()&1) && p!=a && a2!=b && !cyc(p,a2) && !forb.count({p,a2})) setS(p,a2);
    } else if(mv<80){ // in move: a->b chosen from b's in-list
      int b=rnd()%n; int a=inc[b][rnd()%inc[b].size()]; if(suc[a]==b) continue;
      int a2=suc[a], p=pre[b];
      cut(a); if(p>=0) cut(p);
      if(cyc(a,b)){ for(int i=ulog.size()-1;i>=0;i--){suc[ulog[i][0]]=ulog[i][1];pre[ulog[i][0]]=ulog[i][2];} continue;}
      setS(a,b);
      if(a2>=0 && p>=0 && (rnd()&1) && p!=a && a2!=b && !cyc(p,a2) && !forb.count({p,a2})) setS(p,a2);
    } else if(mv<90){ // cut
      int a=rnd()%n; if(suc[a]<0) continue; cut(a);
    } else { // join tail->head of two chains sorted-adjacent or random: link chain end a to random head from its out list
      int a=rnd()%n; while(suc[a]>=0) a=suc[a]; // tail
      int b=outc[a][rnd()%outc[a].size()]; if(pre[b]>=0){ int p=pre[b]; cut(p);} if(cyc(a,b)){for(int i=ulog.size()-1;i>=0;i--){suc[ulog[i][0]]=ulog[i][1];pre[ulog[i][0]]=ulog[i][2];} continue;} setS(a,b);
    }
    // apply
    auto saveLog=ulog; rebuild(); if(startPos.size()<ch.size()) startPos.resize(ch.size()*2);
    Ev ne=evaluate(); double d=ne.f-cur.f;
    if(d>=0 || urand()<exp(d/T)){ cur=ne; acc++;
      if(ne.pen==0 && ne.C<=B && ne.obj>bestF){bestF=ne.obj; bestFeas=true; snapshot();}
    } else { // undo
      for(int i=saveLog.size()-1;i>=0;i--){suc[saveLog[i][0]]=saveLog[i][1];pre[saveLog[i][0]]=saveLog[i][2];}
      ulog=saveLog; rebuild();
    }
  }
  if(!bestFeas){snapshot();}
  double U=Qs+100.0*(n-1);
  fprintf(stderr,"CH it=%lld acc=%lld chains=%zu feas=%d best=%.5f curpen=%.1f bestpts=%.4f\n",it,acc,sorted_.size(),(int)bestFeas,bestF,cur.pen, bestFeas?100*exp(bestF)/U:0);
  for(int i=0;i<n;i++) printf("%d%c",bestOrd[i]+1,i+1<n?' ':'\n');
}

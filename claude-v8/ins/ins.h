// ins.h: insertion construction with exact pairwise token-cost deltas and an exact window/precedence feasibility check on partial routes.
// Partial route = relative order of placed agents (chain). Feasibility of completing it: combined DAG (original edges + chain edges),
// propagate windows (lo forward, hi backward), then EDF on unit jobs (release lo, deadline hi). Unit jobs + single machine + precedence-
// consistent windows => EDF is exact and respects all edges.
struct InsIn{int n;long long L,B;double Q;const long long*o,*pin,*pout;const double*S,*R;const std::vector<std::vector<int>>*in,*out;const int*l,*r;};
struct InsStat{int bans=0,checks=0,fails=0;};
struct InsCtx{
 const InsIn&I;int n;std::vector<int> topo0;std::vector<int> lo,hi,indeg,q,cnt;std::vector<std::vector<int>> byLo;std::vector<int> heap;
 std::vector<std::vector<int>> IN,OUT;int added=0;
 InsCtx(const InsIn&I_):I(I_),n(I_.n),lo(n),hi(n),indeg(n),q(n),cnt(n),byLo(n),IN(*I_.in),OUT(*I_.out){}
 void addEdge(int a,int b){OUT[a].push_back(b);IN[b].push_back(a);added++;}
 bool checkWith(const std::vector<int>&rt,const std::vector<int>&pos,int a,int b){OUT[a].push_back(b);IN[b].push_back(a);bool ok=check(rt,pos);OUT[a].pop_back();IN[b].pop_back();return ok;}
 // rt = chain; pos[u] = index in chain or -1. returns feasibility; fills lo/hi.
 bool check(const std::vector<int>&rt,const std::vector<int>&pos){
    for(int u=0;u<n;u++){indeg[u]=(int)IN[u].size();lo[u]=I.l[u];hi[u]=I.r[u];}
  for(size_t j=1;j<rt.size();j++)indeg[rt[j]]++;
  int qh=0,qt=0;for(int u=0;u<n;u++)if(!indeg[u])q[qt++]=u;
  while(qh<qt){int u=q[qh++];
   for(int v:OUT[u]){if(lo[v]<lo[u]+1)lo[v]=lo[u]+1;if(!--indeg[v])q[qt++]=v;}
   int j=pos[u];if(j>=0&&j+1<(int)rt.size()){int v=rt[j+1];if(lo[v]<lo[u]+1)lo[v]=lo[u]+1;if(!--indeg[v])q[qt++]=v;}}
  if(qt<n)return false; // cycle (should not happen)
  for(int t=n-1;t>=0;t--){int u=q[t];
   for(int v:OUT[u])if(hi[u]>hi[v]-1)hi[u]=hi[v]-1;
   int j=pos[u];if(j>=0&&j+1<(int)rt.size()){int v=rt[j+1];if(hi[u]>hi[v]-1)hi[u]=hi[v]-1;}
   if(lo[u]>hi[u])return false;}
  for(int t=0;t<n;t++)byLo[t].clear();
  for(int u=0;u<n;u++){if(lo[u]<0||lo[u]>=n)return false;byLo[lo[u]].push_back(u);}
  heap.clear();auto cmp=[&](int a,int b){return hi[a]>hi[b];};
  for(int t=0;t<n;t++){for(int u:byLo[t]){heap.push_back(u);std::push_heap(heap.begin(),heap.end(),cmp);}
   if(heap.empty())return false;std::pop_heap(heap.begin(),heap.end(),cmp);int u=heap.back();heap.pop_back();if(hi[u]<t)return false;}
  return true;
 }
};
// mode: 0 regret-2, 1 regret-3, 2 window-width order, 3 Smith order, 4 cheapest (max best value), 5 random order
static std::vector<int> insBuild(const InsIn&I,int mode,double lam,double Gest,uint64_t seed,double noise,InsStat*st){
 const int n=I.n;std::vector<double> W((size_t)n*n),WT((size_t)n*n);const double wG=1.0/std::max(1.0,I.Q+Gest);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++){double w=wG*I.S[(size_t)a*n+b]-.002*I.R[(size_t)a*n+b];W[(size_t)a*n+b]=w;WT[(size_t)b*n+a]=w;}
 uint64_t rs=seed*0x9E3779B97F4A7C15ULL+12345;auto rnd=[&](){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return (double)(rs>>11)*(1.0/9007199254740992.0);};
 std::vector<double> nz((size_t)n*n,0.0);if(noise>0)for(auto&x:nz)x=noise*wG*100*(rnd()-.5);
 InsCtx C(I);std::vector<int> rt;rt.reserve(n);std::vector<int> pos(n,-1);
 if(!C.check(rt,pos))return {};
 std::vector<int> order;if(mode>=2&&mode!=4){order.resize(n);std::iota(order.begin(),order.end(),0);
  if(mode==2)std::sort(order.begin(),order.end(),[&](int a,int b){int wa=I.r[a]-I.l[a],wb=I.r[b]-I.l[b];if(wa!=wb)return wa<wb;__int128 x=(__int128)I.o[a]*I.pin[b],y=(__int128)I.o[b]*I.pin[a];return x<y;});
  else if(mode==3)std::sort(order.begin(),order.end(),[&](int a,int b){__int128 x=(__int128)I.o[a]*I.pin[b],y=(__int128)I.o[b]*I.pin[a];return x!=y?x<y:a<b;});
  else for(int i=n-1;i>0;i--){int j=(int)(rnd()*(i+1));if(j>i)j=i;std::swap(order[i],order[j]);}
 }
 std::vector<long long> PO(n+1),PP(n+1);std::vector<double> WL(n+1);std::vector<char> placed(n,0);
 std::vector<std::pair<int,int>> banned;
 const double cB=lam/(double)I.B;long long Ptot=0;
 std::vector<int> gLo(n),gHi(n);
 int fixedPtr=0,lastX=-1;std::vector<double> KK(n),KV(n);std::vector<int> KG(n,-1);
 for(int k=0;k<n;k++){
  // per-step arrays
  PO[0]=PP[0]=0;for(int g=0;g<k;g++){PO[g+1]=PO[g]+I.o[rt[g]];PP[g+1]=PP[g]+I.pin[rt[g]];}
  for(int g=0;g<=k;g++){int a=g>0?rt[g-1]:-1,b=g<k?rt[g]:-1;WL[g]=(a>=0&&b>=0)?W[(size_t)a*n+b]:0.0;}
  banned.clear();
  for(int attempt=0;;attempt++){
   auto gapRange=[&](int x,int&g0,int&g1){g0=0;g1=k;for(int u:C.IN[x])if(pos[u]>=0)g0=std::max(g0,pos[u]+1);for(int v:C.OUT[x])if(pos[v]>=0)g1=std::min(g1,pos[v]);};
   auto okGap=[&](int x,int g){int lf=std::max(C.lo[x],g),hf=std::min(C.hi[x],g+(n-k-1));if(g>0)lf=std::max(lf,C.lo[rt[g-1]]+1);if(g<k)hf=std::min(hf,C.hi[rt[g]]-1);if(lf>hf)return false;
    for(auto&bp:banned)if(bp.first==x&&bp.second==g)return false;return true;};
   auto val=[&](int x,int g){int a=g>0?rt[g-1]:-1,b=g<k?rt[g]:-1;double v=-WL[g];if(a>=0)v+=WT[(size_t)x*n+a]+nz[(size_t)a*n+x];if(b>=0)v+=W[(size_t)x*n+b]+nz[(size_t)x*n+b];
    v-=cB*((double)I.pin[x]*(double)PO[g]+(double)I.o[x]*(double)(Ptot-PP[g]));return v;};
   int bx=-1,bg=-1;
   if(mode>=2&&mode!=4){
    // fixed order: next unplaced in order (skip none); if its best gap fails repeatedly, fall through to any agent
    while(fixedPtr<n&&placed[order[fixedPtr]])fixedPtr++;
    for(int t=fixedPtr;t<n&&bx<0;t++){int x=order[t];if(placed[x])continue;int g0,g1;gapRange(x,g0,g1);double bv=-1e300;
     for(int g=g0;g<=g1;g++)if(okGap(x,g)){double v=val(x,g);if(v>bv){bv=v;bg=g;}}
     if(bg>=0)bx=x;}
   }else{
    auto stats=[&](int x){int g0,g1;gapRange(x,g0,g1);double v1=-1e300,v2=-1e300,v3=-1e300;int gb=-1,cntg=0;
     for(int g=g0;g<=g1;g++){if(!okGap(x,g))continue;cntg++;double v=val(x,g);if(v>v1){v3=v2;v2=v1;v1=v;gb=g;}else if(v>v2){v3=v2;v2=v;}else if(v>v3)v3=v;}
     KG[x]=gb;KV[x]=v1;if(gb<0){KK[x]=-1e300;return;}
     KK[x]=(mode==4)?v1:(cntg==1)?1e100:(mode==0)?v1-v2:(v1-v2)+(cntg>=3?(v1-v3):(v1-v2));};
    if(attempt==0){for(int x=0;x<n;x++)if(!placed[x])stats(x);}else stats(lastX);
    double bestKey=-1e300,bestV=-1e300;
    for(int x=0;x<n;x++){if(placed[x]||KG[x]<0)continue;if(KK[x]>bestKey||(KK[x]==bestKey&&KV[x]>bestV)){bestKey=KK[x];bestV=KV[x];bx=x;bg=KG[x];}}
   }
   if(bx<0){ // nothing passes filter: exhaustive search for any feasible insertion
    for(int x=0;x<n&&bx<0;x++){if(placed[x])continue;int g0,g1;gapRange(x,g0,g1);for(int g=g0;g<=g1;g++){bool bn=false;for(auto&bp:banned)if(bp.first==x&&bp.second==g)bn=true;if(bn)continue;
      rt.insert(rt.begin()+g,x);for(int j=g;j<(int)rt.size();j++)pos[rt[j]]=j;if(st)st->checks++;bool ok=C.check(rt,pos);rt.erase(rt.begin()+g);pos[x]=-1;for(int j=g;j<(int)rt.size();j++)pos[rt[j]]=j;
      if(ok){bx=x;bg=g;break;}}}
    if(bx<0)return {};
   }
   rt.insert(rt.begin()+bg,bx);for(int j=bg;j<(int)rt.size();j++)pos[rt[j]]=j;if(st)st->checks++;
   if(C.check(rt,pos)){placed[bx]=1;Ptot+=I.pin[bx];break;}
   if(st)st->fails++;lastX=bx;
   rt.erase(rt.begin()+bg);pos[bx]=-1;for(int j=bg;j<(int)rt.size();j++)pos[rt[j]]=j;
   {bool learned=false;
    if(bg<k){if(!C.checkWith(rt,pos,bx,rt[bg])){C.addEdge(rt[bg],bx);learned=true;}}
    if(bg>0){if(!C.checkWith(rt,pos,rt[bg-1],bx)){C.addEdge(bx,rt[bg-1]);learned=true;}}
    if(!learned){banned.push_back({bx,bg});if(st)st->bans++;}}
   C.check(rt,pos); // restore lo/hi of current state (with learned edges)
   if(attempt>4*n)return {};
  }
 }
 return rt;
}

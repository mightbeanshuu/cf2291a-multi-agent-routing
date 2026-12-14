// bsa: block(chain)-space annealer / polisher.  usage: bsa INSTANCE [ORDER] > OUT
// ORDER given: polish it.  ORDER absent: start from a feasible EDF/Smith order (from-scratch mode).
// State = permutation; blocks = maximal runs of links whose value w = S - kappa*R is >= tau (tau = quantile BSA_Q of the start links).
// Moves (all exact: cost by prefix sums, G/E by the 3 broken + 3 new links, hard windows/precedence/budget):
//  0 block relocate, target after a top-K predecessor of the head      (merge head side)
//  1 block relocate, target before a top-K successor of the tail       (merge tail side)
//  2 block relocate to the best gap within +-D (composite-ratio reinsertion; gaps = weak links)
//  3 compound merge: at a weak link y|z, bring the block part starting at a strong successor v of y behind y,
//    then move the merged block to its best gap; accepted on the total delta
// env: BSA_SEC (1.0) BSA_Q (.2) BSA_K (6) BSA_T0 / BSA_T1 (temperature in S-points, 2 / .05) BSA_D (60) BSA_X (max extra blocks, 1)
//      BSA_MIX "a,b,c,d" weights of move types (3,3,2,2) BSA_SEED
#include <bits/stdc++.h>
using namespace std;typedef long long ll;
static int n;static ll L,B;static double Q;static vector<ll> o,pin,pout;static vector<float> S,R;static vector<vector<int>> outE,inE;static vector<int> l,r;
static vector<int> p,pos;static vector<ll> PO,PP;static double G,E;static ll C;static float KAP;static vector<float> W;
static inline float s_(int a,int b){return (a<0||b<0)?0.f:S[(size_t)a*n+b];}
static inline float r_(int a,int b){return (a<0||b<0)?0.f:R[(size_t)a*n+b];}
static inline float w_(int a,int b){return (a<0||b<0)?0.f:W[(size_t)a*n+b];}
static inline int at(int k){return (k<0||k>=n)?-1:p[k];}
static void rebuild(){G=E=0;C=0;ll T=L;PO[0]=PP[0]=0;for(int k=0;k<n;k++){int u=p[k];pos[u]=k;PO[k+1]=PO[k]+o[u];PP[k+1]=PP[k]+pin[u];C+=pin[u]*T+pout[u]*o[u];T+=o[u];if(k){G+=s_(p[k-1],u);E+=r_(p[k-1],u);}}}
static void refresh(int a,int b){for(int k=a;k<b;k++){int u=p[k];pos[u]=k;PO[k+1]=PO[k]+o[u];PP[k+1]=PP[k]+pin[u];}}
static inline double fobj(double g,double e,ll c){return log(max(1e-100,Q+g))-double(c)/double(B)-.002*e;}
static double score(){if(C>B)return 0;double U=Q+100.0*(n-1);return 100*(U>0?(Q+G)/U:1.)*exp(-double(C)/B-.002*E);}
struct D{double g,e;ll c;};
// relocate segment [i..j] to gap g (g<i or g>j+1)
static inline D rel(int i,int j,int g){D d;ll OX=PO[j+1]-PO[i],PX=PP[j+1]-PP[i];int h=p[i],t=p[j];
 if(g>j+1){int a=at(i-1),m1=p[j+1],mL=p[g-1],z=at(g);ll OM=PO[g]-PO[j+1],PM=PP[g]-PP[j+1];
  d.g=-s_(a,h)-s_(t,m1)-s_(mL,z)+s_(a,m1)+s_(mL,h)+s_(t,z);d.e=-r_(a,h)-r_(t,m1)-r_(mL,z)+r_(a,m1)+r_(mL,h)+r_(t,z);d.c=OM*PX-OX*PM;}
 else{int a=at(g-1),m1=p[g],mL=p[i-1],z=at(j+1);ll OM=PO[i]-PO[g],PM=PP[i]-PP[g];
  d.g=-s_(a,m1)-s_(mL,h)-s_(t,z)+s_(a,h)+s_(t,m1)+s_(mL,z);d.e=-r_(a,m1)-r_(mL,h)-r_(t,z)+r_(a,h)+r_(t,m1)+r_(mL,z);d.c=OX*PM-OM*PX;}
 return d;}
static bool freeAll=true;
static bool feas(int i,int j,int g){if(freeAll)return true;int lx=j-i+1;
 if(g>j+1){int lm=g-1-j;for(int k=i;k<=j;k++){int x=p[k];if(k+lm>r[x])return false;for(int s:outE[x])if(pos[s]>j&&pos[s]<g)return false;}
  for(int k=j+1;k<g;k++)if(k-lx<l[p[k]])return false;}
 else{int lm=i-g;for(int k=i;k<=j;k++){int x=p[k];if(k-lm<l[x])return false;for(int s:inE[x])if(pos[s]>=g&&pos[s]<i)return false;}
  for(int k=g;k<i;k++)if(k+lx>r[p[k]])return false;}
 return true;}
// apply; returns the new (i',j') of the moved segment
static pair<int,int> apply(int i,int j,int g,D d){int lx=j-i+1;pair<int,int> res;
 if(g>j+1){rotate(p.begin()+i,p.begin()+j+1,p.begin()+g);refresh(i,g);res={g-lx,g-1};}
 else{rotate(p.begin()+g,p.begin()+i,p.begin()+j+1);refresh(g,j+1);res={g,g+lx-1};}
 G+=d.g;E+=d.e;C+=d.c;return res;}
static float tau;static int tkMode=0;static vector<unsigned char> isTop;static inline bool weak(int k){return k<0||k>=n-1||(tkMode?!isTop[(size_t)p[k]*n+p[k+1]]:w_(p[k],p[k+1])<tau);} // link k -> k+1
static uint64_t rs=88172645463325252ULL;static inline uint64_t rnd(){rs^=rs<<7;rs^=rs>>9;return rs;}
static inline int rb(int m){return int((rnd()>>11)%uint64_t(m));}
static inline double unif(){return double(rnd()>>11)*(1.0/9007199254740992.0);}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");if(!f)return 1;if(fscanf(f,"%d %lld %lld",&n,&L,&B)!=3)return 1;
 o.resize(n);pin.resize(n);pout.resize(n);Q=0;for(int i=0;i<n;i++){double q;fscanf(f,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)fscanf(f,"%f",&x);for(auto&x:R)fscanf(f,"%f",&x);
 int m;fscanf(f,"%d",&m);outE.assign(n,{});inE.assign(n,{});for(int k=0,u,v;k<m;k++){fscanf(f,"%d %d",&u,&v);u--;v--;outE[u].push_back(v);inE[v].push_back(u);}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 freeAll=m==0;for(int i=0;i<n;i++)freeAll&=l[i]==0&&r[i]==n-1;
 p.resize(n);pos.resize(n);PO.resize(n+1);PP.resize(n+1);
 auto t0=chrono::steady_clock::now();auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 auto ev=[](const char*k,double d){const char*s=getenv(k);return s?atof(s):d;};
 double SEC=ev("BSA_SEC",1.0),QQ=ev("BSA_Q",.2),T0=ev("BSA_T0",2),T1=ev("BSA_T1",.05);int K=(int)ev("BSA_K",6),DD=(int)ev("BSA_D",60),XB=(int)ev("BSA_X",1);
 rs^=(uint64_t)ev("BSA_SEED",1)*0x9E3779B97F4A7C15ULL;for(int i=0;i<10;i++)rnd();
 double mix[4]={3,3,2,2};if(const char*s=getenv("BSA_MIX"))sscanf(s,"%lf,%lf,%lf,%lf",mix,mix+1,mix+2,mix+3);double ms=mix[0]+mix[1]+mix[2]+mix[3];
 if(argc>2){FILE*g=fopen(argv[2],"r");for(int i=0;i<n;i++){fscanf(g,"%d",&p[i]);p[i]--;}fclose(g);}
 else{ // EDF with Smith tie-break (feasible for windows+precedence in practice)
  vector<int> lt=l,rt=r,deg(n),top;for(int i=0;i<n;i++){deg[i]=inE[i].size();if(!deg[i])top.push_back(i);}
  for(int t=0;t<n;t++)for(int v:outE[top[t]])if(!--deg[v])top.push_back(v);
  for(int u:top)for(int v:outE[u])lt[v]=max(lt[v],lt[u]+1);for(int t=n-1;t>=0;t--)for(int v:outE[top[t]])rt[top[t]]=min(rt[top[t]],rt[v]-1);
  vector<bool> used(n);for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&lt[u]<=t&&(a<0||rt[u]<rt[a]||(rt[u]==rt[a]&&o[u]*pin[a]<o[a]*pin[u])))a=u;used[a]=true;p[t]=a;}
 }
 rebuild();
 // Smith minimum cost (diagnostic)
 ll Csm=0;{vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return o[a]*pin[b]<o[b]*pin[a];});ll T=L;for(int u:sm){Csm+=pin[u]*T+pout[u]*o[u];T+=o[u];}}
 double sc0=score();
 KAP=float(.002*(Q+G));W.resize((size_t)n*n);for(size_t k=0;k<W.size();k++)W[k]=S[k]-KAP*R[k];
 // candidate lists
 vector<vector<int>> succ(n),pred(n);for(int a=0;a<n;a++){vector<int> c;for(int b=0;b<n;b++)if(b!=a)c.push_back(b);
  partial_sort(c.begin(),c.begin()+min(K,n-1),c.end(),[&](int x,int y){return w_(a,x)>w_(a,y);});c.resize(min(K,n-1));succ[a]=c;
  vector<int> d;for(int b=0;b<n;b++)if(b!=a)d.push_back(b);partial_sort(d.begin(),d.begin()+min(K,n-1),d.end(),[&](int x,int y){return w_(x,a)>w_(y,a);});d.resize(min(K,n-1));pred[a]=d;}
 // link stats / tau
 vector<float> lv;for(int k=0;k+1<n;k++)lv.push_back(w_(p[k],p[k+1]));vector<float> sl=lv;sort(sl.begin(),sl.end());
 tau=sl.empty()?0:sl[min((int)sl.size()-1,(int)(QQ*sl.size()))];if(getenv("BSA_TAU"))tau=ev("BSA_TAU",0);
 tkMode=(int)ev("BSA_TOPB",0);if(tkMode){isTop.assign((size_t)n*n,0);for(int a=0;a<n;a++)for(int t=0;t<min(tkMode,(int)succ[a].size());t++){isTop[(size_t)a*n+succ[a][t]]=1;isTop[(size_t)pred[a][t]*n+a]=1;}}
 int top1=0,topK=0;for(int k=0;k+1<n;k++){int a=p[k],b=p[k+1];if(succ[a][0]==b)top1++;for(int c:succ[a])if(c==b){topK++;break;}}
 int nblk=1;for(int k=0;k+1<n;k++)if(weak(k))nblk++;
 fprintf(stderr,"n=%d m=%d free=%d start=%.4f C/B=%.4f regret/B=%.4f meanS=%.2f meanR=%.3f top1=%.3f top%d=%.3f tau=%.1f blocks=%d w-quantiles(5,20,50)=%.1f %.1f %.1f\n",
  n,m,(int)freeAll,sc0,double(C)/B,double(C-Csm)/B,G/max(1,n-1),E/max(1,n-1),top1/double(max(1,n-1)),K,topK/double(max(1,n-1)),tau,nblk,
  sl.empty()?0:sl[sl.size()*5/100],sl.empty()?0:sl[sl.size()*20/100],sl.empty()?0:sl[sl.size()/2]);
 vector<int> best=p;double bestSc=C<=B?sc0:-1;
 ll tr[4]={0,0,0,0},ac[4]={0,0,0,0},fe[4]={0,0,0,0},imp=0;
 double cur=fobj(G,E,C);double temp=T0/(Q+G);
 auto blockOf=[&](int k,int&bi,int&bj){bi=k;bj=k;while(bi>0&&!weak(bi-1))bi--;while(bj<n-1&&!weak(bj))bj++;};
 auto dObj=[&](D d){return fobj(G+d.g,E+d.e,C+d.c)-cur;};
 // best gap for segment [i..j] within +-DD among weak gaps; returns gap or -1, and delta
 auto bestGap=[&](int i,int j,double&bd,D&bdd){int g0=max(0,i-DD),g1=min(n,j+1+DD);int bg=-1;bd=-1e300;
  for(int g=g0;g<=g1;g++){if(g>=i&&g<=j+1)continue;if(!weak(g-1))continue;D d=rel(i,j,g);if(C+d.c>B)continue;double v=dObj(d);if(v>bd){if(!feas(i,j,g))continue;bd=v;bg=g;bdd=d;}}
  return bg;};
 ll hist[6]={0,0,0,0,0,0};double dl[3]={0,0,0},dc[3]={0,0,0};ll nd[3]={0,0,0};ll it=0;double tEnd=SEC;double now=0;
 while(true){
  if((it&255)==0){now=el();if(now>tEnd)break;double fr=now/tEnd;temp=T0*pow(T1/T0,fr)/(Q+G);}
  it++;
  double x=unif()*ms;int mv=x<mix[0]?0:x<mix[0]+mix[1]?1:x<mix[0]+mix[1]+mix[2]?2:3;tr[mv]++;
  if(mv<3){
   int k=rb(n),i,j;blockOf(k,i,j);int ex=XB?rb(XB+1):0;for(int e=0;e<ex;e++){if(rb(2)&&j<n-1){int a,b;blockOf(j+1,a,b);j=b;}else if(i>0){int a,b;blockOf(i-1,a,b);i=a;}}
   if(j-i+1>=n-1)continue;
   int g;D d;double dv;
   if(mv==0){int u=pred[p[i]][rb(K)];g=pos[u]+1;if(g>=i&&g<=j+1)continue;d=rel(i,j,g);if(C+d.c>B)continue;dv=dObj(d);}
   else if(mv==1){int v=succ[p[j]][rb(K)];g=pos[v];if(g>=i&&g<=j+1)continue;d=rel(i,j,g);if(C+d.c>B)continue;dv=dObj(d);}
   else{g=bestGap(i,j,dv,d);if(g<0)continue;}
   {double sp=dv*(Q+G);dl[mv]+=d.g-.002*(Q+G)*d.e;dc[mv]+=double(d.c)/B*(Q+G);nd[mv]++;hist[sp< -100?0:sp< -30?1:sp< -10?2:sp< -3?3:sp<0?4:5]++;}
   if(dv>=0||unif()<exp(dv/temp)){if(mv<2&&!feas(i,j,g))continue;fe[mv]++;apply(i,j,g,d);cur+=dv;ac[mv]++;
    if(C<=B){double sc=score();if(sc>bestSc+1e-12){bestSc=sc;best=p;imp++;}}}
  }else{
   // compound merge at a weak link c: y=p[c]
   int c=rb(n-1);while(c<n-1&&!weak(c))c++;if(c>=n-1)continue;int y=p[c];int v=succ[y][rb(K)];int pv=pos[v];if(pv==c+1)continue;
   int bi,bj;blockOf(pv,bi,bj);int i=pv,j=bj;if(c>=i&&c<=j)continue; // segment = v .. end of v's block
   if(j-i+1>=n-1)continue;int g=c+1;D d1=rel(i,j,g);if(C+d1.c>B)continue;if(!feas(i,j,g))continue;
   double dv1=dObj(d1);auto ij=apply(i,j,g,d1);double save=cur;cur+=dv1;
   // merged block: block of y now
   int mi,mj;blockOf(pos[y],mi,mj);double dv2=0;D d2{0,0,0};int g2=-1;
   if(mj-mi+1<n-1){double bd;D bdd;g2=bestGap(mi,mj,bd,bdd);if(g2>=0&&bd>0){dv2=bd;d2=bdd;}else g2=-1;}
   double tot=dv1+dv2;
   if(tot>=0||unif()<exp(tot/temp)){if(g2>=0){apply(mi,mj,g2,d2);cur+=dv2;}ac[3]++;fe[3]++;
    if(C<=B){double sc=score();if(sc>bestSc+1e-12){bestSc=sc;best=p;imp++;}}}
   else{ // undo first move: segment now at ij, move it back to its old gap
    int ni=ij.first,nj=ij.second;int back=(g>j+1)?i:j+1; // old position
    // after the move the segment sits at [ni..nj]; to restore, relocate it to gap: if it moved backward (g<i) restore gap = old j+1 (in new coordinates)
    if(g<i){D u=rel(ni,nj,j+1);apply(ni,nj,j+1,u);}else{D u=rel(ni,nj,i);apply(ni,nj,i,u);}
    (void)back;cur=save;
   }
  }
 }
 for(int q=0;q<3;q++)fprintf(stderr,"move%d mean link delta %.1f S-pts, mean cost delta %.1f S-pts\n",q,dl[q]/max(1LL,nd[q]),dc[q]/max(1LL,nd[q]));
 fprintf(stderr,"dv hist (S-pts) <-100 %lld, -100..-30 %lld, -30..-10 %lld, -10..-3 %lld, -3..0 %lld, >=0 %lld\n",hist[0],hist[1],hist[2],hist[3],hist[4],hist[5]);
 p=best;rebuild();
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
 fprintf(stderr,"end=%.4f gain=%.4f%% it=%lld imp=%lld tried/acc: reloP %lld/%lld reloS %lld/%lld gap %lld/%lld merge %lld/%lld\n",score(),100*(score()/sc0-1),it,imp,tr[0],ac[0],tr[1],ac[1],tr[2],ac[2],tr[3],ac[3]);
}

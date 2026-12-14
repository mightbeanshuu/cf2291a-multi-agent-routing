// cmsa.cpp: CMSA / union-graph recombination kill test.
// usage: cmsa INSTANCE ORDER1 ORDER2 ... > OUT     (orders 1-based)
// env: CM_FORCE (.8; consensus share for contraction, >1 = off), CM_W (20000; restricted beam width, 0 = skip),
//      CM_LAMS ("1"), CM_BS (0 = off, else BS-DP window k), CM_BSCAP (3000000 states per layer), CM_BSIT (2), CM_REF (-1 = best input)
#include <cstdio>
#include <string>
#include <cstdlib>
#include <ctime>
#include <unordered_map>
#define FBX 1
#include "fb2.h"
using namespace std;
typedef long long ll;
static int n;static ll L0,B;static double Q;static vector<ll> o,pin,pout;static vector<double> S,R;static vector<vector<int>> in_,out_;static vector<int> l,r;
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
struct Ev{ll c;double g,e;bool ok;};
static Ev evalo(const vector<int>&p){Ev z{0,0,0,false};if((int)p.size()!=n)return z;vector<int> ps(n,-1);for(int k=0;k<n;k++){if(p[k]<0||p[k]>=n||ps[p[k]]>=0)return z;ps[p[k]]=k;}
 for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])return z;for(int v:out_[u])if(ps[u]>=ps[v])return z;}
 ll tok=L0;for(int k=0;k<n;k++){int u=p[k];z.c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){z.g+=S[(size_t)p[k-1]*n+u];z.e+=R[(size_t)p[k-1]*n+u];}}z.ok=z.c<=B;return z;}
static double scoreo(const vector<int>&p){Ev z=evalo(p);if(!z.ok)return 0;double U=Q+100.*(n-1);return 100*(Q+z.g)/U*exp(-(double)z.c/B-.002*z.e);}
// Balas-Simonetti DP around ref, restricted to allowed links (adj[a*n+b]; start set adjS), linearised objective alpha*S-.002R-lam*cost/B
static vector<int> bsdp(const vector<int>&ref,int k,const vector<char>&adj,const vector<char>&adjS,const vector<int>&forcedSucc,double alpha,double lam,size_t cap,long long&maxLayer,bool&capped){
 vector<int> idx(n);for(int i=0;i<n;i++)idx[ref[i]]=i;
 vector<ll> preO(n+1,0);for(int i=0;i<n;i++)preO[i+1]=preO[i]+o[ref[i]];
 vector<int> sufR(n+2,1<<30);for(int i=n-1;i>=0;i--)sufR[i]=min(sufR[i+1],r[ref[i]]);
 vector<vector<int>> pidx(n);for(int v=0;v<n;v++)for(int u:in_[v])pidx[v].push_back(idx[u]);
 vector<int> forcedPred(n,-1);for(int a=0;a<n;a++)if(forcedSucc[a]>=0)forcedPred[forcedSucc[a]]=a;
 struct Stt{int f;uint32_t mask;int last;double val;int par;};
 vector<Stt> cur;cur.push_back({0,0,-1,0.,-1});maxLayer=1;capped=false;vector<vector<pair<short,int>>> hist(n+1);
 for(int t=0;t<n;t++){
  unordered_map<uint64_t,int> H;H.reserve(cur.size()*3+16);vector<Stt> nx;
  for(int si=0;si<(int)cur.size();si++){const Stt s=cur[si];
   ll T=L0+preO[s.f];for(int i=1;i<k&&s.f+i<n;i++)if(s.mask>>(i-1)&1)T+=o[ref[s.f+i]];
   for(int i=0;i<k&&s.f+i<n;i++){if(i>0&&(s.mask>>(i-1)&1))continue;const int j=s.f+i,a=ref[j];
    if(t<l[a]||t>r[a])continue;
    if(s.last>=0){if(!adj[(size_t)s.last*n+a])continue;if(forcedSucc[s.last]>=0&&forcedSucc[s.last]!=a)continue;}else if(!adjS[a])continue;
    if(forcedPred[a]>=0&&forcedPred[a]!=s.last)continue;
    bool ok=true;for(int pj:pidx[a]){if(pj<s.f)continue;if(pj>=s.f+k||pj==s.f){ok=false;break;}if(!(s.mask>>(pj-s.f-1)&1)){ok=false;break;}}if(!ok)continue;
    int nf=s.f;uint32_t nm=s.mask;if(i==0){nf++;while(nf<n&&(nm&1)){nm>>=1;nf++;}nm>>=1;}else nm|=1u<<(i-1);
    if(sufR[min(n,nf+k)]<t+1)ok=false;
    if(ok&&nf<n&&r[ref[nf]]<t+1)ok=false;
    for(int q=1;ok&&q<k&&nf+q<n;q++)if(!(nm>>(q-1)&1)&&r[ref[nf+q]]<t+1)ok=false;
    if(!ok)continue;
    double v=s.val-lam*(double)(pin[a]*T+pout[a]*o[a])/(double)B;if(s.last>=0)v+=alpha*S[(size_t)s.last*n+a]-.002*R[(size_t)s.last*n+a];
    uint64_t key=(uint64_t)nf|((uint64_t)nm<<9)|((uint64_t)a<<40);
    auto it=H.find(key);if(it==H.end()){H.emplace(key,(int)nx.size());nx.push_back({nf,nm,a,v,si});}else if(v>nx[it->second].val){nx[it->second].val=v;nx[it->second].par=si;}
   }}
  if(nx.size()>cap){capped=true;vector<int> id(nx.size());iota(id.begin(),id.end(),0);nth_element(id.begin(),id.begin()+cap,id.end(),[&](int a,int b){return nx[a].val>nx[b].val;});id.resize(cap);vector<Stt> z;z.reserve(cap);for(int i:id)z.push_back(nx[i]);nx.swap(z);}
  maxLayer=max(maxLayer,(long long)nx.size());
  if(nx.empty())return {};
  hist[t+1].resize(nx.size());for(size_t i=0;i<nx.size();i++)hist[t+1][i]={(short)nx[i].last,nx[i].par};
  cur.swap(nx);
 }
 int bi=0;for(int i=1;i<(int)cur.size();i++)if(cur[i].val>cur[bi].val)bi=i;
 vector<int> res(n);int x=bi;for(int t=n;t>=1;t--){res[t-1]=hist[t][x].first;x=hist[t][x].second;}
 return res;
}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");auto num=[&]()->double{double x;if(fscanf(f,"%lf",&x)!=1)return 0;return x;};
 n=(int)num();L0=(ll)num();B=(ll)num();o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){Q+=num();o[i]=(ll)num();pin[i]=(ll)num();pout[i]=(ll)num();}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)x=num();for(auto&x:R)x=num();
 int m=(int)num();in_.assign(n,{});out_.assign(n,{});for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;out_[u].push_back(v);in_[v].push_back(u);}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}fclose(f);
 {vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in_[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out_[top[t]])if(!--deg[v])top.push_back(v);
  for(int u:top)for(int v:out_[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out_[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);}
 vector<vector<int>> ords;vector<double> sc;
 for(int i=2;i<argc;i++){FILE*af=fopen(argv[i],"r");if(!af)continue;vector<int> od(n);bool ok=true;for(int k=0;k<n;k++){if(fscanf(af,"%d",&od[k])!=1){ok=false;break;}od[k]--;}fclose(af);if(!ok)continue;double s=scoreo(od);if(s<=0)continue;ords.push_back(od);sc.push_back(s);}
 int K=ords.size();if(!K){fprintf(stderr,"no orders\n");return 1;}
 int bi=max_element(sc.begin(),sc.end())-sc.begin();double bestIn=sc[bi];
 // union graph and consensus
 vector<int> cnt((size_t)n*n,0),cntS(n,0);for(auto&od:ords){cntS[od[0]]++;for(int k=0;k+1<n;k++)cnt[(size_t)od[k]*n+od[k+1]]++;}
 long long ue=0;for(int x:cnt)ue+=x>0;
 const double FT=envd("CM_FORCE",.8);vector<pair<int,int>> forced;vector<int> fs(n,-1);
 for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(cnt[(size_t)a*n+b]>0&&cnt[(size_t)a*n+b]>=FT*K-1e-9){forced.push_back({a,b});fs[a]=b;}
 // avoid forced cycles (cannot happen with consistent orders, guard anyway)
 fprintf(stderr,"K=%d best_in=%.4f mean_in=%.4f union_edges=%lld (deg %.2f) forced=%d (%.1f%%)\n",K,bestIn,accumulate(sc.begin(),sc.end(),0.)/K,ue,(double)ue/n,(int)forced.size(),100.*forced.size()/(n-1));
 vector<int> best=ords[bi];double bestS=bestIn;
 int W=(int)envd("CM_W",20000);
 if(W>0){
  vector<int> lt=l,rt=r;FBIn I{n,L0,B,Q,o.data(),pin.data(),pout.data(),S.data(),R.data(),&in_,lt.data(),rt.data()};
  fbHT=envd("FB_HT",.5);fbHK=12;fbHB=128;vector<pair<int,int>> extra;{int AK=(int)envd("CM_ADDK",0);for(int x=0;x<n;x++){vector<int> cc;for(int y=0;y<n;y++)if(y!=x)cc.push_back(y);auto wv=[&](int b){return S[(size_t)x*n+b]/(Q+90.*n)-.002*R[(size_t)x*n+b];};partial_sort(cc.begin(),cc.begin()+min(AK,(int)cc.size()),cc.end(),[&](int p,int q){return wv(p)>wv(q);});for(int i=0;i<AK&&i<(int)cc.size();i++)extra.push_back({x,cc[i]});if(AK>0)extra.push_back({-1,x});}}
  fbExtra=&extra;fbFallPen=envd("CM_PEN",0);fbAllow=&ords;fbForced=forced.empty()?nullptr:&forced;
  string lams=getenv("CM_LAMS")?getenv("CM_LAMS"):"1";size_t p0=0;
  while(p0<lams.size()){size_t p1=lams.find(',',p0);if(p1==string::npos)p1=lams.size();double lam=atof(lams.substr(p0,p1-p0).c_str());p0=p1+1;
   clock_t t0=clock();FBStat st;vector<int> od=fastBeam(I,W,(int)envd("CM_D",128),(int)envd("CM_D",128),0,lam,envd("CM_GF",.9)*100*(n-1),[](){return false;},&st);fprintf(stderr,"  props=%lld dead=%d steps=%d\n",st.props,st.dead,st.steps);
   double s=od.empty()?0:scoreo(od);fprintf(stderr,"beam W=%d lam=%.2f score=%.4f (%.2f%% vs best in) sec=%.1f\n",W,lam,s,100*(s/bestIn-1),double(clock()-t0)/CLOCKS_PER_SEC);
   if(s>bestS){bestS=s;best=od;}}
  // unrestricted control
  if(envd("CM_CTRL",0)>0){fbAllow=nullptr;fbForced=nullptr;vector<int> od=fastBeam(I,W,128,128,0,1.0,.9*100*(n-1),[](){return false;});double s=od.empty()?0:scoreo(od);fprintf(stderr,"control unrestricted W=%d score=%.4f (%.2f%%)\n",W,s,100*(s/bestIn-1));}
 }
 int BK=(int)envd("CM_BS",0);
 if(BK>0){vector<char> adj((size_t)n*n,0),adjS(n,0);for(size_t i=0;i<cnt.size();i++)adj[i]=cnt[i]>0;for(int a=0;a<n;a++)adjS[a]=cntS[a]>0;
  if(envd("CM_FULL",0)>0){fill(adj.begin(),adj.end(),1);fill(adjS.begin(),adjS.end(),1);}
  int refi=(int)envd("CM_REF",-1);vector<int> ref=refi>=0&&refi<K?ords[refi]:best;
  vector<int> fsx=fs;if(envd("CM_FULL",0)>0)fill(fsx.begin(),fsx.end(),-1);
  Ev z0=evalo(ref);double Gs=z0.g,lam=1;
  for(int it=0;it<(int)envd("CM_BSIT",2);it++){long long ml;bool cp;clock_t t0=clock();
   vector<int> od=bsdp(ref,BK,adj,adjS,fsx,1.0/(Q+Gs),lam,(size_t)envd("CM_BSCAP",300000),ml,cp);
   double s=od.empty()?0:scoreo(od);fprintf(stderr,"bsdp k=%d it=%d score=%.4f (%.3f%% vs best in) maxLayer=%lld capped=%d sec=%.1f\n",BK,it,s,100*(s/bestIn-1),ml,(int)cp,double(clock()-t0)/CLOCKS_PER_SEC);
   if(od.empty())break;Ev z=evalo(od);if(!z.ok&&z.c>B){lam*=1.5;continue;}
   if(s>bestS){bestS=s;best=od;}Gs=z.g;ref=od;}
 }
 for(int k=0;k<n;k++)printf("%d%c",best[k]+1,k+1==n?'\n':' ');
 fprintf(stderr,"RESULT best_in=%.4f out=%.4f gain=%.3f%%\n",bestIn,bestS,100*(bestS/bestIn-1));
}

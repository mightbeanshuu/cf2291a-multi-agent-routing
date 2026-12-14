// common.h: instance, exact evaluation, feasibility repair (priority list -> valid order)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int n;static ll L0,B;static double Q;static vector<ll> o,pin,pout;static vector<double> S,R;static vector<vector<int>> in_,out_;static vector<int> l,r;
static double envd(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}
static void readInst(const char*fn){FILE*f=fopen(fn,"r");auto num=[&]()->double{double x;if(fscanf(f,"%lf",&x)!=1)return 0;return x;};
 n=(int)num();L0=(ll)num();B=(ll)num();o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){Q+=num();o[i]=(ll)num();pin[i]=(ll)num();pout[i]=(ll)num();}
 S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&x:S)x=num();for(auto&x:R)x=num();
 int m=(int)num();in_.assign(n,{});out_.assign(n,{});for(int k=0;k<m;k++){int u=(int)num()-1,v=(int)num()-1;out_[u].push_back(v);in_[v].push_back(u);}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){l[i]=(int)num()-1;r[i]=(int)num()-1;}fclose(f);
 vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in_[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out_[top[t]])if(!--deg[v])top.push_back(v);
 for(int u:top)for(int v:out_[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out_[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);}
struct Ev{ll c;double g,e;bool ok;int why;};
static Ev evalo(const vector<int>&p){Ev z{0,0,0,false,0};if((int)p.size()!=n){z.why=1;return z;}vector<int> ps(n,-1);for(int k=0;k<n;k++){if(p[k]<0||p[k]>=n||ps[p[k]]>=0){z.why=1;return z;}ps[p[k]]=k;}
 for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u]){z.why=2;return z;}for(int v:out_[u])if(ps[u]>=ps[v]){z.why=3;return z;}}
 ll tok=L0;for(int k=0;k<n;k++){int u=p[k];z.c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){z.g+=S[(size_t)p[k-1]*n+u];z.e+=R[(size_t)p[k-1]*n+u];}}z.ok=z.c<=B;if(!z.ok)z.why=4;return z;}
static double scv(const Ev&z){if(!z.ok)return 0;double U=Q+100.*(n-1);return 100*(Q+z.g)/U*exp(-(double)z.c/B-.002*z.e);}
static double scoreo(const vector<int>&p){return scv(evalo(p));}
static vector<int> readOrder(const char*fn){vector<int> od;FILE*af=fopen(fn,"r");if(!af)return od;int x;while(fscanf(af,"%d",&x)==1)od.push_back(x-1);fclose(af);return od;}
static void writeOrder(const char*fn,const vector<int>&p){FILE*g=fopen(fn,"w");for(int k=0;k<(int)p.size();k++)fprintf(g,"%d ",p[k]+1);fprintf(g,"\n");fclose(g);}
static bool smithLess(int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;}
// EDF feasibility of completing from position t given placed set
static bool edfOk(int t,const vector<char>&placed,vector<int>&npred){
 vector<int> np=npred;vector<char> pl=placed;
 // simple O(n^2) EDF
 for(int pos=t;pos<n;pos++){int a=-1;for(int u=0;u<n;u++)if(!pl[u]&&np[u]==0&&l[u]<=pos&&(a<0||r[u]<r[a]))a=u;if(a<0||r[a]<pos)return false;pl[a]=1;for(int v:out_[a])np[v]--;}
 return true;}
// follow priority order as closely as feasible
static vector<int> repairOrder(const vector<int>&prio){
 vector<int> rank(n);for(int i=0;i<n;i++)rank[prio[i]]=i;
 vector<char> placed(n,0);vector<int> npred(n);for(int v=0;v<n;v++)npred[v]=in_[v].size();vector<int> res;
 for(int t=0;t<n;t++){
  // forced: any agent with r==t must go now
  vector<int> cand;for(int u:prio)if(!placed[u]&&npred[u]==0&&l[u]<=t)cand.push_back(u);
  int pick=-1;
  for(int u:cand)if(r[u]==t){pick=u;break;}
  if(pick<0)for(int u:cand){placed[u]=1;for(int v:out_[u])npred[v]--;bool ok=edfOk(t+1,placed,npred);placed[u]=0;for(int v:out_[u])npred[v]++;if(ok){pick=u;break;}}
  if(pick<0){if(cand.empty())return {};pick=cand[0];}
  placed[pick]=1;for(int v:out_[pick])npred[v]--;res.push_back(pick);}
 return res;}

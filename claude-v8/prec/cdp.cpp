// cdp.cpp INSTANCE ORDER CAP OUT D ITERS : corridor DP (states with |set \ incumbent prefix| <= D), iterated; tangent re-linearized each iter
// (from dp.cpp) : exact layer DP over (downset,last) for the tangent objective linearized at ORDER's G.
// value = sum alpha*S - .002R over links - Cost/B. If no layer exceeds CAP the DP is exact => tangent optimum >= true optimum bound.
#include <bits/stdc++.h>
using namespace std;typedef unsigned long long u64;
int n;long long L0,B;vector<double> Qv;vector<long long> O,PI,PO;vector<double> S,R;vector<int> lo,hi;vector<array<u64,8>> pm;
struct K{array<u64,8> s;int last;bool operator==(const K&o)const{return last==o.last&&s==o.s;}};
struct KH{size_t operator()(const K&k)const{u64 h=k.last*0x9E3779B97F4A7C15ULL;for(int i=0;i<8;i++)h=(h^k.s[i])*0x100000001B3ULL+(h>>29);return h;}};
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");double x;auto rd=[&](){fscanf(f,"%lf",&x);return x;};
n=rd();L0=rd();B=(long long)rd();Qv.resize(n);O.resize(n);PI.resize(n);PO.resize(n);double Q=0;
for(int i=0;i<n;i++){Qv[i]=rd();Q+=Qv[i];O[i]=rd();PI[i]=rd();PO[i]=rd();}
S.resize((size_t)n*n);R.resize((size_t)n*n);for(auto&v:S)v=rd();for(auto&v:R)v=rd();int m=rd();pm.assign(n,{});
for(int e=0;e<m;e++){int u=rd()-1,v=rd()-1;pm[v][u>>6]|=1ULL<<(u&63);}lo.resize(n);hi.resize(n);for(int i=0;i<n;i++){lo[i]=rd()-1;hi[i]=rd()-1;}fclose(f);
vector<int> ord;{FILE*g=fopen(argv[2],"r");int a;while(fscanf(g,"%d",&a)==1)ord.push_back(a-1);fclose(g);}
size_t CAP=argc>3?atoll(argv[3]):3000000;int Dc=argc>5?atoi(argv[5]):2,IT=argc>6?atoi(argv[6]):5;
for(int it=0;it<IT;it++){
double G=0,E=0;long long C=0,tok=L0;for(int k=0;k<n;k++){int u=ord[k];C+=PI[u]*tok+PO[u]*O[u];tok+=O[u];if(k){G+=S[(size_t)ord[k-1]*n+u];E+=R[(size_t)ord[k-1]*n+u];}}
const double al=1.0/(Q+G);double tanv=al*G-.002*E-(double)C/B;printf("order: G %.3f E %.3f C/B %.6f true %.8f tangent %.8f\n",G,E,(double)C/B,log(Q+G)-(double)C/B-.002*E,tanv);
vector<array<u64,8>> P(n+1);for(int k=0;k<n;k++){P[k+1]=P[k];P[k+1][ord[k]>>6]|=1ULL<<(ord[k]&63);}
vector<K> cur{K{{},-1}};vector<double> cv{0};vector<long long> co{L0};
vector<vector<int>> par(n);vector<vector<short>> lst(n);bool exact=true;size_t peak=0,tot=0;
for(int k=0;k<n;k++){array<u64,8> must{};for(int i=0;i<n;i++)if(hi[i]<k+1)must[i>>6]|=1ULL<<(i&63);
unordered_map<K,int,KH> mp;mp.reserve(cur.size()*4);vector<K> nx;vector<double> nv;vector<long long> no;vector<int> np;
for(size_t si=0;si<cur.size();si++){const K&s=cur[si];long long ctx=co[si];
for(int y=0;y<n;y++){if((s.s[y>>6]>>(y&63))&1)continue;if(lo[y]>k||hi[y]<k)continue;bool ok=true;for(int w=0;w<8;w++)if(pm[y][w]&~s.s[w]){ok=false;break;}if(!ok)continue;
K t=s;t.s[y>>6]|=1ULL<<(y&63);t.last=y;bool mk=true;int dd=0;for(int w=0;w<8;w++){if(must[w]&~t.s[w]){mk=false;break;}dd+=__builtin_popcountll(t.s[w]&~P[k+1][w]);}if(!mk||dd>Dc)continue;
double v=cv[si]-(double)(PI[y]*ctx+PO[y]*O[y])/B+(s.last>=0?al*S[(size_t)s.last*n+y]-.002*R[(size_t)s.last*n+y]:0);
auto it=mp.find(t);if(it==mp.end()){mp.emplace(t,(int)nx.size());nx.push_back(t);nv.push_back(v);no.push_back(ctx+O[y]);np.push_back((int)si);}
else if(v>nv[it->second]){nv[it->second]=v;np[it->second]=(int)si;}}}
if(nx.size()>CAP){exact=false;vector<int> id(nx.size());iota(id.begin(),id.end(),0);nth_element(id.begin(),id.begin()+CAP,id.end(),[&](int a,int b){return nv[a]>nv[b];});id.resize(CAP);
vector<K> a;vector<double> b;vector<long long> c;vector<int> d;for(int i:id){a.push_back(nx[i]);b.push_back(nv[i]);c.push_back(no[i]);d.push_back(np[i]);}nx.swap(a);nv.swap(b);no.swap(c);np.swap(d);}
peak=max(peak,nx.size());tot+=nx.size();par[k]=np;lst[k].resize(nx.size());for(size_t i=0;i<nx.size();i++)lst[k][i]=nx[i].last;
cur.swap(nx);cv.swap(nv);co.swap(no);if(0)fprintf(stderr,"k %d states %zu\n",k,cur.size());}
int bi=max_element(cv.begin(),cv.end())-cv.begin();vector<int> res(n);int idx=bi;for(int k=n-1;k>=0;k--){res[k]=lst[k][idx];idx=par[k][idx];}
G=0;E=0;C=0;tok=L0;for(int k=0;k<n;k++){int u=res[k];C+=PI[u]*tok+PO[u]*O[u];tok+=O[u];if(k){G+=S[(size_t)res[k-1]*n+u];E+=R[(size_t)res[k-1]*n+u];}}
printf("DP %s peak %zu total %zu: tangent %.8f (order %.8f, diff %.3e)  dp-order true %.8f C/B %.6f %s\n",exact?"EXACT":"CAPPED",peak,tot,cv[bi],tanv,cv[bi]-tanv,log(Q+G)-(double)C/B-.002*E,(double)C/B,C<=B?"feasible":"OVER BUDGET");
bool imp=cv[bi]>tanv+1e-12;ord=res;if(argc>4){FILE*g=fopen(argv[4],"w");for(int k=0;k<n;k++)fprintf(g,"%d ",res[k]+1);fprintf(g,"\n");fclose(g);}
if(!imp)break;}}

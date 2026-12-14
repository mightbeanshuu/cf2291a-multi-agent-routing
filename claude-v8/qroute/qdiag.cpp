// qdiag INST ORDER [iters K KS KP] : q-route bound vs a given order (champion) ; lb = order's model value
#include <bits/stdc++.h>
#include <fstream>
using namespace std;using ll=long long;using Clock=chrono::steady_clock;
#include "qr.h"
int main(int argc,char**argv){ifstream fi(argv[1]),fo(argv[2]);int n;ll L0,B;fi>>n>>L0>>B;vector<ll>o(n),pin(n),pout(n);double Q=0;
for(int i=0;i<n;i++){double q;fi>>q>>o[i]>>pin[i]>>pout[i];Q+=q;}vector<vector<double>>S(n,vector<double>(n)),R=S;for(auto&r:S)for(auto&x:r)fi>>x;for(auto&r:R)for(auto&x:r)fi>>x;
int m;fi>>m;vector<vector<int>>out(n),in(n);for(int i=0;i<m;i++){int a,b;fi>>a>>b;a--;b--;out[a].push_back(b);in[b].push_back(a);}
vector<int>l(n),r(n);for(int i=0;i<n;i++){fi>>l[i]>>r[i];l[i]--;r[i]--;}
vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}for(size_t t=0;t<top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
vector<int>p(n);for(auto&x:p){fo>>x;x--;}
double G=0,E=0;ll C=0,T=L0;for(int k=0;k<n;k++){int a=p[k];C+=pin[a]*T+pout[a]*o[a];T+=o[a];if(k){G+=S[p[k-1]][a];E+=R[p[k-1]][a];}}
vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});
ll Cs=0;T=L0;for(int a:so){Cs+=pin[a]*T+pout[a]*o[a];T+=o[a];}
const double alpha=1.0/(Q+G);gQV0=getenv("QRV")?1:0;
printf("champ: G %.1f E %.2f W/link %.2f regret/B %.4f lin %.6f (link %.6f)\n",G,E,(G-.002*(Q+G)*E)/(n-1),double(C-Cs)/B,alpha*G-.002*E-double(C-Cs)/B,alpha*G-.002*E);
int it=argc>3?atoi(argv[3]):300,K=argc>4?atoi(argv[4]):12,KS=argc>5?atoi(argv[5]):4,KP=argc>6?atoi(argv[6]):0;
const char*rf=getenv("QREF");double b=qrSolve(n,L0,B,o,pin,S,R,out,l.data(),r.data(),alpha,rf?p:so,p,it,K,KS,KP,100);
printf("bound %.6f\n",b);
auto lin=[&](const vector<int>&q){double g=0,e=0;ll c=0,t=L0;for(int k=0;k<n;k++){int a=q[k];c+=pin[a]*t+pout[a]*o[a];t+=o[a];if(k){g+=S[q[k-1]][a];e+=R[q[k-1]][a];}}return alpha*g-.002*e-double(c-Cs)/B;};
vector<int> q;vector<char> u(n,0);for(int a:gQP)if(!u[a]){u[a]=1;q.push_back(a);}int miss=n-(int)q.size();
for(int v=0;v<n;v++)if(!u[v]){int bi=0;double bv=-1e300;for(int i=0;i<=(int)q.size();i++){vector<int> z=q;z.insert(z.begin()+i,v);double x=0;ll c=0,t=L0;double g=0,e=0;for(size_t k=0;k<z.size();k++){int a=z[k];c+=pin[a]*t;t+=o[a];if(k){g+=S[z[k-1]][a];e+=R[z[k-1]][a];}}x=alpha*g-.002*e-double(c)/B;if(x>bv){bv=x;bi=i;}}q.insert(q.begin()+bi,v);u[v]=1;}
if(getenv("QOUT")){FILE*f=fopen(getenv("QOUT"),"w");for(int a:q)fprintf(f,"%d ",a+1);fclose(f);}printf("repair: missing %d  lin %.6f (champ %.6f)\n",miss,lin(q),lin(p));
{bool imp=true;double cur=lin(q);int rounds=0;while(imp&&rounds<4){imp=false;rounds++;for(int i=0;i<n;i++)for(int len=1;len<=3&&i+len<=n;len++)for(int j=max(0,i-60);j<=min(n-len,i+60);j++){if(j==i)continue;vector<int> z=q;vector<int> seg(z.begin()+i,z.begin()+i+len);z.erase(z.begin()+i,z.begin()+i+len);z.insert(z.begin()+j,seg.begin(),seg.end());double x=lin(z);if(x>cur+1e-12){cur=x;q=z;imp=true;}}}
printf("repair+oropt: lin %.6f rounds %d\n",cur,rounds);}
}

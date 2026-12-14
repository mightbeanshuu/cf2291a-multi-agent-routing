// corr INSTANCE OUT WCAP ORDER1 ORDER2 ... : best order whose prefix SET at every depth k lies between the intersection I_k and the
// union U_k of the parents' prefix sets. DP over (set,last), exact dedupe; if a layer exceeds WCAP states keep the best by prefix value.
// Objective linearised at the best parent (lam=1/(Q+G)); windows/precedence checked per placement; result verified with the true score.
#include <bits/stdc++.h>
#include <random>
#include <unordered_map>
using namespace std;typedef long long ll;typedef unsigned long long ull;
int n;ll L0,Bb;double Q;vector<ll>o,pin,pout;vector<double>S,R;vector<pair<int,int>>E;vector<int>lw,rw;vector<vector<int>>pred;
double score(const vector<int>&p,bool*ok=nullptr){vector<int>pos(n);for(int k=0;k<n;k++)pos[p[k]]=k;bool f=true;
 for(int k=0;k<n;k++)if(k<lw[p[k]]||k>rw[p[k]])f=false;for(auto&e:E)if(pos[e.first]>pos[e.second])f=false;
 ll t=L0;__int128 c=0;double G=0,Er=0;for(int k=0;k<n;k++){c+=(__int128)pin[p[k]]*t+(__int128)pout[p[k]]*o[p[k]];t+=o[p[k]];if(k+1<n){G+=S[(size_t)p[k]*n+p[k+1]];Er+=R[(size_t)p[k]*n+p[k+1]];}}
 if((double)c>(double)Bb)f=false;if(ok)*ok=f;double U=Q+100.0*(n-1);return 100*(Q+G)/U*exp(-(double)c/Bb)*exp(-.002*Er);}
const int WD=8;struct BS{ull w[WD];};
struct St{BS s;int last;double v;int par;ll T;int keep;};
int main(int argc,char**argv){FILE*fi=fopen(argv[1],"r");fscanf(fi,"%d %lld %lld",&n,&L0,&Bb);o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){double q;fscanf(fi,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}S.resize((size_t)n*n);R.resize((size_t)n*n);
 for(auto&x:S)fscanf(fi,"%lf",&x);for(auto&x:R)fscanf(fi,"%lf",&x);int m;fscanf(fi,"%d",&m);E.resize(m);pred.assign(n,{});
 for(auto&e:E){fscanf(fi,"%d %d",&e.first,&e.second);e.first--;e.second--;pred[e.second].push_back(e.first);}
 lw.resize(n);rw.resize(n);for(int i=0;i<n;i++){fscanf(fi,"%d %d",&lw[i],&rw[i]);lw[i]--;rw[i]--;}fclose(fi);
 size_t WCAP=atoll(argv[3]);int K=argc-4;vector<vector<int>>P(K,vector<int>(n));
 for(int a=0;a<K;a++){FILE*f=fopen(argv[4+a],"r");for(int k=0;k<n;k++){fscanf(f,"%d",&P[a][k]);P[a][k]--;}fclose(f);}
 int bestA=0;double bs=-1;for(int a=0;a<K;a++){double s=score(P[a]);if(s>bs){bs=s;bestA=a;}}
 // corridor: cnt[k][x] = number of parents with x in prefix of length k+1
 vector<vector<unsigned char>>cnt(n,vector<unsigned char>(n,0));{vector<int>pp(n);for(int a=0;a<K;a++){vector<int>pos(n);for(int k=0;k<n;k++)pos[P[a][k]]=k;
   for(int x=0;x<n;x++)for(int k=pos[x];k<n;k++)cnt[k][x]++;}}
 auto inU=[&](int k,int x){return cnt[k][x]>0;};auto inI=[&](int k,int x){return cnt[k][x]==K;};
 double G0=0;for(int k=0;k+1<n;k++)G0+=S[(size_t)P[bestA][k]*n+P[bestA][k+1]];double lam=1.0/(Q+G0);
 vector<vector<St>>L(n);vector<vector<ull>>ph(n);vector<double>dummy;
 auto hashS=[&](const BS&s,int last){ull h=last*0x9E3779B97F4A7C15ULL;for(int i=0;i<WD;i++)h=(h^s.w[i])*0xff51afd7ed558ccdULL+i;return h;};
 {for(int a=0;a<K;a++){BS b{};for(int k=0;k<n;k++){int x=P[a][k];b.w[x>>6]|=1ULL<<(x&63);ull h=x*0x9E3779B97F4A7C15ULL;for(int i=0;i<WD;i++)h=(h^b.w[i])*0xff51afd7ed558ccdULL+i;ph[k].push_back(h);}}}
 // layer 0
 {unordered_map<ull,int>idx;for(int x=0;x<n;x++){if(!inU(0,x))continue;bool ok=true;for(int y=0;y<n;y++)if(inI(0,y)&&y!=x)ok=false;if(!ok||lw[x]>0||!pred[x].empty())continue;
   St s{};s.keep=1;s.s.w[x>>6]|=1ULL<<(x&63);s.last=x;s.T=L0+o[x];s.v=-(double)pin[x]*L0/Bb;s.par=-1;L[0].push_back(s);}}
 size_t maxw=0;int capped=0;
 for(int k=0;k+1<n;k++){unordered_map<ull,int>idx;vector<St>&nx=L[k+1];
  // required agents at depth k+1 (0-based position k+1)
  vector<int>req;for(int x=0;x<n;x++)if(inI(k+1,x))req.push_back(x);
  vector<int>cand;for(int x=0;x<n;x++)if(inU(k+1,x))cand.push_back(x);
  for(int pi=0;pi<(int)L[k].size();pi++){const St&p=L[k][pi];
   // missing required
   int miss=-1,nm=0;for(int x:req)if(!(p.s.w[x>>6]>>(x&63)&1)){miss=x;nm++;}
   if(nm>1)continue;
   for(int x:cand){if(p.s.w[x>>6]>>(x&63)&1)continue;if(nm==1&&x!=miss)continue;if(k+1<lw[x]||k+1>rw[x])continue;
    bool ok=true;for(int u:pred[x])if(!(p.s.w[u>>6]>>(u&63)&1)){ok=false;break;}if(!ok)continue;
    St c=p;c.s.w[x>>6]|=1ULL<<(x&63);c.last=x;c.par=pi;c.v=p.v+lam*S[(size_t)p.last*n+x]-.002*R[(size_t)p.last*n+x]-(double)pin[x]*p.T/Bb;c.T=p.T+o[x];
    ull h=hashS(c.s,x);c.keep=count(ph[k+1].begin(),ph[k+1].end(),h)>0;auto it=idx.find(h);if(it==idx.end()){idx[h]=nx.size();nx.push_back(c);}else if(nx[it->second].v<c.v){int kp=nx[it->second].keep;nx[it->second]=c;nx[it->second].keep=kp|c.keep;}}}
  maxw=max(maxw,nx.size());
  if(nx.size()>WCAP){capped++;nth_element(nx.begin(),nx.begin()+WCAP,nx.end(),[](const St&a,const St&b){return a.keep!=b.keep?a.keep>b.keep:a.v>b.v;});nx.resize(WCAP);}
  if(nx.empty()){printf("EMPTY at %d\n",k+1);return 1;}}
 int bi=0;for(int i=1;i<(int)L[n-1].size();i++)if(L[n-1][i].v>L[n-1][bi].v)bi=i;vector<int>q(n);
 for(int k=n-1,i=bi;k>=0;k--){q[k]=L[k][i].last;i=L[k][i].par;}
 bool ok;double s=score(q,&ok);double out=bs;vector<int>best=P[bestA];if(ok&&s>bs){out=s;best=q;}
 FILE*fo=fopen(argv[2],"w");for(int k=0;k<n;k++)fprintf(fo,"%d%c",best[k]+1,k+1==n?'\n':' ');fclose(fo);
 printf("%s K=%d maxLayer=%zu capped=%d bestParent=%.4f corridor=%.4f (%s) gain=%+.3f%%\n",argv[1],K,maxw,capped,bs,s,ok?"ok":"INFEASIBLE",100*(out/bs-1));}

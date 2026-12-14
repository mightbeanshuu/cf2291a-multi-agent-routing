// hole: polish a solution with hole-filling DP (k non-adjacent positions, optimal reassignment of their agents).
// usage: hole INSTANCE SOLUTION seconds [K] [LAM]  -> prints improved order to stdout, stats to stderr
#include <bits/stdc++.h>
#include <fstream>
#include <random>
#include <chrono>
#include <cmath>
using namespace std;typedef long long ll;
int main(int argc,char**argv){
 ifstream in(argv[1]),so(argv[2]);double secs=atof(argv[3]);int K=argc>4?atoi(argv[4]):12;double LAM=argc>5?atof(argv[5]):1.0;
 int n;ll L0,B;in>>n>>L0>>B;vector<ll>o(n),pi(n),po(n);double Q=0;
 for(int i=0;i<n;i++){double q;in>>q>>o[i]>>pi[i]>>po[i];Q+=q;}
 vector<double>S((size_t)n*n),R((size_t)n*n);for(auto&x:S)in>>x;for(auto&x:R)in>>x;
 int m;in>>m;vector<vector<int>>out(n),inn(n);for(int k=0;k<m;k++){int u,v;in>>u>>v;u--;v--;out[u].push_back(v);inn[v].push_back(u);}
 vector<int>l(n),r(n);for(int i=0;i<n;i++){in>>l[i]>>r[i];l[i]--;r[i]--;}
 vector<int>p(n);for(auto&x:p){so>>x;x--;}
 double U=Q+100.0*(n-1);
 auto evalp=[&](const vector<int>&p,double&G,double&E,ll&C){ll T=L0;__int128 c=0;G=0;E=0;for(int k=0;k<n;k++){int u=p[k];c+=(__int128)pi[u]*T+(__int128)po[u]*o[u];T+=o[u];if(k){G+=S[(size_t)p[k-1]*n+u];E+=R[(size_t)p[k-1]*n+u];}}C=(ll)c;};
 auto score=[&](const vector<int>&p){double G,E;ll C;evalp(p,G,E,C);if(C>B)return 0.0;return 100*(Q+G)/U*exp(-(double)C/B-.002*E);};
 double base=score(p),cur=base;mt19937 rng(7);
 vector<int>pos(n);auto refreshPos=[&](){for(int k=0;k<n;k++)pos[p[k]]=k;};refreshPos();
 auto t0=chrono::steady_clock::now();long long dps=0,imps=0;
 vector<ll>prefO(n+1),prefP(n+1);
 while(chrono::duration<double>(chrono::steady_clock::now()-t0).count()<secs){
  for(int k=0;k<n;k++){prefO[k+1]=prefO[k]+o[p[k]];prefP[k+1]=prefP[k]+pi[p[k]];}
  double G,E;ll C;evalp(p,G,E,C);double alpha=1.0/(Q+G);
  // choose holes: seed position, then K-1 more positions within span, non-adjacent, mutually window-compatible-ish
  int span=20+rng()%120;int s0=rng()%n;vector<int>H;H.push_back(s0);
  for(int tries=0;tries<400&&(int)H.size()<K;tries++){int c=s0+int(rng()%(2*span+1))-span;if(c<0||c>=n)continue;bool ok=true;for(int h:H)if(abs(h-c)<2){ok=false;break;}if(ok)H.push_back(c);}
  if((int)H.size()<4)continue;sort(H.begin(),H.end());int k=H.size();
  vector<int>ag(k);for(int i=0;i<k;i++)ag[i]=p[H[i]];
  // feasibility of agent x in hole c: window + precedence vs fixed agents
  vector<vector<char>>okx(k,vector<char>(k,0));
  vector<char>isHoleAgent(n,0);for(int x:ag)isHoleAgent[x]=1;
  for(int x=0;x<k;x++)for(int c=0;c<k;c++){int a=ag[x],h=H[c];bool ok=h>=l[a]&&h<=r[a];
   if(ok)for(int v:out[a])if(!isHoleAgent[v]&&pos[v]<=h){ok=false;break;}
   if(ok)for(int v:inn[a])if(!isHoleAgent[v]&&pos[v]>=h){ok=false;break;}
   okx[x][c]=ok;}
  // precedence among hole agents: pred mask
  vector<int>predM(k,0);for(int x=0;x<k;x++)for(int y=0;y<k;y++)if(x!=y)for(int v:inn[ag[x]])if(v==ag[y])predM[x]|=1<<y;
  // base T at hole c excluding hole agents: L0 + sum o of fixed before H[c]; Pafter fixed after H[c]
  vector<double>baseT(k),Paft(k);
  for(int c=0;c<k;c++){ll Ofix=prefO[H[c]];for(int d=0;d<c;d++)Ofix-=o[ag[d]];baseT[c]=(double)(L0+Ofix);
   ll Pf=prefP[n]-prefP[H[c]+1];for(int d=c+1;d<k;d++)Pf-=pi[ag[d]];Paft[c]=(double)Pf;}
  vector<double>edgeV(k*k);
  for(int x=0;x<k;x++)for(int c=0;c<k;c++){int a=ag[x],h=H[c];double v=0;if(h>0){int L=p[h-1];v+=alpha*S[(size_t)L*n+a]-.002*R[(size_t)L*n+a];}if(h<n-1){int Rr=p[h+1];v+=alpha*S[(size_t)a*n+Rr]-.002*R[(size_t)a*n+Rr];}edgeV[x*k+c]=v;}
  int full=1<<k;vector<double>dp(full,-1e300);vector<signed char>par(full,-1);vector<ll>Om(full,0);dp[0]=0;
  for(int mask=1;mask<full;mask++){int b=__builtin_ctz(mask);Om[mask]=Om[mask&(mask-1)]+o[ag[b]];}
  for(int mask=0;mask<full;mask++){if(dp[mask]<-1e299)continue;int c=__builtin_popcount(mask);if(c>=k)continue;
   for(int x=0;x<k;x++){if(mask>>x&1)continue;if(!okx[x][c])continue;if((predM[x]&mask)!=predM[x])continue;int a=ag[x];
    double costv=(double)pi[a]*(baseT[c]+(double)Om[mask])+(double)o[a]*Paft[c];
    double v=dp[mask]+edgeV[x*k+c]-LAM*costv/B;int nm=mask|1<<x;if(v>dp[nm]){dp[nm]=v;par[nm]=x;}}}
  dps++;
  if(dp[full-1]<-1e299)continue;
  vector<int>asg(k);int mask=full-1;for(int c=k-1;c>=0;c--){int x=par[mask];asg[c]=ag[x];mask^=1<<x;}
  bool same=true;for(int c=0;c<k;c++)if(asg[c]!=p[H[c]])same=false;if(same)continue;
  vector<int>q=p;for(int c=0;c<k;c++)q[H[c]]=asg[c];double sc=score(q);
  if(sc>cur+1e-12){p=q;cur=sc;imps++;refreshPos();}
 }
 fprintf(stderr,"base %.4f -> %.4f (%+.3f%%) dps=%lld imps=%lld\n",base,cur,100*(cur/base-1),dps,imps);
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}

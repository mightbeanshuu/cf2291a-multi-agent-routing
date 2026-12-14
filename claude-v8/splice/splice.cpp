// splice INSTANCE OUT ORDER1 ORDER2 ... : exact best splice of K feasible orders at common prefix-SET cut points.
// Theorem: if prefix sets of A and B coincide after k positions, A[1..k]+B[k+1..n] is feasible (windows, precedence) and its
// cost/links equal the parents' except the single link at the cut. DP over (position, source order) on the objective
// linearised at the best parent's Q+G (log concave -> iterate: re-linearise at the result, 3 passes). Output = best by true score.
#include <bits/stdc++.h>
#include <random>
#include <map>
using namespace std;typedef long long ll;
int n;ll L0,Bb;double Q;vector<ll>o,pin,pout;vector<double>S,R;vector<pair<int,int>>E;vector<int>lw,rw;
double score(const vector<int>&p,bool*ok=nullptr){vector<int>pos(n);for(int k=0;k<n;k++)pos[p[k]]=k;bool f=true;
 for(int k=0;k<n;k++)if(k<lw[p[k]]||k>rw[p[k]])f=false;for(auto&e:E)if(pos[e.first]>pos[e.second])f=false;
 ll t=L0;__int128 c=0;double G=0,Er=0;for(int k=0;k<n;k++){c+=(__int128)pin[p[k]]*t+(__int128)pout[p[k]]*o[p[k]];t+=o[p[k]];if(k+1<n){G+=S[(size_t)p[k]*n+p[k+1]];Er+=R[(size_t)p[k]*n+p[k+1]];}}
 if((double)c>(double)Bb)f=false;if(ok)*ok=f;double U=Q+100.0*(n-1);return 100*(Q+G)/U*exp(-(double)c/Bb)*exp(-.002*Er);}
int main(int argc,char**argv){FILE*fi=fopen(argv[1],"r");fscanf(fi,"%d %lld %lld",&n,&L0,&Bb);o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){double q;fscanf(fi,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}S.resize((size_t)n*n);R.resize((size_t)n*n);
 for(auto&x:S)fscanf(fi,"%lf",&x);for(auto&x:R)fscanf(fi,"%lf",&x);int m;fscanf(fi,"%d",&m);E.resize(m);for(auto&e:E){fscanf(fi,"%d %d",&e.first,&e.second);e.first--;e.second--;}
 lw.resize(n);rw.resize(n);for(int i=0;i<n;i++){fscanf(fi,"%d %d",&lw[i],&rw[i]);lw[i]--;rw[i]--;}fclose(fi);
 int K=argc-3;vector<vector<int>>P(K,vector<int>(n));for(int a=0;a<K;a++){FILE*f=fopen(argv[3+a],"r");for(int k=0;k<n;k++){fscanf(f,"%d",&P[a][k]);P[a][k]--;}fclose(f);}
 mt19937_64 rng(7);vector<unsigned long long>z(n);for(auto&x:z)x=rng();
 vector<vector<unsigned long long>>H(K,vector<unsigned long long>(n));for(int a=0;a<K;a++){unsigned long long h=0;for(int k=0;k<n;k++){h^=z[P[a][k]];H[a][k]=h;}}
 int bestA=0;double bs=-1;for(int a=0;a<K;a++){double s=score(P[a]);if(s>bs){bs=s;bestA=a;}}
 // cut statistics
 long long cuts=0;for(int k=0;k<n-1;k++){map<unsigned long long,int>c;for(int a=0;a<K;a++)c[H[a][k]]++;for(auto&x:c)if(x.second>1)cuts+=x.second*(x.second-1)/2;}
 vector<int>best=P[bestA];double bestS=bs;
 for(int pass=0;pass<3;pass++){
  // linearisation at current best
  double G=0;for(int k=0;k+1<n;k++)G+=S[(size_t)best[k]*n+best[k+1]];double lam=1.0/(Q+G);
  auto lk=[&](int x,int y){return lam*S[(size_t)x*n+y]-.002*R[(size_t)x*n+y];};
  vector<vector<double>>pc(K,vector<double>(n));for(int a=0;a<K;a++){ll t=L0;for(int k=0;k<n;k++){int x=P[a][k];pc[a][k]=-((double)pin[x]*t)/Bb;t+=o[x];}}
  vector<vector<double>>f(n,vector<double>(K,-1e300));vector<vector<int>>from(n,vector<int>(K,-1));
  for(int a=0;a<K;a++)f[0][a]=pc[a][0];
  for(int k=0;k+1<n;k++)for(int a=0;a<K;a++){if(f[k][a]<-1e299)continue;int x=P[a][k];
   for(int b=0;b<K;b++){if(b!=a&&H[b][k]!=H[a][k])continue;double v=f[k][a]+lk(x,P[b][k+1])+pc[b][k+1];if(v>f[k+1][b]){f[k+1][b]=v;from[k+1][b]=a;}}}
  int b=0;for(int a=1;a<K;a++)if(f[n-1][a]>f[n-1][b])b=a;vector<int>src(n);for(int k=n-1;k>=0;k--){src[k]=b;if(k)b=from[k][b];}
  vector<int>q(n);for(int k=0;k<n;k++)q[k]=P[src[k]][k];bool ok;double s=score(q,&ok);if(ok&&s>bestS){bestS=s;best=q;}else break;}
 FILE*fo=fopen(argv[2],"w");for(int k=0;k<n;k++)fprintf(fo,"%d%c",best[k]+1,k+1==n?'\n':' ');fclose(fo);
 double mean=0;for(int a=0;a<K;a++)mean+=score(P[a]);mean/=K;
 printf("%s K=%d cutpairs=%lld mean=%.4f bestOf=%.4f splice=%.4f gainVsBest=%+.3f%%\n",argv[1],K,cuts,mean,bs,bestS,100*(bestS/bs-1));}

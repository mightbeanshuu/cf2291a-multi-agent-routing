// mg.cpp: iterated optimal re-interleaving ("merge DP") of 2 or 3 order-preserving subsequences of a feasible order.
// usage: mg ORDER_FILE < instance > new_order   env: MG_SEC (2.0) MG_K3 (share of 3-way passes, 0.2) MG_SEED MG_MODE
#include <bits/stdc++.h>
#include <random>
#include <chrono>
using namespace std;typedef long long ll;
static double envd(const char*k,double d){const char*s=getenv(k);return s?atof(s):d;}
int main(int argc,char**argv){
 auto t0=chrono::steady_clock::now();auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 int n;ll L,B;if(scanf("%d %lld %lld",&n,&L,&B)!=3)return 1;vector<ll> o(n),pin(n),pout(n);double Q=0;
 for(int i=0;i<n;i++){double q;scanf("%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)scanf("%lf",&x);for(auto&x:R)scanf("%lf",&x);
 int m;scanf("%d",&m);vector<vector<int>> in(n),out(n);for(int k=0,u,v;k<m;k++){scanf("%d %d",&u,&v);u--;v--;out[u].push_back(v);in[v].push_back(u);}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){scanf("%d %d",&l[i],&r[i]);l[i]--;r[i]--;}
 vector<int> p(n);{FILE*f=fopen(argv[1],"r");for(int i=0;i<n;i++){fscanf(f,"%d",&p[i]);p[i]--;}fclose(f);}
 const double SEC=envd("MG_SEC",2.0),K3=envd("MG_K3",0.2);const int MODE=(int)envd("MG_MODE",-1);mt19937_64 rng((unsigned)envd("MG_SEED",1));
 auto evalC=[&](const vector<int>&a,double&G,double&E){ll c=0,tok=L;G=E=0;for(int k=0;k<n;k++){int u=a[k];c+=pin[u]*tok+pout[u]*o[u];tok+=o[u];if(k){G+=S[(size_t)a[k-1]*n+u];E+=R[(size_t)a[k-1]*n+u];}}return c;};
 auto objOf=[&](ll c,double G,double E){return log(max(1e-100,Q+G))-(double)c/B-.002*E;};
 double G,E;ll C=evalC(p,G,E);double cur=objOf(C,G,E);const double U=Q+100.0*(n-1);
 fprintf(stderr,"start score %.4f\n",100*(Q+G)/U*exp(-(double)C/B-.002*E));
 vector<float> W((size_t)n*n);vector<double> dp;vector<unsigned char> par;vector<int> col(n),seq[3],idx(n),req[3];for(int t=0;t<3;t++)req[t].resize(n);
 vector<ll> pre[3];vector<int> np(n);long long passes=0,acc=0;int stat[2][8]={};
 while(el()<SEC){
  const double H0=Q+G,gam=.002*H0,alpha=H0/(double)B;
  if(passes%64==0)for(size_t i=0;i<(size_t)n*n;i++)W[i]=(float)(S[i]-gam*R[i]);
  const int K=(rng()%1000<K3*1000)?3:2;int mode=MODE>=0?MODE:(int)(rng()%6);
  // partition
  if(mode==0){for(int k=0;k<n;k++)col[p[k]]=(int)(rng()%K);}
  else if(mode==1){int off=(int)(rng()%K);for(int k=0;k<n;k++)col[p[k]]=(k+off)%K;}
  else if(mode<=4){const int g=mode==2?2:mode==3?4:8;int c=(int)(rng()%K);for(int k=0;k<n;){int len=1+(int)(rng()%(2*g-1));for(int e=min(n,k+len);k<e;k++)col[p[k]]=c;c=(c+1+(K==3?(int)(rng()%2):0))%K;}}
  else{ // a few long blocks against the rest
   for(int k=0;k<n;k++)col[p[k]]=0;int nb=3+(int)(rng()%10);for(int b=0;b<nb;b++){int len=1+(int)(rng()%12),s=(int)(rng()%n);for(int k=s;k<min(n,s+len);k++)col[p[k]]=1+(K==3?(b&1):0);}}
  for(int t=0;t<3;t++){seq[t].clear();}
  for(int k=0;k<n;k++){int u=p[k];idx[u]=(int)seq[col[u]].size();seq[col[u]].push_back(u);}
  int len[3]={(int)seq[0].size(),(int)seq[1].size(),K==3?(int)seq[2].size():0};
  if(K==3&&(double)(len[0]+1)*(len[1]+1)*(len[2]+1)>6e6)continue;
  bool emptySide=false;for(int t=0;t<K;t++)if(!len[t])emptySide=true;if(emptySide)continue;
  for(int t=0;t<K;t++){pre[t].assign(len[t]+1,0);for(int i=0;i<len[t];i++)pre[t][i+1]=pre[t][i]+o[seq[t][i]];}
  for(int t=0;t<K;t++)fill(req[t].begin(),req[t].end(),0);
  if(m)for(int v=0;v<n;v++)for(int u:in[v])if(col[u]!=col[v])req[col[u]][v]=max(req[col[u]][v],idx[u]+1);
  const int d1=len[1]+1,d2=len[2]+1;const size_t cells=(size_t)(len[0]+1)*d1*d2;dp.assign(cells*K,-1e300);par.assign(cells*K,255);
  for(int i=0;i<=len[0];i++)for(int j=0;j<=len[1];j++)for(int k=0;k<=len[2];k++){
   const int cnt[3]={i,j,k};const size_t cell=((size_t)i*d1+j)*d2+k;const int pos=i+j+k;if(pos==n)continue;
   double bv[3];bool any=pos==0;if(pos)for(int t=0;t<K;t++){bv[t]=cnt[t]?dp[cell*K+t]:-1e300;if(bv[t]>-1e299)any=true;}
   if(!any)continue;
   const double load=(double)(L+pre[0][i]+pre[1][j]+(K==3?pre[2][k]:0));
   for(int s=0;s<K;s++){if(cnt[s]==len[s])continue;const int v=seq[s][cnt[s]];if(pos<l[v]||pos>r[v])continue;
    if(i<req[0][v]||j<req[1][v]||(K==3&&k<req[2][v]))continue;
    const double pen=alpha*(double)pin[v]*load;double best=-1e300;int bt=254;
    if(!pos){best=-pen;bt=254;}else for(int t=0;t<K;t++)if(bv[t]>-1e299){const int u=seq[t][cnt[t]-1];const double val=bv[t]+W[(size_t)u*n+v]-pen;if(val>best){best=val;bt=t;}}
    const size_t nc=cell+(s==0?(size_t)d1*d2:s==1?(size_t)d2:1);dp[nc*K+s]=best;par[nc*K+s]=(unsigned char)bt;}}
  const size_t fin=cells-1;int bs=-1;double bvv=-1e300;for(int t=0;t<K;t++)if(dp[fin*K+t]>bvv){bvv=dp[fin*K+t];bs=t;}
  passes++;if(bs<0)continue;
  {int cnt[3]={len[0],len[1],len[2]};int s=bs;for(int k=n-1;k>=0;k--){const size_t cell=((size_t)cnt[0]*d1+cnt[1])*d2+cnt[2];const int t=par[cell*K+s];np[k]=seq[s][cnt[s]-1];cnt[s]--;s=t;}}
  double G2,E2;ll C2=evalC(np,G2,E2);const double o2=objOf(C2,G2,E2);stat[0][mode+(K==3?0:0)]++;
  if(C2<=B&&o2>cur+1e-12){p=np;cur=o2;C=C2;G=G2;E=E2;acc++;stat[1][mode]++;}
 }
 fprintf(stderr,"end score %.4f passes %lld accepted %lld | by mode:",100*(Q+G)/U*exp(-(double)C/B-.002*E),passes,acc);for(int i=0;i<6;i++)fprintf(stderr," %d/%d",stat[1][i],stat[0][i]);fprintf(stderr,"\n");
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}

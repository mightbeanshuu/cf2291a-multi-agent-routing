// wdp.cpp: sliding-window exact re-solve polish. usage: wdp instance order K [passes]
// For each window of K consecutive positions, re-order its agents optimally (Held-Karp over subsets, positional cost exact,
// link value linearised at the current G), keeping windows/precedence. Accept only if the true objective improves.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;ll L,B;vector<double>q;vector<ll>o,pin,pout;vector<float>S,R;vector<int>lo,hi;vector<vector<int>>pr;double Q;
double F(const vector<int>&a,double*Gp=nullptr){long double C=0,ctx=L;double G=0,E=0;for(int k=0;k<n;k++){int x=a[k];C+=(long double)pin[x]*ctx+(long double)pout[x]*o[x];ctx+=o[x];if(k+1<n){G+=S[x*n+a[k+1]];E+=R[x*n+a[k+1]];}}if(Gp)*Gp=G;return log(Q+G)-(double)(C/B)-0.002*E;}
bool valid(const vector<int>&a){vector<int>pos(n);for(int k=0;k<n;k++)pos[a[k]]=k;for(int x=0;x<n;x++){if(pos[x]<lo[x]||pos[x]>hi[x])return false;for(int p:pr[x])if(pos[p]>pos[x])return false;}return true;}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r");int K=atoi(argv[3]);int passes=argc>4?atoi(argv[4]):3;
  fscanf(f,"%d %lld %lld",&n,&L,&B);q.resize(n);o.resize(n);pin.resize(n);pout.resize(n);Q=0;
  for(int i=0;i<n;i++){fscanf(f,"%lf %lld %lld %lld",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
  S.resize(n*n);R.resize(n*n);for(auto&x:S)fscanf(f,"%f",&x);for(auto&x:R)fscanf(f,"%f",&x);
  int m;fscanf(f,"%d",&m);pr.assign(n,{});for(int i=0;i<m;i++){int u,v;fscanf(f,"%d %d",&u,&v);pr[v-1].push_back(u-1);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&lo[i],&hi[i]);lo[i]--;hi[i]--;}fclose(f);
  vector<int>a;{FILE*g=fopen(argv[2],"r");int x;while(fscanf(g,"%d",&x)==1)a.push_back(x-1);fclose(g);}
  if((int)a.size()!=n||!valid(a)){fprintf(stderr,"bad input order\n");return 1;}
  double G;double cur=F(a,&G);double f0=cur;int acc=0;
  int M=1<<K;vector<double>dp((size_t)M*K);vector<signed char>par((size_t)M*K);
  for(int ps=0;ps<passes;ps++){int gained=0;
    for(int s=0;s+K<=n;s+=max(1,K/3)){
      int w=K;vector<int>X(a.begin()+s,a.begin()+s+w);
      long double base=L;for(int k=0;k<s;k++)base+=o[a[k]];
      int u=s>0?a[s-1]:-1,v=s+w<n?a[s+w]:-1;double wg=1.0/(Q+G);
      vector<ll>osum(M,0);for(int mk=1;mk<M;mk++){int b=__builtin_ctz(mk);osum[mk]=osum[mk&(mk-1)]+o[X[b]];}
      vector<int>pm(w,0);bool okp=true;for(int i=0;i<w;i++)for(int p:pr[X[i]])for(int j=0;j<w;j++)if(X[j]==p)pm[i]|=1<<j;
      fill(dp.begin(),dp.end(),-1e300);
      auto lv=[&](int x,int y){return wg*S[x*n+y]-0.002*R[x*n+y];};
      for(int i=0;i<w;i++){if(pm[i]||lo[X[i]]>s||hi[X[i]]<s)continue;int x=X[i];double c=-((double)(pin[x]*(base)+pout[x]*o[x]))/B+(u>=0?lv(u,x):0);dp[(size_t)(1<<i)*w+i]=c;}
      for(int mk=1;mk<M;mk++){int cnt=__builtin_popcount(mk);int posn=s+cnt;if(cnt==w)continue;
        for(int l=0;l<w;l++){double d=dp[(size_t)mk*w+l];if(d<-1e299)continue;
          for(int i=0;i<w;i++){if(mk>>i&1)continue;if((pm[i]&mk)!=pm[i])continue;int x=X[i];if(lo[x]>posn||hi[x]<posn)continue;
            double c=d+lv(X[l],x)-((double)(pin[x]*(base+osum[mk])+pout[x]*o[x]))/B;size_t id=(size_t)(mk|1<<i)*w+i;if(c>dp[id]){dp[id]=c;par[id]=l;}}}}
      double best=-1e300;int bl=-1;for(int l=0;l<w;l++){double d=dp[(size_t)(M-1)*w+l];if(d<-1e299)continue;d+=(v>=0?lv(X[l],v):0);if(d>best){best=d;bl=l;}}
      if(bl<0)continue;vector<int>Y(w);int mk=M-1,l=bl;for(int k=w-1;k>=0;k--){Y[k]=X[l];int pl=par[(size_t)mk*w+l];mk^=1<<l;l=pl;}
      if(Y==X)continue;vector<int>b=a;copy(Y.begin(),Y.end(),b.begin()+s);double G2;double nf=F(b,&G2);
      if(nf>cur+1e-12){a=b;cur=nf;G=G2;acc++;gained++;}
    }
    fprintf(stderr,"pass %d accepted %d F %.6f (+%.6f)\n",ps,gained,cur,cur-f0);if(!gained)break;}
  if(!valid(a)){fprintf(stderr,"BUG invalid\n");return 2;}
  for(int k=0;k<n;k++)printf("%d%c",a[k]+1,k+1==n?'\n':' ');
}

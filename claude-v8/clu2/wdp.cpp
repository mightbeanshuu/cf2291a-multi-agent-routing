// wdp.cpp INST ORDER [w] : sliding-window exact reorder DP polisher (diagnostic). Linearised objective W=S-lm R, kap=(Q+G)/B, refreshed per sweep.
#include <bits/stdc++.h>
using namespace std;
int n;long long L,B;vector<double> q,o,pin,pout;vector<vector<double>> S,R;vector<int> l,r;
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");fscanf(f,"%d %lld %lld",&n,&L,&B);q.resize(n);o.resize(n);pin.resize(n);pout.resize(n);double Q=0;
 for(int i=0;i<n;i++){fscanf(f,"%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
 S.assign(n,vector<double>(n));R=S;for(auto&a:S)for(auto&x:a)fscanf(f,"%lf",&x);for(auto&a:R)for(auto&x:a)fscanf(f,"%lf",&x);
 int m;fscanf(f,"%d",&m);vector<pair<int,int>> E(m);for(auto&e:E){fscanf(f,"%d %d",&e.first,&e.second);e.first--;e.second--;}
 l.resize(n);r.resize(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 vector<int> p(n);f=fopen(argv[2],"r");for(auto&x:p){fscanf(f,"%d",&x);x--;}fclose(f);int w=argc>3?atoi(argv[3]):10;
 auto eval=[&](){double c=0,g=0,e=0,t=L;for(int k=0;k<n;k++){c+=pin[p[k]]*t+pout[p[k]]*o[p[k]];t+=o[p[k]];if(k){g+=S[p[k-1]][p[k]];e+=R[p[k-1]][p[k]];}}return make_tuple(c,g,e);};
 auto obj=[&](){auto [c,g,e]=eval();return log(Q+g)-c/B-.002*e;};
 double o0=obj();fprintf(stderr,"start %.6f\n",o0);
 vector<vector<char>> before(n,vector<char>(n,0));for(auto&e:E)before[e.first][e.second]=1; // direct only (diagnostic; clustered has m=0)
 for(int sweep=0;sweep<20;sweep++){auto [c,g,e]=eval();double lm=.002*(Q+g),kap=(Q+g)/B;int imp=0;
  for(int a=0;a+w<=n;a++){vector<int> A(p.begin()+a,p.begin()+a+w);int pre=a?p[a-1]:-1,post=a+w<n?p[a+w]:-1;
   auto W=[&](int x,int y){return S[x][y]-lm*R[x][y];};
   int M=1<<w;vector<double> dp((size_t)M*w,-1e300);vector<int> par((size_t)M*w,-1);
   for(int j=0;j<w;j++){if(a<l[A[j]]||a>r[A[j]])continue;dp[(size_t)(1<<j)*w+j]=(pre>=0?W(pre,A[j]):0);}
   for(int s=1;s<M;s++){int k=__builtin_popcount(s);double so=0;for(int j=0;j<w;j++)if(s>>j&1)so+=o[A[j]];
    for(int j=0;j<w;j++){double v=dp[(size_t)s*w+j];if(v<-1e299)continue;
     for(int t=0;t<w;t++)if(!(s>>t&1)){int pos=a+k;if(pos<l[A[t]]||pos>r[A[t]])continue;bool ok=true;for(int u=0;u<w;u++)if(!(s>>u&1)&&u!=t&&before[A[u]][A[t]]){ok=false;break;}if(!ok)continue;
      double nv=v+W(A[j],A[t])-kap*pin[A[t]]*so;size_t id=(size_t)(s|1<<t)*w+t;if(nv>dp[id]){dp[id]=nv;par[id]=j;}}}}
   // base value of current order
   double cur=pre>=0?W(pre,A[0]):0,so=0;for(int j=0;j<w;j++){if(j)cur+=W(A[j-1],A[j]);cur-=kap*pin[A[j]]*so;so+=o[A[j]];}if(post>=0)cur+=W(A[w-1],post);
   int bj=-1;double bv=-1e300;for(int j=0;j<w;j++){double v=dp[(size_t)(M-1)*w+j];if(v<-1e299)continue;if(post>=0)v+=W(A[j],post);if(v>bv){bv=v;bj=j;}}
   if(bv>cur+1e-6){int s=M-1,j=bj;vector<int> nw;while(j>=0){nw.push_back(A[j]);int pj=par[(size_t)s*w+j];s^=1<<j;j=pj;}reverse(nw.begin(),nw.end());
    if((int)nw.size()==w){for(int k=0;k<w;k++)p[a+k]=nw[k];imp++;}}}
  double o1=obj();fprintf(stderr,"sweep %d imp %d obj %.6f (+%.4f%%)\n",sweep,imp,o1,100*(exp(o1-o0)-1));if(!imp)break;}
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');}

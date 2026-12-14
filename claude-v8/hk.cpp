// hk.cpp: sliding exact window re-optimisation (Held-Karp over subsets) of a given order. usage: hk INSTANCE ORDER [M=12] [STRIDE=M/2]
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");int n;double L0,B;fscanf(f,"%d %lf %lf",&n,&L0,&B);
 vector<double> q(n),o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){fscanf(f,"%lf %lf %lf %lf",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
 vector<double> S((size_t)n*n),R((size_t)n*n);for(auto&x:S)fscanf(f,"%lf",&x);for(auto&x:R)fscanf(f,"%lf",&x);
 int m;fscanf(f,"%d",&m);vector<vector<int>> pred(n);for(int i=0;i<m;i++){int a,b;fscanf(f,"%d %d",&a,&b);pred[b-1].push_back(a-1);}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 vector<int> p(n);f=fopen(argv[2],"r");for(int i=0;i<n;i++){fscanf(f,"%d",&p[i]);p[i]--;}fclose(f);
 int M=argc>3?atoi(argv[3]):12,ST=argc>4?atoi(argv[4]):M/2;if(M>n)M=n;
 double G,E,C;
 auto build=[&](){G=E=0;C=0;double po=0;for(int k=0;k<n;k++){C+=pin[p[k]]*(L0+po)+pout[p[k]]*o[p[k]];po+=o[p[k]];if(k){G+=S[(size_t)p[k-1]*n+p[k]];E+=R[(size_t)p[k-1]*n+p[k]];}}};
 auto obj=[&](){return log(Q+G)-C/B-.002*E;};
 build();const double start=obj();fprintf(stderr,"start obj %.6f score %.4f C/B %.4f\n",start,100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B-.002*E),C/B);
 const int FULL=1<<M;vector<float> dp((size_t)FULL*M);vector<signed char> par((size_t)FULL*M);vector<double> so(FULL);
 int pass=0;long long wins=0;
 while(true){bool any=false;pass++;
  for(int a=0;a+M<=n;a+=ST){ if(a+M+ST>n&&a+M<n){} 
   const double gs=1.0/(Q+G);int id[32];for(int k=0;k<M;k++)id[k]=p[a+k];
   const int prv=a?p[a-1]:-1,nxt=a+M<n?p[a+M]:-1;
   // link weight w(u,v)
   static double w[32][32],wi[32],wo[32];int pm[32];
   for(int i=0;i<M;i++){for(int j=0;j<M;j++)w[i][j]=i==j?0:gs*S[(size_t)id[i]*n+id[j]]-.002*R[(size_t)id[i]*n+id[j]];
    wi[i]=prv<0?0:gs*S[(size_t)prv*n+id[i]]-.002*R[(size_t)prv*n+id[i]];wo[i]=nxt<0?0:gs*S[(size_t)id[i]*n+nxt]-.002*R[(size_t)id[i]*n+nxt];
    pm[i]=0;for(int u:pred[id[i]])for(int j=0;j<M;j++)if(id[j]==u)pm[i]|=1<<j;}
   so[0]=0;for(int ms=1;ms<FULL;ms++){int b=__builtin_ctz(ms);so[ms]=so[ms&(ms-1)]+o[id[b]];}
   const float NEG=-1e30f;fill(dp.begin(),dp.end(),NEG);
   for(int i=0;i<M;i++){if(a<l[id[i]]||a>r[id[i]]||pm[i])continue;dp[(size_t)(1<<i)*M+i]=(float)wi[i];par[(size_t)(1<<i)*M+i]=-1;}
   for(int ms=1;ms<FULL;ms++){const int pos=a+__builtin_popcount(ms);const float*row=&dp[(size_t)ms*M];
    for(int v=0;v<M;v++){if((ms>>v)&1)continue;if(pos<l[id[v]]||pos>r[id[v]])continue;if((pm[v]&ms)!=pm[v])continue;
     const double cst=pin[id[v]]*so[ms]/B;float best=NEG;int bu=-1;
     for(int u=0;u<M;u++){if(!((ms>>u)&1))continue;const float c=row[u];if(c<=NEG)continue;const float t=c+(float)w[u][v];if(t>best){best=t;bu=u;}}
     if(bu<0)continue;const size_t ix=(size_t)(ms|1<<v)*M+v;dp[ix]=best-(float)cst;par[ix]=(signed char)bu;}}
   float best=NEG;int bl=-1;for(int u=0;u<M;u++){const float c=dp[(size_t)(FULL-1)*M+u];if(c<=NEG)continue;const float t=c+(float)wo[u];if(t>best){best=t;bl=u;}}
   if(bl<0)continue;
   int seq[32];int ms=FULL-1,u=bl;for(int k=M-1;k>=0;k--){seq[k]=u;const int pu=par[(size_t)ms*M+u];ms^=1<<u;u=pu;}
   bool same=true;for(int k=0;k<M;k++)if(id[seq[k]]!=p[a+k])same=false;if(same)continue;
   const double o0=obj(),G0=G,E0=E,C0=C;vector<int> sv(p.begin()+a,p.begin()+a+M);
   for(int k=0;k<M;k++)p[a+k]=id[seq[k]];build();
   if(C<=B&&obj()>o0+1e-11){any=true;wins++;}else{copy(sv.begin(),sv.end(),p.begin()+a);G=G0;E=E0;C=C0;}
  }
  fprintf(stderr,"pass %d: obj %.6f (+%.4f%%) wins %lld\n",pass,obj(),100*(obj()-start),wins);
  if(!any||pass>=20)break;}
 build();fprintf(stderr,"final obj %.6f (+%.4f%%) score %.4f C/B %.4f\n",obj(),100*(obj()-start),100*(Q+G)/(Q+100.0*(n-1))*exp(-C/B-.002*E),C/B);
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');
}

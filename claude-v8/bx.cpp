// bx: complete adjacent-block-exchange descent (true objective). usage: bx instance order  [env BX_W span, BX_SEC]
#include <bits/stdc++.h>
#include <cmath>
#include <chrono>
using namespace std;typedef long long ll;
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");int n;ll L,B;fscanf(f,"%d %lld %lld",&n,&L,&B);
 vector<double>q(n);vector<ll>o(n),pin(n),pout(n);double Q=0;for(int i=0;i<n;i++){fscanf(f,"%lf %lld %lld %lld",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
 vector<float>S((size_t)n*n),R((size_t)n*n);for(auto&x:S)fscanf(f,"%f",&x);for(auto&x:R)fscanf(f,"%f",&x);
 int m;fscanf(f,"%d",&m);vector<vector<int>>out(n),in(n);for(int k=0,u,v;k<m;k++){fscanf(f,"%d %d",&u,&v);u--;v--;out[u].push_back(v);in[v].push_back(u);}
 vector<int>l(n),r(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;}fclose(f);
 vector<int>p(n);{FILE*g=fopen(argv[2],"r");for(int i=0;i<n;i++){fscanf(g,"%d",&p[i]);p[i]--;}fclose(g);}
 int W=getenv("BX_W")?atoi(getenv("BX_W")):n;double SEC=getenv("BX_SEC")?atof(getenv("BX_SEC")):20;
 auto t0=chrono::steady_clock::now();auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
 vector<int>pos(n);vector<ll>PO(n+1),PP(n+1);double G=0,E=0;ll C=0;
 auto rebuild=[&](){G=E=0;C=0;ll T=L;for(int k=0;k<n;k++){int u=p[k];pos[u]=k;PO[k+1]=PO[k]+o[u];PP[k+1]=PP[k]+pin[u];C+=pin[u]*T+pout[u]*o[u];T+=o[u];if(k){G+=S[(size_t)p[k-1]*n+u];E+=R[(size_t)p[k-1]*n+u];}}};
 rebuild();double U=Q+100.0*(n-1);auto score=[&]{return 100*(Q+G)/U*exp(-double(C)/B-.002*E);};
 fprintf(stderr,"start %.4f C/B %.4f\n",score(),double(C)/B);
 auto sv=[&](int a,int b){return (a<0||b<0)?0.0:(double)S[(size_t)a*n+b];};auto rv=[&](int a,int b){return (a<0||b<0)?0.0:(double)R[(size_t)a*n+b];};
 auto at=[&](int k){return (k<0||k>=n)?-1:p[k];};
 vector<char>mark(n+1,0);vector<int>marked;long long evals=0;int moves=0,sweeps=0;bool improved=true;
 while(improved&&el()<SEC){improved=false;sweeps++;
  for(int a=0;a<n-1&&el()<SEC;a++){
   bool again=true;
   while(again){again=false;
    for(int t:marked)mark[t]=0;marked.clear();
    int x=at(a-1),af=p[a];int shiftA=INT_MAX;double inv=1.0/(Q+G);
    for(int b=a+1;b<n&&b-a<=W;b++){
     int al=p[b-1];shiftA=min(shiftA,r[al]-(b-1));if(shiftA<=0)break;
     for(int v:out[al])if(!mark[pos[v]]){mark[pos[v]]=1;marked.push_back(pos[v]);}
     ll oa=PO[b]-PO[a],pa=PP[b]-PP[a];int bf=p[b];
     double base=sv(x,bf)-sv(x,af)-sv(al,bf),baseR=rv(x,bf)-rv(x,af)-rv(al,bf);
     int cmax=min(n,min(b+shiftA,a+2*W));
     for(int c=b+1;c<=cmax;c++){
      int bl=p[c-1];if(mark[c-1])break;if(c-1-l[bl]<b-a)break;
      int y=at(c);evals++;
      double dG=base+sv(bl,af)+sv(al,y)-sv(bl,y),dE=baseR+rv(bl,af)+rv(al,y)-rv(bl,y);
      ll dC=(PO[c]-PO[b])*pa-oa*(PP[c]-PP[b]);
      double lin=dG*inv-.002*dE-double(dC)/B;if(lin<=1e-12)continue;
      double ex=log1p(dG*inv)-.002*dE-double(dC)/B;if(ex<=1e-12||C+dC>B)continue;
      rotate(p.begin()+a,p.begin()+b,p.begin()+c);G+=dG;E+=dE;C+=dC;
      for(int k=a;k<c;k++){int u=p[k];pos[u]=k;PO[k+1]=PO[k]+o[u];PP[k+1]=PP[k]+pin[u];}
      moves++;improved=true;again=true;break;
     }
     if(again)break;
    }
   }
  }
 }
 // verify
 {double g0=G,e0=E;ll c0=C;rebuild();if(fabs(g0-G)>1e-3||fabs(e0-E)>1e-6||c0!=C)fprintf(stderr,"MISMATCH\n");
  for(int u=0;u<n;u++){if(pos[u]<l[u]||pos[u]>r[u])fprintf(stderr,"WINDOW VIOLATION\n");for(int v:out[u])if(pos[u]>=pos[v])fprintf(stderr,"PREC VIOLATION\n");}}
 fprintf(stderr,"end %.4f C/B %.4f moves %d sweeps %d evals %lld sec %.2f\n",score(),double(C)/B,moves,sweeps,evals,el());
 for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1<n?' ':'\n');
}

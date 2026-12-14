// ub INSTANCE ORDER : provable upper bound on points (tangent-linearised log + assignment relaxation of links + Smith minimum of cost)
#include <bits/stdc++.h>
using namespace std;typedef long long ll;
int n;ll L0,Bb;double Q;vector<ll>o,pin,pout;vector<double>S,R;
vector<int> hung(const vector<double>&a,int m){vector<double>u(m+1),v(m+1);vector<int>p(m+1),way(m+1);
 for(int i=1;i<=m;i++){p[0]=i;int j0=0;vector<double>minv(m+1,1e18);vector<char>used(m+1,0);
  do{used[j0]=1;int i0=p[j0],j1=0;double d=1e18;for(int j=1;j<=m;j++)if(!used[j]){double c=a[(size_t)(i0-1)*m+j-1]-u[i0]-v[j];if(c<minv[j]){minv[j]=c;way[j]=j0;}if(minv[j]<d){d=minv[j];j1=j;}}
   for(int j=0;j<=m;j++)if(used[j]){u[p[j]]+=d;v[j]-=d;}else minv[j]-=d;j0=j1;}while(p[j0]!=0);
  do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);}
 vector<int>r(m);for(int j=1;j<=m;j++)r[p[j]-1]=j-1;return r;}
double costOf(const vector<int>&p){ll t=L0;double c=0;for(int x:p){c+=(double)pin[x]*t+(double)pout[x]*o[x];t+=o[x];}return c;}
int main(int argc,char**argv){FILE*fi=fopen(argv[1],"r");fscanf(fi,"%d %lld %lld",&n,&L0,&Bb);o.resize(n);pin.resize(n);pout.resize(n);Q=0;
 for(int i=0;i<n;i++){double q;fscanf(fi,"%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}S.resize((size_t)n*n);R.resize((size_t)n*n);
 for(auto&x:S)fscanf(fi,"%lf",&x);for(auto&x:R)fscanf(fi,"%lf",&x);int me;fscanf(fi,"%d",&me);vector<pair<int,int>>Ed(me);for(auto&e:Ed){fscanf(fi,"%d %d",&e.first,&e.second);e.first--;e.second--;}
 vector<int>lw(n),rw(n);for(int i=0;i<n;i++){fscanf(fi,"%d %d",&lw[i],&rw[i]);lw[i]--;rw[i]--;}fclose(fi);
 // transitive precedence closure (bitsets)
 vector<vector<char>>reach(n,vector<char>(n,0));{vector<vector<int>>ad(n);for(auto&e:Ed)ad[e.first].push_back(e.second);for(int s0=0;s0<n;s0++){vector<int>st{s0};while(!st.empty()){int x=st.back();st.pop_back();for(int y:ad[x])if(!reach[s0][y]){reach[s0][y]=1;st.push_back(y);}}}}
 int MODE=getenv("MODE")?atoi(getenv("MODE")):2;
 vector<int>p(n);{FILE*f=fopen(argv[2],"r");for(int k=0;k<n;k++){fscanf(f,"%d",&p[k]);p[k]--;}fclose(f);}
 double U=Q+100.0*(n-1),G=0,E=0;for(int k=0;k+1<n;k++){G+=S[(size_t)p[k]*n+p[k+1]];E+=R[(size_t)p[k]*n+p[k+1]];}
 double C=costOf(p),B=Bb;double champ=100*(Q+G)/U*exp(-C/B-.002*E);
 vector<int>sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){return (double)o[a]*pin[b]<(double)o[b]*pin[a];});double Cmin=costOf(sm);vector<int>srk(n);for(int k=0;k<n;k++)srk[sm[k]]=k;
 int m=n+1;double best=1e18,bG=0,bE=0,bGlam=0;
 for(double f:{0.98,1.0,1.02,1.04,1.06,1.08}){double G0=G*f,lam=1.0/(Q+G0);vector<double>a((size_t)m*m,0);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(i==j){a[(size_t)i*m+j]=1e9;continue;}double v=lam*S[(size_t)i*n+j]-.002*R[(size_t)i*n+j];
   double al=MODE>=3?0.5:1.0;if(MODE>=1&&srk[j]<srk[i])v-=al*fabs((double)o[i]*pin[j]-(double)o[j]*pin[i])/B;
   if(MODE>=3){int lo=min(srk[i],srk[j]),hi=max(srk[i],srk[j]);double bt=0;for(int r=lo+1;r<hi;r++){int k=sm[r];bt+=min(fabs((double)o[k]*pin[i]-(double)o[i]*pin[k]),fabs((double)o[k]*pin[j]-(double)o[j]*pin[k]));}v-=0.25*bt/B;}
   if(MODE>=2){bool ok=max(lw[i],lw[j]-1)<=min(rw[i],rw[j]-1);if(reach[j][i])ok=false;if(!ok){a[(size_t)i*m+j]=1e9;continue;}}
   a[(size_t)i*m+j]=-v;}
  a[(size_t)n*m+n]=1e9;if(MODE>=2)for(int i=0;i<n;i++){if(lw[i]>0)a[(size_t)n*m+i]=1e9;if(rw[i]<n-1)a[(size_t)i*m+n]=1e9;}vector<int>as=hung(a,m);double ap=0,gs=0,es=0;for(int i=0;i<n;i++){int j=as[i];if(j<n){ap+=-a[(size_t)i*m+j];gs+=S[(size_t)i*n+j];es+=R[(size_t)i*n+j];}}
  double ub=log(Q+G0)-lam*G0+ap-Cmin/B;if(ub<best){best=ub;bG=gs;bE=es;}}
 double ubp=100/U*exp(best);
 printf("%s n %d champ %.4f UB %.4f ratio %.4f | G/link %.1f vs AP %.1f | E %.1f vs AP %.1f | C/B %.4f vs Smith %.4f\n",argv[1],n,champ,ubp,ubp/champ,G/(n-1),bG/(n-1),E,bE,C/B,Cmin/B);}

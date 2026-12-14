// drv.cpp: standalone driver for hbLS variants. -DFN="file.h". env LS_SEC (default 4.75), ROUTE_SEED
#include <bits/stdc++.h>
#include <sys/resource.h>
using namespace std;
#include FN
#define ENVD(k,v) if(getenv("LX_" #k))lx.k=atof(getenv("LX_" #k));
static double cpu(){struct rusage u;getrusage(RUSAGE_SELF,&u);return u.ru_utime.tv_sec+u.ru_utime.tv_usec*1e-6+u.ru_stime.tv_sec+u.ru_stime.tv_usec*1e-6;}
int main(){ENVD(FIN,0)ENVD(T0,0)ENVD(T1,0)ENVD(PG,0)ENVD(PM,0)ENVD(PS,0)ENVD(PE,0)ENVD(CM,0)ENVD(DM,0)ENVD(LM,0)ENVD(K,0)ENVD(BD,0)ENVD(TK,0)ENVD(ML,0)ENVD(MN,0)double lim=getenv("LS_SEC")?atof(getenv("LS_SEC")):4.75;
 int n;long long L,B;scanf("%d %lld %lld",&n,&L,&B);vector<long long> o(n),pin(n),pout(n);double Q=0;
 for(int i=0;i<n;i++){double q;scanf("%lf %lld %lld %lld",&q,&o[i],&pin[i],&pout[i]);Q+=q;}
 vector<vector<double>> S(n,vector<double>(n)),R=S;for(auto&r:S)for(auto&x:r)scanf("%lf",&x);for(auto&r:R)for(auto&x:r)scanf("%lf",&x);
 int m;scanf("%d",&m);vector<vector<int>> out(n),in(n);for(int k=0;k<m;k++){int u,v;scanf("%d %d",&u,&v);u--;v--;out[u].push_back(v);in[v].push_back(u);}
 vector<int> l(n),r(n);for(int i=0;i<n;i++){scanf("%d %d",&l[i],&r[i]);l[i]--;r[i]--;}
 vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}
 for(int t=0;t<n;t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
 for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);
 for(int t=n-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
 vector<int> p;vector<bool> used(n);
 for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&o[u]*pin[a]<o[a]*pin[u])))a=u;used[a]=true;p.push_back(a);}
 if(getenv("LS_INIT")){FILE*f=fopen(getenv("LS_INIT"),"r");if(f){for(int k=0;k<n;k++){int v;if(fscanf(f,"%d",&v)==1)p[k]=v-1;}fclose(f);}}
 double CLK=getenv("ROUTE_CLOCK")?atof(getenv("ROUTE_CLOCK")):1.0;std::function<double()> el=[&](){return CLK*cpu();};
 unsigned long long sd=getenv("ROUTE_SEED")?strtoull(getenv("ROUTE_SEED"),nullptr,10):2291ULL;
 auto obj=[&](const vector<int>&q){double G=0,E=0,C=0,ctx=L;for(int k=0;k<n;k++){C+=pin[q[k]]*ctx+(double)pout[q[k]]*o[q[k]];ctx+=o[q[k]];if(k){G+=S[q[k-1]][q[k]];E+=R[q[k-1]][q[k]];}}return C>B?-1e300:log(Q+G)-C/B-.002*E;};
 double F1=getenv("BB_F1")?atof(getenv("BB_F1")):.35,F2=getenv("BB_F2")?atof(getenv("BB_F2")):.7;double L3=lim-.02;
 vector<int> A=lsxRun(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,el,L3*F1,sd,p);
 vector<int> Bv=lsxRun(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,el,L3*F2,sd+7777,p);
 if(A.empty())A=p;if(Bv.empty())Bv=p;double oa=obj(A),ob=obj(Bv);
 vector<int> nx(n,-1);for(int k=0;k+1<n;k++)nx[Bv[k]]=Bv[k+1];gLock.assign(n,-1);int nl=0;for(int k=0;k+1<n;k++)if(nx[A[k]]==A[k+1]){gLock[A[k]]=A[k+1];nl++;}
 if(getenv("BB_NOLOCK"))gLock.clear();
 lx.T0=getenv("BB_T0")?atof(getenv("BB_T0")):lx.T0;lx.T1=getenv("BB_T1")?atof(getenv("BB_T1")):lx.T1;
 vector<int> st0=oa>=ob?A:Bv;vector<int> hb=lsxRun(n,L,B,Q,o,pin,pout,S,R,out,in,l,r,el,L3,sd+999,st0);
 fprintf(stderr,"A %.6f B %.6f locked %d final %.6f\n",oa,ob,nl,hb.empty()?0:obj(hb));if(!hb.empty()&&obj(hb)<max(oa,ob))hb=oa>=ob?A:Bv;
 if(hb.empty()){fprintf(stderr,"empty\n");hb=p;}fprintf(stderr,"it %lld H %lld/%lld G %lld/%lld S %lld/%lld E %lld/%lld F %lld/%lld\n",lxIt,lxAcc[0],lxCnt[0],lxAcc[1],lxCnt[1],lxAcc[2],lxCnt[2],lxAcc[3],lxCnt[3],lxAcc[4],lxCnt[4]);
 for(int k=0;k<n;k++)printf("%d%c",hb[k]+1,k+1==n?'\n':' ');}

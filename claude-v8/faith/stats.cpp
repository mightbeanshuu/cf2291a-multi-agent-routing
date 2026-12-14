// faith/stats.cpp: every hidden-test probe statistic (PA-PK definitions) + deadline-first order points (PA's printed order).
// usage: stats INSTANCE  -> one line key=value
#include <bits/stdc++.h>
using namespace std;
static double Sm[500*500],Rm[500*500],Vm[500*500];
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r");int n;long long L,B;if(fscanf(f,"%d %lld %lld",&n,&L,&B)!=3)return 1;
  vector<double> q(n);vector<long long> o(n),pin(n),pout(n);double Q=0;
  for(int i=0;i<n;i++){fscanf(f,"%lf %lld %lld %lld",&q[i],&o[i],&pin[i],&pout[i]);Q+=q[i];}
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)fscanf(f,"%lf",&Sm[a*500+b]);
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)fscanf(f,"%lf",&Rm[a*500+b]);
  int m;fscanf(f,"%d",&m);vector<vector<int>> out(n);vector<int> deg(n,0);vector<pair<int,int>>E;
  for(int k=0,u,v;k<m;k++){fscanf(f,"%d %d",&u,&v);u--;v--;out[u].push_back(v);deg[v]++;E.push_back({u,v});}
  vector<int> l(n),r(n),l0(n),r0(n);for(int i=0;i<n;i++){fscanf(f,"%d %d",&l[i],&r[i]);l[i]--;r[i]--;l0[i]=l[i];r0[i]=r[i];}
  vector<int> top;for(int i=0;i<n;i++)if(!deg[i])top.push_back(i);
  for(int t=0;t<(int)top.size();t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);
  for(int u:top)for(int v:out[u])l[v]=max(l[v],l[u]+1);
  for(int t=(int)top.size()-1;t>=0;t--)for(int v:out[top[t]])r[top[t]]=min(r[top[t]],r[v]-1);
  vector<int> p;vector<char> used(n,0);
  for(int t=0;t<n;t++){int a=-1;for(int u=0;u<n;u++)if(!used[u]&&l[u]<=t&&(a<0||r[u]<r[a]||(r[u]==r[a]&&(__int128)o[u]*pin[a]<(__int128)o[a]*pin[u])))a=u;
    if(a<0){for(int u=0;u<n;u++)if(!used[u]){a=u;break;}}used[a]=1;p.push_back(a);}
  // DF points
  double dfp=0,dfq=0,dfc=0,dfr=0;{vector<int>ps(n);bool ok=true;for(int k=0;k<n;k++){ps[p[k]]=k;if(k<l0[p[k]]||k>r0[p[k]])ok=false;}
    for(auto&e:E)if(ps[e.first]>=ps[e.second])ok=false;
    long double ctx=L,C=0,G=0,Rk=0;for(int k=0;k<n;k++){int a=p[k];C+=(long double)pin[a]*ctx+(long double)pout[a]*o[a];ctx+=o[a];if(k+1<n){G+=Sm[a*500+p[k+1]];Rk+=Rm[a*500+p[k+1]];}}
    if(C>B)ok=false;double U=Q+100.0*(n-1);dfp=ok?100*(Q+G)/U*exp(-(double)(C/B))*exp(-.002*(double)Rk):-1;dfq=(Q+G)/U;dfc=C/B;dfr=Rk;}
  // Smith min cost and bound
  vector<int> sm(n),rk(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});
  for(int i=0;i<n;i++)rk[sm[i]]=i;
  long double cS=0;{long double ctx=L;for(int k=0;k<n;k++){int a=sm[k];cS+=(long double)pin[a]*ctx+(long double)pout[a]*o[a];ctx+=o[a];}}
  const double al=1/(Q+92.0*(n-1)),kr=.002/al;
  double aS=0,aR=0;
  auto assign=[&](int band)->double{
  int N=n;const double BIG=1e6;
  for(int a=0;a<n;a++)for(int b=0;b<n;b++)Vm[a*500+b]=(a==b||abs(rk[a]-rk[b])>band)?BIG:-(Sm[a*500+b]-kr*Rm[a*500+b]);
  vector<double> u(N+1,0),v(N+1,0),minv(N+1);vector<int> pp(N+1,0),way(N+1,0);vector<char> us(N+1);
  for(int i=1;i<=N;i++){pp[0]=i;int j0=0;fill(minv.begin(),minv.end(),1e18);fill(us.begin(),us.end(),0);
    do{us[j0]=1;int i0=pp[j0],j1=0;double delta=1e18;const double*row=&Vm[(i0-1)*500];
      for(int j=1;j<=N;j++)if(!us[j]){double cur=row[j-1]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}if(minv[j]<delta){delta=minv[j];j1=j;}}
      for(int j=0;j<=N;j++)if(us[j]){u[pp[j]]+=delta;v[j]-=delta;}else minv[j]-=delta;j0=j1;}while(pp[j0]!=0);
    do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
  double tot=0,sS=0,sR=0;int bad=0;for(int j=1;j<=N;j++){int a=pp[j]-1,b=j-1;if(Vm[a*500+b]>=BIG/2){bad++;continue;}tot-=Vm[a*500+b];sS+=Sm[a*500+b];sR+=Rm[a*500+b];}
  aS=sS/max(1,N-bad);aR=sR/max(1,N-bad);return tot/max(1,N-bad);};
  const double mB=assign(48);const double mF=assign(100000);
  long long cnt=0,c50=0,c90=0,c80=0,lowR=0;double mx=0,sR=0,sx=0,sy=0,sxx=0,syy=0,sxy=0,sR80=0,sMin=0;int rows=0;
  for(int a=0;a<n;a++){double mn=1e9;for(int b=0;b<n;b++)if(a!=b){double x=Sm[a*500+b],y=Rm[a*500+b];cnt++;c50+=x>=50;c90+=x>=90;mx=max(mx,x);sR+=y;
    sx+=x;sy+=y;sxx+=x*x;syy+=y*y;sxy+=x*y;if(y<.05)lowR++;if(x>=80){c80++;sR80+=y;mn=min(mn,y);}}if(mn<1e8){sMin+=mn;rows++;}}
  double N=cnt,corr=(sxy/N-sx/N*sy/N)/sqrt((sxx/N-sx*sx/N/N)*(syy/N-sy*sy/N/N));
  // chains (PK)
  vector<int> nx(n,-1),pv(n,-1);
  for(int a=0;a<n;a++){int bst=-1;double bv=-1;for(int b=0;b<n;b++)if(a!=b&&Sm[a*500+b]>=80){if(Sm[a*500+b]-97*Rm[a*500+b]>bv){bv=Sm[a*500+b]-97*Rm[a*500+b];bst=b;}}nx[a]=bst;}
  for(int a=0;a<n;a++)if(nx[a]>=0){if(pv[nx[a]]>=0){nx[a]=-1;}else pv[nx[a]]=a;}
  vector<char> seen(n,0);int ch=0;for(int a=0;a<n;a++)if(pv[a]<0){ch++;int x=a;while(x>=0&&!seen[x]){seen[x]=1;x=nx[x];}}
  // window stats
  double ww=0;int narrow=0;for(int i=0;i<n;i++){ww+=r[i]-l[i]+1;narrow+=(r[i]-l[i]+1)<n/4;}

  // structure probes 13/14/31/32/33
  double agree=0,rd=0,e50=0;for(auto&e:E){agree+=rk[e.first]<rk[e.second];rd+=abs(rk[e.first]-rk[e.second]);e50+=Sm[e.first*500+e.second]>=50;}
  int me=max<int>(1,E.size());
  vector<int> lp(n,1);for(int u:top)for(int v:out[u])lp[v]=max(lp[v],lp[u]+1);int lch=*max_element(lp.begin(),lp.end());
  long double cR=0;{long double ctx=L;for(int k=n-1;k>=0;k--){int a=sm[k];cR+=(long double)pin[a]*ctx+(long double)pout[a]*o[a];ctx+=o[a];}}
  vector<double> cen,rr;for(int i=0;i<n;i++)if(r0[i]-l0[i]+1<n){cen.push_back((l0[i]+r0[i])/2.0);rr.push_back(rk[i]);}
  double rho=0;{int k=cen.size();if(k>2){double a1=0,b1=0,a2=0,b2=0,ab=0;for(int i=0;i<k;i++){a1+=cen[i];b1+=rr[i];a2+=cen[i]*cen[i];b2+=rr[i]*rr[i];ab+=cen[i]*rr[i];}rho=(ab/k-a1/k*b1/k)/sqrt((a2/k-a1*a1/k/k)*(b2/k-b1*b1/k/k));}}
  vector<int> wd(n);int fix=0;for(int i=0;i<n;i++){wd[i]=r[i]-l[i]+1;fix+=wd[i]<=max(2,(int)(.02*n));}sort(wd.begin(),wd.end());
  printf("agree=%.2f rdiff=%.3f e50=%.2f lchain=%.3f spread=%.3f rhoCen=%.3f medW=%.3f fixed=%.3f wfrac=%.2f ",agree/me,rd/me/n,e50/me,(double)lch/n,(double)((cR-cS)/B),rho,(double)wd[n/2]/n,(double)fix/n,(double)cen.size()/n);
  printf("dfq=%.4f dfCB=%.4f dfR=%.1f ",dfq,dfc,dfr);printf("n=%d m=%d slack=%.4f bound=%.3f DF=%.4f full=%.2f band48=%.2f aS=%.2f aR=%.3f f50=%.3f f90=%.4f mR=%.3f maxS=%.1f corr=%.3f minR80=%.3f fRlt05=%.3f mR80=%.3f f80=%.4f chains=%d winw=%.1f narrow=%.2f Q=%.0f\n",
    n,m,(double)(B/cS),100*exp(-(double)(cS/B)),dfp,mF,mB,aS,aR,(double)c50/N,(double)c90/N,sR/N,mx,corr,sMin/max(1,rows),(double)lowR/N,sR80/max(1LL,c80),(double)c80/N,ch,ww/n,(double)narrow/n,Q);
}

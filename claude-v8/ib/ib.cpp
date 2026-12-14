// ib.cpp: insertion beam (kill test). States = full orders of the same agent subset (fixed insertion order), exact partial objective
// alpha*G - .002E - C/B. Expand: insert next agent at every gap; keep top W. Windows/precedence ignored (dense m=0 kill test); output validated by scorer.
// env: W (width), ORD (0 smith,1 random,2 strong-first,3 reverse smith), ALPHA_G (Gest; default .9*100(n-1))
#include <bits/stdc++.h>
using namespace std;
int n;long long L0,B;vector<double>Q,O,pin,pout;vector<float>S,R;
int main(){scanf("%d %lld %lld",&n,&L0,&B);Q.resize(n);O.resize(n);pin.resize(n);pout.resize(n);
for(int i=0;i<n;i++)scanf("%lf %lf %lf %lf",&Q[i],&O[i],&pin[i],&pout[i]);S.resize(n*n);R.resize(n*n);
for(auto&x:S){double v;scanf("%lf",&v);x=v;}for(auto&x:R){double v;scanf("%lf",&v);x=v;}int M;scanf("%d",&M);for(int i=0;i<M;i++){int u,v;scanf("%d %d",&u,&v);}vector<int>wl(n),wr(n);for(int i=0;i<n;i++){scanf("%d %d",&wl[i],&wr[i]);wl[i]--;wr[i]--;}
int W=getenv("W")?atoi(getenv("W")):1000,ORD=getenv("ORD")?atoi(getenv("ORD")):0;double Qs=0;for(double q:Q)Qs+=q;
double Gest=getenv("GEST")?atof(getenv("GEST")):.9*100*(n-1);double al=1/(Qs+Gest),lb=.002,ib=1.0/B;
vector<int>ord(n);iota(ord.begin(),ord.end(),0);
if(ORD==0||ORD==3)sort(ord.begin(),ord.end(),[&](int a,int b){return O[a]*pin[b]<O[b]*pin[a];});
if(ORD==3)reverse(ord.begin(),ord.end());
if(ORD==1){mt19937 g(1);shuffle(ord.begin(),ord.end(),g);}
if(ORD==2){vector<double>k(n);for(int i=0;i<n;i++){vector<float>r;for(int j=0;j<n;j++)if(j!=i){r.push_back(S[i*n+j]);r.push_back(S[j*n+i]);}sort(r.rbegin(),r.rend());k[i]=r[0]+r[1];}
 sort(ord.begin(),ord.end(),[&](int a,int b){return k[a]>k[b];});}
auto w=[&](int a,int b){return al*S[a*n+b]-lb*R[a*n+b];};
// state storage: flat arrays
vector<short>cur((size_t)W*n),nxt((size_t)W*n);vector<double>val(W,0),nval(W);int cw=1;
cur[0]=ord[0];val[0]=-ib*(pin[ord[0]]*L0+pout[ord[0]]*O[ord[0]]);
struct C{double v;int s;short p;};vector<C>cand;vector<double>pO(n+1),sP(n+2);
for(int k=1;k<n;k++){int x=ord[k];cand.clear();
 for(int s=0;s<cw;s++){short*q=&cur[(size_t)s*n];pO[0]=0;for(int i=0;i<k;i++)pO[i+1]=pO[i]+O[q[i]];sP[k]=0;for(int i=k-1;i>=0;i--)sP[i]=sP[i+1]+pin[q[i]];
  for(int p=0;p<=k;p++){double dc=pin[x]*(L0+pO[p])+pout[x]*O[x]+O[x]*sP[p];double dl=0;
   if(p>0)dl+=w(q[p-1],x);if(p<k)dl+=w(x,q[p]);if(p>0&&p<k)dl-=w(q[p-1],q[p]);
   cand.push_back({val[s]+dl-ib*dc,s,(short)p});}}
 int keep=min((int)cand.size(),W);nth_element(cand.begin(),cand.begin()+keep-1,cand.end(),[](const C&a,const C&b){return a.v>b.v;});
 // dedupe-free (different parents/positions can coincide rarely); build next
 for(int j=0;j<keep;j++){const C&c=cand[j];short*q=&cur[(size_t)c.s*n];short*d=&nxt[(size_t)j*n];
  memcpy(d,q,c.p*sizeof(short));d[c.p]=x;memcpy(d+c.p+1,q+c.p,(k-c.p)*sizeof(short));nval[j]=c.v;}
 swap(cur,nxt);swap(val,nval);cw=keep;}
int b=max_element(val.begin(),val.begin()+cw)-val.begin();
for(int i=0;i<n;i++)printf("%d%c",cur[(size_t)b*n+i]+1,i+1==n?'\n':' ');
{short*q=&cur[(size_t)b*n];double G=0,E=0,C=0,T=L0;int viol=0;for(int i=0;i<n;i++){int a=q[i];C+=pin[a]*T+pout[a]*O[a];T+=O[a];if(i){G+=S[q[i-1]*n+a];E+=R[q[i-1]*n+a];}if(i<wl[a]||i>wr[a])viol++;}
double P=100*(Qs+G)/(Qs+100.0*(n-1))*exp(-C/B)*exp(-.002*E);fprintf(stderr,"P %.4f viol %d C/B %.3f G/U %.3f\n",P,viol,C/B,G/(100.0*(n-1)));}}

// lag.cpp: Lagrangian position-indexed layered DAG (Gemini #5).
// usage: lag INSTANCE REF ORDER... [writes decoded order to $LG_OUT]
// nodes (k,i), node value -c(i,k)/B with c(i,k)=pin_i*Tbar_k+O_i*Wbar_k (first-order potentials around REF), arc value alpha*S-.002R,
// 2-cycle-free backward Viterbi V[k][i] with per-agent multipliers mu (subgradient on visit counts).
// Tests: (1) Spearman correlation, per depth, between V[k][last] and the realised future value of the pool orders (states = their prefixes);
//        also against a set-aware control (sum over remaining agents of best in-link); (2) V as a decoder (dedupe + repair).
#include "common.h"
static double spearman(vector<double> a,vector<double> b){int m=a.size();if(m<3)return 0;auto rk=[&](vector<double>&v){vector<int> id(m);iota(id.begin(),id.end(),0);sort(id.begin(),id.end(),[&](int x,int y){return v[x]<v[y];});vector<double> r(m);for(int i=0;i<m;i++)r[id[i]]=i;return r;};
 vector<double> ra=rk(a),rb=rk(b);double ma=0,mb=0;for(int i=0;i<m;i++){ma+=ra[i];mb+=rb[i];}ma/=m;mb/=m;double sab=0,saa=0,sbb=0;for(int i=0;i<m;i++){sab+=(ra[i]-ma)*(rb[i]-mb);saa+=(ra[i]-ma)*(ra[i]-ma);sbb+=(rb[i]-mb)*(rb[i]-mb);}return saa>0&&sbb>0?sab/sqrt(saa*sbb):0;}
int main(int argc,char**argv){
 readInst(argv[1]);vector<int> ref=readOrder(argv[2]);vector<vector<int>> pool;for(int i=3;i<argc;i++){auto q=readOrder(argv[i]);if((int)q.size()==n&&scoreo(q)>0)pool.push_back(q);}
 Ev zr=evalo(ref);const double alpha=1.0/(Q+zr.g);auto w=[&](int a,int b){return alpha*S[(size_t)a*n+b]-.002*R[(size_t)a*n+b];};
 vector<double> Tb(n),Wb(n);{double t=L0;for(int k=0;k<n;k++){Tb[k]=t;t+=o[ref[k]];}double s=0;for(int k=n-1;k>=0;k--){Wb[k]=s;s+=pin[ref[k]];}}
 const int KC=(int)envd("LG_K",16);vector<vector<int>> cand(n);
 for(int a=0;a<n;a++){vector<int> c;for(int b=0;b<n;b++)if(b!=a)c.push_back(b);partial_sort(c.begin(),c.begin()+KC,c.end(),[&](int x,int y){return w(a,x)>w(a,y);});c.resize(KC);cand[a]=c;}
 auto node=[&](int i,int k){return -((double)pin[i]*Tb[k]+(double)o[i]*Wb[k])/B;};
 vector<double> mu(n,0);vector<float> V1((size_t)n*n),V2((size_t)n*n);vector<short> N1((size_t)n*n);
 const int IT=(int)envd("LG_IT",60);double step0=envd("LG_STEP",.002);
 vector<int> bestDec;double bestDecS=0;double bestDual=1e300,theta=envd("LG_THETA",1.0);
 double LB=0;for(int k=0;k<n;k++){LB+=node(ref[k],k);if(k)LB+=w(ref[k-1],ref[k]);}fprintf(stderr,"ref model value LB=%.5f\n",LB);
 for(int it=0;it<IT;it++){
  // backward
  for(int i=0;i<n;i++){size_t q=(size_t)(n-1)*n+i;bool ok=l[i]<=n-1&&n-1<=r[i];V1[q]=ok?node(i,n-1)-mu[i]:-1e30f;V2[q]=-1e30f;N1[q]=-1;}
  for(int k=n-2;k>=0;k--)for(int i=0;i<n;i++){size_t q=(size_t)k*n+i;if(k<l[i]||k>r[i]){V1[q]=V2[q]=-1e30f;N1[q]=-1;continue;}
   double b1=-1e30,b2=-1e30;int n1=-1;
   for(int j:cand[i]){size_t qj=(size_t)(k+1)*n+j;double vj=(N1[qj]==i)?V2[qj]:V1[qj];if(vj<-1e29)continue;double v=w(i,j)+vj;if(v>b1){b2=b1;b1=v;n1=j;}else if(v>b2)b2=v;}
   double base=node(i,k)-mu[i];V1[q]=b1>-1e29?base+b1:-1e30f;V2[q]=b2>-1e29?base+b2:-1e30f;N1[q]=n1;}
  // decode
  int s=0;for(int i=1;i<n;i++)if(V1[i]>V1[s])s=i;double dual=V1[s];for(int i=0;i<n;i++)dual+=mu[i];
  vector<int> path;vector<int> cnt(n,0);int cur=s,prev=-1;for(int k=0;k<n&&cur>=0;k++){path.push_back(cur);cnt[cur]++;size_t q=(size_t)k*n+cur;int nx=N1[q];if(prev>=0&&nx==prev){ // second best: recompute
     double b=-1e30;int bj=-1;for(int j:cand[cur]){if(j==prev)continue;size_t qj=(size_t)(k+1)*n+j;if(k+1>=n)break;double vj=(N1[qj]==cur)?V2[qj]:V1[qj];if(vj<-1e29)continue;if(w(cur,j)+vj>b){b=w(cur,j)+vj;bj=j;}}nx=bj;}
   prev=cur;cur=nx;}
  int distinct=0;for(int i=0;i<n;i++)distinct+=cnt[i]>0;
  // dedupe decode -> priority: first occurrence, missing appended by position of best V
  vector<int> prio;vector<char> seen(n,0);for(int x:path)if(!seen[x]){seen[x]=1;prio.push_back(x);}
  {vector<int> miss;for(int i=0;i<n;i++)if(!seen[i])miss.push_back(i);sort(miss.begin(),miss.end(),smithLess);// merge by smith into prio
   vector<int> m2;size_t a=0;for(int x:prio){while(a<miss.size()&&smithLess(miss[a],x)){m2.push_back(miss[a]);a++;}m2.push_back(x);}while(a<miss.size())m2.push_back(miss[a++]);prio=m2;}
  vector<int> dec=repairOrder(prio);double ds=scoreo(dec);if(ds>bestDecS){bestDecS=ds;bestDec=dec;}
  if(it%10==0||it==IT-1)fprintf(stderr,"it %d dual=%.5f distinct=%d/%d decoded=%.4f (ref %.4f)\n",it,dual,distinct,n,ds,scv(zr));
  {double g2=0;for(int i=0;i<n;i++)g2+=(double)(cnt[i]-1)*(cnt[i]-1);if(dual<bestDual)bestDual=dual;else theta*=.9;double st=g2>0?theta*(dual-LB)/g2:0;for(int i=0;i<n;i++)mu[i]+=st*(cnt[i]-1);}
 }
 // correlation test over pool prefixes
 vector<double> bestIn(n,-1e30);for(int b=0;b<n;b++)for(int a=0;a<n;a++)if(a!=b)bestIn[b]=max(bestIn[b],w(a,b));
 double sumRhoV=0,sumRhoC=0,sumRhoVC=0,sumCV=0;int nd=0;const int P=pool.size();
 for(int k=10;k<n-10;k+=max(1,n/40)){vector<double> fut(P),vv(P),ctl(P),vc(P),cv(P);
  for(int pi=0;pi<P;pi++){const auto&q=pool[pi];double T=L0;for(int h=0;h<k;h++)T+=o[q[h]];double f=0;for(int h=k;h<n;h++){f+=w(q[h-1],q[h])-(double)pin[q[h]]*T/B;T+=o[q[h]];}fut[pi]=f;
   vv[pi]=V1[(size_t)k*n+q[k-1]]-node(q[k-1],k)+mu[q[k-1]]; // future part from (k-1)->...: approx V at k-1 minus own node
   vv[pi]=V1[(size_t)(k-1)*n+q[k-1]]-(node(q[k-1],k-1)-mu[q[k-1]]);
   double c=0;vector<char> pl(n,0);for(int h=0;h<k;h++)pl[q[h]]=1;double T2=L0;for(int h=0;h<k;h++)T2+=o[q[h]];
   // set-aware control: best in-links of remaining + exact smith cost of remaining set
   vector<int> rem;for(int i=0;i<n;i++)if(!pl[i]){rem.push_back(i);c+=bestIn[i];}sort(rem.begin(),rem.end(),smithLess);double t=T2,cc=0;for(int x:rem){cc+=(double)pin[x]*t/B;t+=o[x];}ctl[pi]=c-cc;vc[pi]=vv[pi]-cc;cv[pi]=ctl[pi]+vv[pi];}
  sumRhoV+=spearman(vv,fut);sumRhoC+=spearman(ctl,fut);sumRhoVC+=spearman(vc,fut);sumCV+=spearman(cv,fut);nd++;}
 fprintf(stderr,"RESULT pool=%d depths=%d spearman V=%.3f control(set-aware)=%.3f V+smithcost(set)=%.3f control+V=%.3f | best decoded %.4f (ref %.4f, %.2f%%)\n",P,nd,sumRhoV/nd,sumRhoC/nd,sumRhoVC/nd,sumCV/nd,bestDecS,scv(zr),100*(bestDecS/scv(zr)-1));
 if(getenv("LG_OUT")&&!bestDec.empty())writeOrder(getenv("LG_OUT"),bestDec);
}

static std::vector<int> hbLS(int n,long long L0,long long Bl,double Q,const std::vector<long long>&o,const std::vector<long long>&pn,const std::vector<long long>&po,const std::vector<std::vector<double>>&S0,const std::vector<std::vector<double>>&R0,const std::vector<std::vector<int>>&sc,const std::vector<std::vector<int>>&pr,const std::vector<int>&l,const std::vector<int>&r,const std::function<double()>&el,double lim,unsigned long long sd,std::vector<int> p){
using namespace std;const double B=(double)Bl;const size_t N=n;vector<float> S(N*N),R(N*N),W(N*N);for(int a=0;a<n;a++)for(int b=0;b<n;b++){S[a*N+b]=(float)S0[a][b];R[a*N+b]=(float)R0[a][b];}
uint64_t x=88172645463325252ULL^(sd*0x9E3779B97F4A7C15ULL);auto rn=[&](){x^=x<<7;x^=x>>9;return (uint32_t)(x>>11);};auto ri=[&](int m){return (int)(((uint64_t)rn()*(uint32_t)m)>>32);};
{auto vo=[&](const vector<int>&q){vector<int> z(n);for(int k=0;k<n;k++){z[q[k]]=k;if(k<l[q[k]]||k>r[q[k]])return false;}for(int u=0;u<n;u++)for(int v:sc[u])if(z[u]>z[v])return false;return true;};
 vector<char> us(n,0);vector<int> dg(n),cn(n+1),q(n);for(int i=0;i<n;i++)dg[i]=pr[i].size();bool ok=true;
 for(int t=0;t<n&&ok;t++){int dc=-1;fill(cn.begin(),cn.end(),0);for(int u=0;u<n;u++)if(!us[u])cn[r[u]]++;int c=0;for(int d=t;d<n;d++){c+=cn[d];if(c>=d-t+1){dc=d;break;}}
  int b=-1;for(int u=0;u<n;u++)if(!us[u]&&!dg[u]&&l[u]<=t&&r[u]>=t&&(dc<0||r[u]<=dc)&&(b<0||(double)o[u]*pn[b]<(double)o[b]*pn[u]))b=u;if(b<0){ok=false;break;}us[b]=1;q[t]=b;for(int v:sc[b])dg[v]--;}
 if(ok&&vo(q))p=q;else if(!vo(p))return vector<int>();}
const int m=1;vector<int> ps(n),st(n,0);vector<double> PO(n+1,0),PP(n+1,0);double C=0,G=0,E=0;
auto rb=[&](int a,int b){for(int k=a;k<b;k++){ps[p[k]]=k;PO[k+1]=PO[k]+o[p[k]];PP[k+1]=PP[k]+pn[p[k]];}};
auto fe=[&](){C=0;G=0;E=0;for(int k=0;k<n;k++){C+=pn[p[k]]*(L0+PO[k])+po[p[k]]*o[p[k]];if(k){G+=S[p[k-1]*N+p[k]];E+=R[p[k-1]*N+p[k]];}}};
rb(0,n);fe();double Dq=0;for(int i=0;i<n;i++){float mx=0;for(int j=0;j<n;j++)if(i!=j)mx=max(mx,S[i*N+j]);Dq+=mx;}Dq=Q+.85*Dq;
auto bw=[&](){float lm=(float)(.002*Dq);for(size_t i=0;i<N*N;i++)W[i]=S[i]-lm*R[i];};bw();
auto w=[&](int a,int b){return W[a*N+b];};
const int DM=60,LM=4,K=8;vector<int> rk(n),so(n),co(N*K);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){double u=(double)o[a]*pn[b],v=(double)o[b]*pn[a];return u!=v?u<v:a<b;});for(int i=0;i<n;i++)rk[so[i]]=i;
{vector<int> id(n);for(int u=0;u<n;u++){int c=0;for(int v=0;v<n;v++)if(v!=u&&abs(rk[u]-rk[v])<=120)id[c++]=v;int k=min(K,c);partial_sort(id.begin(),id.begin()+k,id.begin()+c,[&](int a,int b){return w(u,a)>w(u,b);});for(int t=0;t<K;t++)co[u*K+t]=id[min(t,k-1)];}}
vector<float> gu(65536),lg(65536);{uint64_t y=12345;for(int i=0;i<65536;i++){y^=y<<13;y^=y>>7;y^=y<<17;double U=((y>>11)+.5)/9007199254740992.0;gu[i]=(float)(-log(-log(U)));lg[i]=(float)log((i+.5)/65536.);}}
vector<int> bs=p;double bo=C<=B?log(Q+G)-C/B-.002*E:-1e300;double T=15,kap=Dq/B;long long it=0;const double t0=el();
auto rdc=[&](int a,int b,int c){return (PO[c]-PO[b])*(PP[b]-PP[a])-(PO[b]-PO[a])*(PP[c]-PP[b]);};
auto rl=[&](int Lb,int Mb,int Rb,const vector<float>&F){int a=Lb?p[Lb-1]:-1,b1=p[Lb],b2=p[Mb-1],c1=p[Mb],c2=p[Rb-1],d=Rb<n?p[Rb]:-1;double v=(double)F[c2*N+b1]-F[b2*N+c1];if(a>=0)v+=(double)F[a*N+c1]-F[a*N+b1];if(d>=0)v+=(double)F[b2*N+d]-F[c2*N+d];return v;};
auto rf=[&](int Lb,int Mb,int Rb){int lb=Mb-Lb,lc=Rb-Mb;for(int k=Lb;k<Mb;k++)if(k+lc>r[p[k]])return false;for(int k=Mb;k<Rb;k++)if(k-lb<l[p[k]])return false;
 if(lb<=lc){for(int k=Lb;k<Mb;k++)for(int v:sc[p[k]]){int q=ps[v];if(q>=Mb&&q<Rb)return false;}}else{for(int k=Mb;k<Rb;k++)for(int v:pr[p[k]]){int q=ps[v];if(q>=Lb&&q<Mb)return false;}}return true;};
auto ap=[&](int Lb,int Mb,int Rb,double dC){G+=rl(Lb,Mb,Rb,S);E+=rl(Lb,Mb,Rb,R);C+=dC;rotate(p.begin()+Lb,p.begin()+Mb,p.begin()+Rb);rb(Lb,Rb);if(C<=B){double t=log(Q+G)-C/B-.002*E;if(t>bo){bo=t;bs=p;}}};
for(;;){if((it&255)==0){double e=el();if(e>=lim)break;double f=(e-t0)/max(1e-9,lim-t0);T=15*pow(4/15.,f);if((it&65535)==0){Dq=Q+G;bw();}kap=Dq/B;}
 it++;int len=1;while(len<LM&&(rn()&1))len++;
 if(rn()<858993459u){int u=ri(n),v=co[u*K+ri(K)];int a=ps[u],b=ps[v];if(b==a+1)continue;int Lb,Mb,Rb;bool sd2=rn()&1;
  if(b>a){if(sd2){Lb=a+1;Mb=b;Rb=min(n,b+len);}else{Lb=max(0,a-len+1);Mb=a+1;Rb=b;}}else{if(sd2){Lb=b;Mb=min(a,b+len);Rb=a+1;}else{Lb=b;Mb=max(b+1,a-len+1);Rb=a+1;}}
  if(!(Lb<Mb&&Mb<Rb))continue;double dC=rdc(Lb,Mb,Rb),d=rl(Lb,Mb,Rb,W)-kap*dC;if(d<0&&d<T*lg[rn()&65535])continue;if(!rf(Lb,Mb,Rb))continue;ap(Lb,Mb,Rb,dC);continue;}
 int i=ri(n-len+1),x1=p[i],xl=p[i+len-1],a=i?p[i-1]:-1,b=i+len<n?p[i+len]:-1;
 double rm=0;if(a>=0)rm-=w(a,x1);if(b>=0)rm-=w(xl,b);if(a>=0&&b>=0)rm+=w(a,b);
 double OX=PO[i+len]-PO[i],PX=PP[i+len]-PP[i];int lo=-n,hi=n;const int sp=(int)it;for(int k=i;k<i+len;k++){int y=p[k];lo=max(lo,l[y]-k);hi=min(hi,r[y]-k);st[y]=sp;}
 float Tf=(float)T,bv=gu[rn()&65535]*Tf;int bj=-1;double bd=0;
 {double dC=0;int jm=min(n-1,i+len-1+DM);for(int j=i+len;j<=jm;j++){int y=p[j];if(j-len<l[y])break;bool bad=false;for(int u:pr[y])if(st[u]==sp){bad=true;break;}if(bad)break;
  dC+=o[y]*PX-OX*pn[y];int s=j-len+1-i;if(s>hi)break;if(s<lo)continue;int d=j+1<n?p[j+1]:-1;double in=w(y,x1);if(d>=0)in+=w(xl,d)-w(y,d);
  float v=(float)(rm+in-kap*dC)+gu[rn()&65535]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
 {double dC=0;int jm=max(0,i-DM);for(int j=i-1;j>=jm;j--){int y=p[j];if(j+len>r[y])break;bool bad=false;for(int u:sc[y])if(st[u]==sp){bad=true;break;}if(bad)break;
  dC+=OX*pn[y]-o[y]*PX;int s=j-i;if(s<lo)break;if(s>hi)continue;int c=j?p[j-1]:-1;double in=w(xl,y);if(c>=0)in+=w(c,x1)-w(c,y);
  float v=(float)(rm+in-kap*dC)+gu[rn()&65535]*Tf;if(v>bv){bv=v;bj=j;bd=dC;}}}
 if(bj<0)continue;if(bj>=i+len)ap(i,i+len,bj+1,bd);else ap(bj,i,i+len,bd);}
(void)m;return bo>-1e299?bs:vector<int>();}

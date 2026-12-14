static std::vector<float> gQV;static double gQB=0;static int gQH=0,gQV0=0,gQLC=1;static double gQF=1,gQOff=0;static std::vector<double> gQL,gQB0L;static std::vector<int> gQP;static std::vector<float> gQRC;static int gQRM=0,gQW=0;static std::vector<double> gAPd;
static double qrSolve(int n,long long L0,long long B,const vector<ll>&o,const vector<ll>&pin,const vector<vector<double>>&S,const vector<vector<double>>&R,const vector<vector<int>>&out,const int*lt,const int*rt,double alpha,const vector<int>&ref,const vector<int>&lbo,int iters,int K,int KS,int KP,double tcap){
const auto t0=Clock::now();const int WD=(n+63)>>6;
vector<int> dg(n),tp;for(int i=0;i<n;i++)for(int v:out[i])dg[v]++;for(int i=0;i<n;i++)if(!dg[i])tp.push_back(i);for(size_t t=0;t<tp.size();t++)for(int v:out[tp[t]])if(!--dg[v])tp.push_back(v);
vector<uint64_t> rc((size_t)n*WD,0);if((int)tp.size()==n)for(int t=n-1;t>=0;t--){int u=tp[t];for(int v:out[u]){rc[(size_t)u*WD+(v>>6)]|=1ULL<<(v&63);for(int w=0;w<WD;w++)rc[(size_t)u*WD+w]|=rc[(size_t)v*WD+w];}}
auto rch=[&](int a,int b){return (rc[(size_t)a*WD+(b>>6)]>>(b&63))&1;};
vector<int> lo(n),hi(n);for(int a=0;a<n;a++){int de=0,an=0;for(int w=0;w<WD;w++)de+=__builtin_popcountll(rc[(size_t)a*WD+w]);for(int b=0;b<n;b++)an+=rch(b,a);lo[a]=max(lt[a],an);hi[a]=min(rt[a],n-1-de);if(hi[a]<lo[a]){lo[a]=lt[a];hi[a]=rt[a];}}
vector<float> w((size_t)n*n);for(int a=0;a<n;a++)for(int b=0;b<n;b++)w[(size_t)a*n+b]=(float)(alpha*S[a][b]-.002*R[a][b]);
vector<int> pr(n);for(int k=0;k<n;k++)pr[ref[k]]=k;
vector<int> sm(n);iota(sm.begin(),sm.end(),0);sort(sm.begin(),sm.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});vector<int> srk(n);for(int k=0;k<n;k++)srk[sm[k]]=k;
const int KT=K+KS+KP;vector<short> sc((size_t)n*KT,-1);vector<int> id;vector<float> hv(n);
for(int u=0;u<n;u++){id.clear();auto ok=[&](int v){if(v==u||rch(v,u))return false;if(lo[v]>hi[u]+1||hi[v]<lo[u]+1)return false;if(rch(u,v)){for(int x:out[u])if(x!=v&&rch(x,v))return false;}return true;};
for(int v=0;v<n;v++)if(ok(v)){id.push_back(v);hv[v]=w[(size_t)u*n+v];}
int kk=min(K,(int)id.size());partial_sort(id.begin(),id.begin()+kk,id.end(),[&](int p,int q){return hv[p]>hv[q];});
int c=0;short*sl=sc.data()+(size_t)u*KT;for(int i=0;i<kk;i++)sl[c++]=(short)id[i];
auto add=[&](int v){if(v<0||v>=n||!ok(v))return;for(int i=0;i<c;i++)if(sl[i]==v)return;sl[c++]=(short)v;};
for(int j=1,g=0;g<KS&&srk[u]+j<n;j++){add(sm[srk[u]+j]);g++;}for(int j=1,g=0;g<KP&&srk[u]-j>=0;j++){add(sm[srk[u]-j]);g++;}}
vector<double> scw((size_t)n*KT,0);vector<int> scn(n,0);for(int u=0;u<n;u++)for(int j=0;j<KT;j++){const int v=sc[(size_t)u*KT+j];if(v<0)break;scw[(size_t)u*KT+j]=w[(size_t)u*n+v];scn[u]=j+1;}
vector<double> Tb(n+1,0),Pa(n+1,0);for(int k=0;k<n;k++)Tb[k+1]=Tb[k]+(double)o[ref[k]];for(int k=n-1;k>=0;k--)Pa[k]=Pa[k+1]+(double)pin[ref[k]];
auto cm=[&](int v,int k){return gQF*((double)pin[v]*Tb[k]+(double)o[v]*Pa[k+1]);};
vector<double> c0(n);for(int v=0;v<n;v++)c0[v]=cm(v,pr[v]);const double iB=1.0/(double)B;
auto nodeV=[&](int v,int k){return -(cm(v,k)-c0[v])*iB;};
double lb=-1e300;if((int)lbo.size()==n){lb=0;for(int k=0;k<n;k++){lb+=nodeV(lbo[k],k);if(k)lb+=w[(size_t)lbo[k-1]*n+lbo[k]];}}
if((int)gQL.size()!=n){gQL.assign(n,0.);if(gQW&&(int)gAPd.size()==n)for(int v=0;v<n;v++)gQL[v]=-gAPd[v];}vector<double>&lam=gQL;
const double NI=-1e30;vector<double> V1((size_t)n*n),V2((size_t)n*n);vector<short> S1((size_t)n*n),S2((size_t)n*n);vector<double> c1(n),c2(n);vector<short> s1n(n);vector<int> vis(n);
double bestL=1e300,theta=getenv("QRTH")?atof(getenv("QRTH")):1.0;const int qNI=getenv("QRNI")?atoi(getenv("QRNI")):5;int noImp=0,it=0,bz0=0,bz2=0;double dpT=0;vector<double> bestV,bestLam;
auto back=[&](){for(int a=0;a<n;a++){size_t i=(size_t)(n-1)*n+a;if(lo[a]<=n-1&&n-1<=hi[a]){V1[i]=0;V2[i]=NI;}else{V1[i]=V2[i]=NI;}S1[i]=S2[i]=-1;}
for(int k=n-2;k>=0;k--){const size_t r1=(size_t)(k+1)*n,r0=(size_t)k*n;
for(int v=0;v<n;v++){if(lo[v]<=k+1&&k+1<=hi[v]&&V1[r1+v]>NI/2){const double nv=nodeV(v,k+1)-lam[v];c1[v]=V1[r1+v]+nv;c2[v]=V2[r1+v]>NI/2?V2[r1+v]+nv:NI;}else c1[v]=c2[v]=NI;s1n[v]=S1[r1+v];}
for(int a=0;a<n;a++){double b1=NI,b2=NI;int x1=-1,x2=-1;if(lo[a]<=k&&k<=hi[a]){const short*sl=sc.data()+(size_t)a*KT;const double*ww=scw.data()+(size_t)a*KT;const int ce=scn[a];
for(int j=0;j<ce;j++){const int v=sl[j];const double val=ww[j]+(s1n[v]!=a?c1[v]:c2[v]);if(val>b2){if(val>b1){b2=b1;x2=x1;b1=val;x1=v;}else{b2=val;x2=v;}}}}
if(b1<=NI/2){b1=NI;x1=-1;}if(b2<=NI/2){b2=NI;x2=-1;}V1[r0+a]=b1;V2[r0+a]=b2;S1[r0+a]=(short)x1;S2[r0+a]=(short)x2;}}
};
for(it=0;it<iters;it++){const auto d0=Clock::now();
back();
double best=NI;int a0=-1;for(int a=0;a<n;a++)if(lo[a]<=0&&V1[a]>NI/2){double v=V1[a]+nodeV(a,0)-lam[a];if(v>best){best=v;a0=a;}}
dpT+=chrono::duration<double>(Clock::now()-d0).count();
if(a0<0)break;double L=best;for(int v=0;v<n;v++)L+=lam[v];
vector<int> pth;fill(vis.begin(),vis.end(),0);{int a=a0,p=-1;for(int k=0;k<n;k++){vis[a]++;pth.push_back(a);if(k==n-1)break;const size_t i=(size_t)k*n+a;int nx=S1[i]!=p?S1[i]:S2[i];if(S1[i]==p&&p>=0&&S1[i]>=0){}if(nx<0)break;p=a;a=nx;}}
double g2=0;int z0=0,z2=0;for(int v=0;v<n;v++){double g=1-vis[v];g2+=g*g;z0+=vis[v]==0;z2+=vis[v]>1;}
if(L<bestL-1e-12){bestL=L;noImp=0;bz0=z0;bz2=z2;bestV.assign(V1.begin(),V1.end());bestLam=lam;gQP=pth;}else if(++noImp>=qNI){theta*=.5;noImp=0;}
if(gQV0)fprintf(stderr,"QRIT %d L %.6f lb %.6f zero %d multi %d theta %.4f\n",it,L,lb,z0,z2,theta);
if(g2<.5)break;
const double tgt=lb>-1e299?lb:L-1e-3*fabs(L);const double st=theta*max(1e-9,L-tgt)/g2;for(int v=0;v<n;v++)lam[v]-=st*(1-vis[v]);
if(chrono::duration<double>(Clock::now()-t0).count()>tcap){it++;break;}}
if(!bestLam.empty())gQB0L=bestLam;gQV.assign((size_t)n*n,0.f);if(!bestV.empty()){for(int k=0;k<n;k++){double mx=NI,mn=1e300;for(int a=0;a<n;a++){double v=bestV[(size_t)k*n+a];if(v>NI/2){mx=max(mx,v);mn=min(mn,v);}}if(mx<=NI/2)continue;for(int a=0;a<n;a++){double v=bestV[(size_t)k*n+a];gQV[(size_t)k*n+a]=(float)((v>NI/2?v:mn-1e-3)-mx);}}}
if(gQRM&&!bestLam.empty()){lam=bestLam;back();const double best=bestL-accumulate(lam.begin(),lam.end(),0.0);
vector<double> F1((size_t)n*n,NI),F2((size_t)n*n,NI);vector<short> P1((size_t)n*n,-1),P2((size_t)n*n,-1);
for(int a=0;a<n;a++)if(lo[a]<=0)F1[a]=nodeV(a,0)-lam[a];
for(int k=0;k<n-1;k++){const size_t r0=(size_t)k*n,r1=r0+n;for(int u=0;u<n;u++){if(F1[r0+u]<=NI/2)continue;const short*sl=sc.data()+(size_t)u*KT;const float*wr=w.data()+(size_t)u*n;
for(int j=0;j<KT;j++){const int v=sl[j];if(v<0)break;if(!(lo[v]<=k+1&&k+1<=hi[v]))continue;const double pv=P1[r0+u]!=v?F1[r0+u]:F2[r0+u];if(pv<=NI/2)continue;const double val=pv+wr[v]+nodeV(v,k+1)-lam[v];
if(val>F1[r1+v]){if(P1[r1+v]!=u){F2[r1+v]=F1[r1+v];P2[r1+v]=P1[r1+v];}F1[r1+v]=val;P1[r1+v]=(short)u;}else if(P1[r1+v]!=u&&val>F2[r1+v]){F2[r1+v]=val;P2[r1+v]=(short)u;}}}}
vector<double> qb((size_t)n*KT,NI);
for(int k=0;k<n-1;k++){const size_t r0=(size_t)k*n,r1=r0+n;for(int u=0;u<n;u++){if(F1[r0+u]<=NI/2)continue;const short*sl=sc.data()+(size_t)u*KT;const float*wr=w.data()+(size_t)u*n;
for(int j=0;j<KT;j++){const int v=sl[j];if(v<0)break;if(!(lo[v]<=k+1&&k+1<=hi[v]))continue;const double pv=P1[r0+u]!=v?F1[r0+u]:F2[r0+u];const double sv=S1[r1+v]!=u?V1[r1+v]:V2[r1+v];if(pv<=NI/2||sv<=NI/2)continue;
const double val=pv+wr[v]+nodeV(v,k+1)-lam[v]+sv;double&q=qb[(size_t)u*KT+j];if(val>q)q=val;}}}
gQRC.assign((size_t)n*n,-1.f);int cnt=0;double srm=0;for(int u=0;u<n;u++)for(int j=0;j<KT;j++){const int v=sc[(size_t)u*KT+j];if(v<0)break;const double q=qb[(size_t)u*KT+j];gQRC[(size_t)u*n+v]=q>NI/2?(float)max(0.0,best-q):1e3f;cnt++;srm+=q>NI/2?max(0.0,best-q):0;}
if(gQV0)fprintf(stderr,"QRC arcs %d mean rc %.3e (alpha %.3e)\n",cnt,srm/max(1,cnt),alpha);}
const double tt=chrono::duration<double>(Clock::now()-t0).count();
if(gQV0)fprintf(stderr,"QR n %d its %d bestL %.6f lb %.6f gap %.6f (%.2f S-units/link) zero %d multi %d dpms %.2f total %.3f KT %d\n",n,it,bestL,lb,bestL-lb,(bestL-lb)/alpha/max(1,n-1),bz0,bz2,1e3*dpT/max(1,it),tt,KT);
return bestL;}

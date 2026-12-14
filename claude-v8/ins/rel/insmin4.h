#define FR(i,a,b) for(int i=a;i<(b);i++)
typedef vector<int> VI;typedef vector<double> VD;
static VI insB(int n,ll B,double Q,const ll*o,const ll*pi,const vector<VD>&S,const vector<VD>&R,const vector<VI>&i0,const vector<VI>&u0,const int*l0,const int*r0,int md,double lam,double Ge){
VD W(n*n),WT(n*n),KK(n),KV(n),WL(n+1);const double wG=1/max(1.,Q+Ge),cB=lam/(double)B;FR(a,0,n)FR(b,0,n)WT[b*n+a]=W[a*n+b]=wG*S[a][b]-.002*R[a][b];
vector<VI> Ia=i0,Ob=u0,bL(n);VI lo(n),hi(n),dg(n),q(n),hp,rt,ps(n,-1),KG(n),pl(n);vector<ll> PO(n+1),PP(n+1);ll Pt=0;int K;
auto cmp=[&](int a,int b){return hi[a]>hi[b];};auto nx=[&](int u){int j=ps[u]+1;return j>0&&j<K?rt[j]:-1;};
auto chk=[&]()->bool{K=rt.size();int h=0,t=0;FR(u,0,n){dg[u]=Ia[u].size();lo[u]=l0[u];hi[u]=r0[u];}FR(j,1,K)dg[rt[j]]++;FR(u,0,n)if(!dg[u])q[t++]=u;
while(h<t){int u=q[h++];auto rl=[&](int v){lo[v]=max(lo[v],lo[u]+1);if(!--dg[v])q[t++]=v;};for(int v:Ob[u])rl(v);if(nx(u)>=0)rl(nx(u));}
if(t<n)return 0;for(int k=n;k--;){int u=q[k],v=nx(u);for(int w:Ob[u])hi[u]=min(hi[u],hi[w]-1);if(v>=0)hi[u]=min(hi[u],hi[v]-1);if(lo[u]>hi[u]||lo[u]>=n)return 0;}
FR(k,0,n)bL[k].clear();FR(u,0,n)bL[lo[u]].push_back(u);hp.clear();
FR(k,0,n){for(int u:bL[k]){hp.push_back(u);push_heap(hp.begin(),hp.end(),cmp);}if(hp.empty())return 0;pop_heap(hp.begin(),hp.end(),cmp);if(hi[hp.back()]<k)return 0;hp.pop_back();}return 1;};
auto rp=[&](int g){FR(j,g,(int)rt.size())ps[rt[j]]=j;};auto ae=[&](int a,int b){Ob[a].push_back(b);Ia[b].push_back(a);};
auto cw=[&](int a,int b){ae(a,b);bool z=chk();Ob[a].pop_back();Ia[b].pop_back();return z;};
if(!chk())return {};vector<pair<int,int>> ban;
FR(k,0,n){PO[0]=PP[0]=0;FR(g,0,k){PO[g+1]=PO[g]+o[rt[g]];PP[g+1]=PP[g]+pi[rt[g]];}FR(g,0,k+1)WL[g]=g>0&&g<k?W[rt[g-1]*n+rt[g]]:0;ban.clear();
for(int at=0,lx=-1;;at++){
auto st=[&](int x){int g0=0,g1=k,gb=-1,c=0;for(int u:Ia[x])if(ps[u]>=0)g0=max(g0,ps[u]+1);for(int v:Ob[x])if(ps[v]>=0)g1=min(g1,ps[v]);double v1=-1e300,v2=v1,v3=v1;
FR(g,g0,g1+1){int lf=max(lo[x],g),hf=min(hi[x],g+n-k-1);if(g>0)lf=max(lf,lo[rt[g-1]]+1);if(g<k)hf=min(hf,hi[rt[g]]-1);if(lf>hf||count(ban.begin(),ban.end(),make_pair(x,g)))continue;
double v=-WL[g]-cB*((double)pi[x]*PO[g]+(double)o[x]*(Pt-PP[g]));if(g>0)v+=WT[x*n+rt[g-1]];if(g<k)v+=W[x*n+rt[g]];c++;if(v>v1){v3=v2;v2=v1;v1=v;gb=g;}else if(v>v2){v3=v2;v2=v;}else if(v>v3)v3=v;}
KG[x]=gb;KV[x]=v1;KK[x]=gb<0?-1e300:c==1?1e100:md==0?v1-v2:(v1-v2)+(c>=3?v1-v3:v1-v2);};
if(at)st(lx);else FR(x,0,n)if(!pl[x])st(x);
int bx=-1,bg=-1;double bk=-1e300,bv=-1e300;FR(x,0,n)if(!pl[x]&&KG[x]>=0&&(KK[x]>bk||(KK[x]==bk&&KV[x]>bv))){bk=KK[x];bv=KV[x];bx=x;bg=KG[x];}
if(bx<0||at>4*n)return {};
rt.insert(rt.begin()+bg,bx);rp(bg);if(chk()){pl[bx]=1;Pt+=pi[bx];break;}rt.erase(rt.begin()+bg);ps[bx]=-1;rp(bg);lx=bx;bool le=0;
if(bg<k&&!cw(bx,rt[bg])){ae(rt[bg],bx);le=1;}
if(bg>0&&!cw(rt[bg-1],bx)){ae(bx,rt[bg-1]);le=1;}
if(!le)ban.push_back({bx,bg});chk();}}
return rt;}

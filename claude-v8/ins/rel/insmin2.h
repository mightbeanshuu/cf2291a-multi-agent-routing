static vector<int> insB(int n,ll B,double Q,const ll*o,const ll*pi,const double*S,const double*R,const vector<vector<int>>&i0,const vector<vector<int>>&u0,const int*l0,const int*r0,int md,double lam,double Ge){
vector<double> W((size_t)n*n),WT((size_t)n*n);const double wG=1/max(1.,Q+Ge),cB=lam/(double)B;for(int a=0;a<n;a++)for(int b=0;b<n;b++){double w=wG*S[a*n+b]-.002*R[a*n+b];W[a*n+b]=w;WT[b*n+a]=w;}
vector<vector<int>> Ia=i0,Ob=u0,bL(n);vector<int> lo(n),hi(n),dg(n),q(n),hp,rt,ps(n,-1),KG(n),pl(n);vector<double> KK(n),KV(n),WL(n+1);vector<ll> PO(n+1),PP(n+1);ll Pt=0;
auto cmp=[&](int a,int b){return hi[a]>hi[b];};
auto chk=[&]()->bool{int K=rt.size();for(int u=0;u<n;u++){dg[u]=Ia[u].size();lo[u]=l0[u];hi[u]=r0[u];}for(int j=1;j<K;j++)dg[rt[j]]++;int h=0,t=0;for(int u=0;u<n;u++)if(!dg[u])q[t++]=u;
while(h<t){int u=q[h++];auto rl=[&](int v){lo[v]=max(lo[v],lo[u]+1);if(!--dg[v])q[t++]=v;};for(int v:Ob[u])rl(v);if(ps[u]>=0&&ps[u]+1<K)rl(rt[ps[u]+1]);}
if(t<n)return 0;for(int k=n-1;k>=0;k--){int u=q[k];for(int v:Ob[u])hi[u]=min(hi[u],hi[v]-1);if(ps[u]>=0&&ps[u]+1<K)hi[u]=min(hi[u],hi[rt[ps[u]+1]]-1);if(lo[u]>hi[u]||lo[u]>=n)return 0;}
for(int k=0;k<n;k++)bL[k].clear();for(int u=0;u<n;u++)bL[lo[u]].push_back(u);hp.clear();
for(int k=0;k<n;k++){for(int u:bL[k]){hp.push_back(u);push_heap(hp.begin(),hp.end(),cmp);}if(hp.empty())return 0;pop_heap(hp.begin(),hp.end(),cmp);if(hi[hp.back()]<k)return 0;hp.pop_back();}return 1;};
auto ins=[&](int x,int g){rt.insert(rt.begin()+g,x);for(int j=g;j<(int)rt.size();j++)ps[rt[j]]=j;};
auto era=[&](int x,int g){rt.erase(rt.begin()+g);ps[x]=-1;for(int j=g;j<(int)rt.size();j++)ps[rt[j]]=j;};
auto cw=[&](int a,int b){Ob[a].push_back(b);Ia[b].push_back(a);bool z=chk();Ob[a].pop_back();Ia[b].pop_back();return z;};
if(!chk())return {};vector<pair<int,int>> ban;
for(int k=0;k<n;k++){PO[0]=PP[0]=0;for(int g=0;g<k;g++){PO[g+1]=PO[g]+o[rt[g]];PP[g+1]=PP[g]+pi[rt[g]];}for(int g=0;g<=k;g++)WL[g]=(g>0&&g<k)?W[rt[g-1]*n+rt[g]]:0;ban.clear();
for(int at=0,lx=-1;;at++){
auto st=[&](int x){int g0=0,g1=k;for(int u:Ia[x])if(ps[u]>=0)g0=max(g0,ps[u]+1);for(int v:Ob[x])if(ps[v]>=0)g1=min(g1,ps[v]);double v1=-1e300,v2=v1,v3=v1;int gb=-1,c=0;
for(int g=g0;g<=g1;g++){int lf=max(lo[x],g),hf=min(hi[x],g+n-k-1);if(g>0)lf=max(lf,lo[rt[g-1]]+1);if(g<k)hf=min(hf,hi[rt[g]]-1);if(lf>hf)continue;bool bn=0;for(auto&p:ban)if(p.first==x&&p.second==g)bn=1;if(bn)continue;
double v=-WL[g]-cB*((double)pi[x]*PO[g]+(double)o[x]*(Pt-PP[g]));if(g>0)v+=WT[x*n+rt[g-1]];if(g<k)v+=W[x*n+rt[g]];c++;if(v>v1){v3=v2;v2=v1;v1=v;gb=g;}else if(v>v2){v3=v2;v2=v;}else if(v>v3)v3=v;}
KG[x]=gb;KV[x]=v1;KK[x]=gb<0?-1e300:c==1?1e100:md==0?v1-v2:(v1-v2)+(c>=3?v1-v3:v1-v2);};
if(!at){for(int x=0;x<n;x++)if(!pl[x])st(x);}else st(lx);
int bx=-1,bg=-1;double bk=-1e300,bv=-1e300;for(int x=0;x<n;x++)if(!pl[x]&&KG[x]>=0&&(KK[x]>bk||(KK[x]==bk&&KV[x]>bv))){bk=KK[x];bv=KV[x];bx=x;bg=KG[x];}
if(bx<0||at>4*n)return {};
ins(bx,bg);if(chk()){pl[bx]=1;Pt+=pi[bx];break;}era(bx,bg);lx=bx;bool le=0;
if(bg<k&&!cw(bx,rt[bg])){Ob[rt[bg]].push_back(bx);Ia[bx].push_back(rt[bg]);le=1;}
if(bg>0&&!cw(rt[bg-1],bx)){Ob[bx].push_back(rt[bg-1]);Ia[rt[bg-1]].push_back(bx);le=1;}
if(!le)ban.push_back({bx,bg});chk();}}
return rt;}

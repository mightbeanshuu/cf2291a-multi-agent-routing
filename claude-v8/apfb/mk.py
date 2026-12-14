# mk.py OUT.cpp : compact/c5.cpp (= v14K1 beam) + ROUTE_CLOCK scale + AP chain-implied inversion feedback (env knobs, default OFF = c5 exactly)
# knobs: ROUTE_APFB rounds (0=off), ROUTE_APETA eta, ROUTE_APDAMP step decay per round, ROUTE_APCAP per-link cap (S-pts), ROUTE_APL max chain links,
#        ROUTE_APRC 0: reduced costs on penalised C (default), 1: on original C with new duals; ROUTE_APDIAG: stderr diagnostics
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
src=open(R+'/claude-v8/compact/c5.cpp').read()
def rep(s,a,b,cnt=1):
    assert s.count(a)==cnt,(a,s.count(a));return s.replace(a,b)
EV='#define EV(nm,d) (getenv("ROUTE_" #nm)?atof(getenv("ROUTE_" #nm)):(d))\n'
L=src.split('\n');src=L[0]+'\n'+EV+'\n'.join(L[1:])
src=rep(src,'auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return max(processCpuSeconds()-cpu0,wall*limit/wallCap);};',
 'const double CLK=EV(CLOCK,1.0);auto elapsed=[&](){double wall=chrono::duration<double>(Clock::now()-start).count();return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};')
src=rep(src,'static std::vector<float> gARC;','static std::vector<float> gARC;static std::vector<int> gAP0,gAP1,gFbB;')
# feedback block after the Hungarian, before succ/gARC
old='''vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;
gARC.assign((size_t)n*n,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++)gARC[(size_t)a*n+b]=(float)max(0.0,C[(size_t)a*N1+b]-u[a+1]-v[b+1]);'''
new='''vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;
const int FR=(int)EV(APFB,0);const bool DG=getenv("ROUTE_APDIAG")!=nullptr;vector<double> Pen;const double APCAP=EV(APCAP,50)*alpha;const int APL=(int)EV(APL,8);
auto mkS=[&](){for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;};
auto chainP=[&](vector<double>*np,double eta,double*st){vector<int> x(APL+1);for(int a=0;a<n;a++){int m=0;x[m++]=a;int y=succ[a];while(m<=APL-0&&y<n&&y!=a){x[m++]=y;y=succ[y];}
 for(int k=2;k<m;k++){const int w=x[k];const double d=((double)o[a]*pin[w]-(double)o[w]*pin[a])/(double)B;if(d<=0)continue;
  if(st){st[0]+=1;st[2]+=d/alpha;if(d/alpha>5)st[1]+=1;if(d/alpha>1)st[3]+=1;st[4]=max(st[4],d/alpha);}
  if(np)for(int q=0;q<k;q++)(*np)[x[q]]+=eta*d/k;}}};
auto apObj=[&](){double z=0;for(int a=0;a<=n;a++)z+=C[(size_t)a*N1+succ[a]];return z;};
if(DG){double st[5]={0,0,0,0,0};chainP(nullptr,0,st);int sub=0;{vector<char> vs(N1,0);for(int a=0;a<=n;a++)if(!vs[a]){sub++;int y=a;while(!vs[y]){vs[y]=1;y=succ[y];}}}
 fprintf(stderr,"APFB r0 inv %.0f exp1 %.0f exp5 %.0f maxS %.2f sumS %.1f cycles %d obj %.5f\\n",st[0],st[3],st[1],st[4],st[2],sub,apObj());}
gAP0.assign(succ.begin(),succ.end());
if(FR>0){Pen.assign((size_t)N1*N1,0);const double ETA=EV(APETA,1.0),DMP=EV(APDAMP,.6);double step=ETA;vector<double> np(n);
 for(int rd=0;rd<FR;rd++,step*=DMP){fill(np.begin(),np.end(),0.);chainP(&np,step,nullptr);vector<int> fr;
  for(int a=0;a<n;a++){if(np[a]<=0)continue;const int b=succ[a];if(b>=n)continue;const size_t e=(size_t)a*N1+b;const double add=min(np[a],APCAP-Pen[e]);if(add<=0)continue;Pen[e]+=add;C[e]+=add;
   if(C[e]-u[a+1]-v[b+1]>1e-12){pp[b+1]=0;fr.push_back(a+1);}}
  if(fr.empty())break;
  for(int i:fr){pp[0]=i;int j0=0;vector<double> mv(N1+1,1e18);vector<char> us(N1+1,0);
   do{us[j0]=1;int i0=pp[j0],j1=0;double d=1e18;const double*cr=C.data()+(size_t)(i0-1)*N1;
   for(int j=1;j<=N1;j++)if(!us[j]){double cu=cr[j-1]-u[i0]-v[j];if(cu<mv[j]){mv[j]=cu;way[j]=j0;}if(mv[j]<d){d=mv[j];j1=j;}}
   for(int j=0;j<=N1;j++)if(us[j]){u[pp[j]]+=d;v[j]-=d;}else mv[j]-=d;j0=j1;}while(pp[j0]!=0);
   do{int j1=way[j0];pp[j0]=pp[j1];j0=j1;}while(j0);}
  mkS();
  if(DG){double st[5]={0,0,0,0,0};chainP(nullptr,0,st);int ch=0;for(int a=0;a<n;a++)ch+=succ[a]!=gAP0[a];double pz=0;for(int a=0;a<n;a++)if(succ[a]<n)pz+=Pen[(size_t)a*N1+succ[a]];
   fprintf(stderr,"APFB r%d freed %d inv %.0f exp1 %.0f exp5 %.0f maxS %.2f sumS %.1f changed %d obj %.5f penOnMatch %.4f\\n",rd+1,(int)fr.size(),st[0],st[3],st[1],st[4],st[2],ch,apObj(),pz/alpha);}}}
gAP1.assign(succ.begin(),succ.end());
const bool RC1=EV(APRC,0)>0&&!Pen.empty();
gARC.assign((size_t)n*n,0);for(int a=0;a<n;a++)for(int b=0;b<n;b++)gARC[(size_t)a*n+b]=(float)max(0.0,C[(size_t)a*N1+b]-(RC1?Pen[(size_t)a*N1+b]:0.0)-u[a+1]-v[b+1]);'''
src=rep(src,old,new)
# asgnBuild timing diag
src=rep(src,'{gASM=3;gASR=.5;if(gASR>0){vector<int> sk;asgnBuild(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}',
 '{gASM=3;gASR=.5;if(gASR>0){vector<int> sk;const double ta=elapsed();asgnBuild(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);if(getenv("ROUTE_APDIAG"))fprintf(stderr,"APFB time %.4f (clocked)\\n",elapsed()-ta);}}')
src=rep(src,'fbSecUsed=elapsed()-fb0;','fbSecUsed=elapsed()-fb0;gFbB=fbBest;')
# retention diag at output
src=rep(src,'for(int k=0;k<n;k++)cout<<best[k]+1<<(k+1==n?\'\\n\':\' \');',
 '''for(int k=0;k<n;k++)cout<<best[k]+1<<(k+1==n?'\\n':' ');
if(getenv("ROUTE_APDIAG")&&(int)gAP0.size()==n+1){vector<int> nx(n,-1);for(int k=0;k+1<n;k++)nx[best[k]]=best[k+1];auto ret=[&](const vector<int>&s){int t=0,k=0;for(int a=0;a<n;a++)if(s[a]<n){t++;k+=nx[a]==s[a];}return make_pair(k,t);};
 auto r0=ret(gAP0),r1=ret(gAP1);int fb=0,fk=0;if((int)gFbB.size()==n){vector<int> nb(n,-1);for(int k=0;k+1<n;k++)nb[gFbB[k]]=gFbB[k+1];for(int a=0;a<n;a++)if(gAP1[a]<n){fb++;fk+=nb[a]==gAP1[a];}}
 fprintf(stderr,"APRET ap0 %d/%d ap1 %d/%d ap1beam %d/%d\\n",r0.first,r0.second,r1.first,r1.second,fk,fb);}''')
open(sys.argv[1],'w').write(src)

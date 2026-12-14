#!/usr/bin/env python3
"""mktr.py SRC DST : build the shadow tracer from a solver source (k1e.cpp or a variant).
Shadow orders (env ROUTE_ORACLE, ROUTE_ORACLE2) are scored at every depth of every fastBeam call WITHOUT being forced into the beam.
stderr lines: CALL, SH (per depth per shadow), BM (beam-level stats every TR_BM depths)."""
import sys
src=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global src
    assert src.count(a)==cnt,(a[:60],src.count(a))
    src=src.replace(a,b)

# 0. tracing time is excluded from the solver's clock
rep("return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap);","return CLK*max(processCpuSeconds()-cpu0-gTrCpu,(wall-gTrWall)*limit/wallCap);")
rep("static double processCpuSeconds(){return double(std::clock())/CLOCKS_PER_SEC;}","static double processCpuSeconds(){return double(std::clock())/CLOCKS_PER_SEC;}\nstatic double gTrCpu=0,gTrWall=0;\nstruct TrTimer{double c;std::chrono::steady_clock::time_point w;TrTimer():c(processCpuSeconds()),w(std::chrono::steady_clock::now()){}~TrTimer(){gTrCpu+=processCpuSeconds()-c;gTrWall+=std::chrono::duration<double>(std::chrono::steady_clock::now()-w).count();}};")
# 1. load shadows
a="vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;\nvector<long long> oR(n),pR(n),OPv(2*n);"
b=r'''vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;
const int trId=trCnt()++;
struct SHD{std::vector<int> ord,pos;uint64_t pl[8];uint64_t h;double val,val0;long long reg;int minRank,last,inb;};std::vector<SHD> shs;
{std::vector<std::string> fl;for(const char*en:{"ROUTE_ORACLE","ROUTE_ORACLE2"}){const char*of=getenv(en);if(!of)continue;std::string a(of);size_t p=0;while(p<=a.size()){size_t q=a.find(',',p);if(q==std::string::npos)q=a.size();if(q>p)fl.push_back(a.substr(p,q-p));p=q+1;}}
for(const std::string&fn:fl){SHD s;{FILE*f=fopen(fn.c_str(),"r");int x;if(f){while(fscanf(f,"%d",&x)==1)s.ord.push_back(rk[x-1]);fclose(f);}}if((int)s.ord.size()!=n)s.ord.clear();
 if(!s.ord.empty()){s.pos.assign(n,0);for(int i=0;i<n;i++)s.pos[s.ord[i]]=i;memset(s.pl,0,sizeof s.pl);for(int t=n;t<WD*64;t++)s.pl[t>>6]|=1ULL<<(t&63);for(int w=WD;w<8;w++)s.pl[w]=~0ULL;s.h=0;s.val=s.val0=0;s.reg=0;s.minRank=0;s.last=-1;s.inb=1;}shs.push_back(s);}}
const int trBM=getenv("TR_BM")?atoi(getenv("TR_BM")):0;
vector<long long> oR(n),pR(n),OPv(2*n);'''
rep(a,b)
rep('struct FBQ{int parent,t;};','static int&trCnt(){static int c=0;return c;}\nstruct FBQ{int parent,t;};')
# 2. trace after uniq truncation
a="if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}\n"
b=a+r'''{TrTimer trT;bool any=false;for(auto&s:shs)any|=!s.ord.empty();
if(k==0){static std::vector<uint64_t> sB;sB.assign((size_t)n*WD,0);for(int v=0;v<n;v++)for(int w=0;w<WD;w++){uint64_t m=predB[(size_t)v*WD+w];while(m){int u=(w<<6)+__builtin_ctzll(m);m&=m-1;sB[(size_t)u*WD+(v>>6)]|=1ULL<<(v&63);}}
 int npred=0,nopp=0,statbad=0;for(int v=0;v<n;v++)for(int u=0;u<n;u++)if((predB[(size_t)v*WD+(u>>6)]>>(u&63))&1){npred++;if(u>v)nopp++;}
 {std::vector<char> rc((size_t)n*n,0);for(int v=0;v<n;v++)for(int u=0;u<n;u++)if((predB[(size_t)v*WD+(u>>6)]>>(u&63))&1)rc[(size_t)u*n+v]=1;for(int z=0;z<n;z++)for(int a=0;a<n;a++)if(rc[(size_t)a*n+z])for(int b=0;b<n;b++)if(rc[(size_t)z*n+b])rc[(size_t)a*n+b]=1;
 auto bad=[&](int y,int x){if(rc[(size_t)x*n+y])return true;for(int z=0;z<n;z++)if(rc[(size_t)y*n+z]&&rc[(size_t)z*n+x])return true;return false;};
 if(useH)for(int x=0;x<n;x++)for(int i=0;i<HK;i++){int y=hIC[(size_t)x*HK+i];if(y>=0&&bad(y,x))statbad++;y=origOC[(size_t)x*HK+i];if(y>=0&&bad(x,y))statbad++;}}
 fprintf(stderr,"CALL %d n %d W %d D1 %d D2 %d LAM %.3f alpha %.6g steer %d HT %.2f HB %d HK %d HG %.2f AUC %.1f edges %d opp %d statbad %d\n",trId,n,W,D1,D2,LAM,alpha,(int)steer,fbHT,fbHB,fbHK,fbHG,fbAuction,npred,nopp,statbad);}
if(any||trBM){float best=-1e30f,cut=-1e30f,med=-1e30f;for(size_t i=0;i<P;i++)best=max(best,pm[i]);if((int)uniq.size()>=We){cut=1e30f;for(int id:uniq)cut=min(cut,pm[id]);}
{std::vector<float> c;for(int id:uniq)c.push_back(pm[id]);size_t md=c.size()/2;nth_element(c.begin(),c.begin()+md,c.end(),[](float a,float b){return a>b;});med=c[md];}
const double su=1.0/alpha;static std::vector<uint64_t> sBm;if(sBm.empty()){sBm.assign((size_t)n*WD,0);for(int v=0;v<n;v++)for(int w=0;w<WD;w++){uint64_t m=predB[(size_t)v*WD+w];while(m){int u=(w<<6)+__builtin_ctzll(m);m&=m-1;sBm[(size_t)u*WD+(v>>6)]|=1ULL<<(v&63);}}}
auto blk=[&](const uint64_t*pl,int x){for(int w=0;w<WD;w++)if(predB[(size_t)x*WD+w]&~pl[w])return true;return false;};
auto hasS=[&](int x){for(int w=0;w<WD;w++)if(sBm[(size_t)x*WD+w])return true;return false;};
int si=0;for(auto&s:shs){si++;if(s.ord.empty())continue;const int t=s.ord[k];std::vector<short> G(n,0);double d[2]={0,0};if(inc)fbFull(X,s.pl,s.minRank,G.data(),d);
 long long aO=0,aP=0;int cnt=0;for(int y=s.minRank;y<t;y++)if(!((s.pl[y>>6]>>(y&63))&1)){aO+=oR[y];aP+=pR[y];cnt++;}const long long reg=oR[t]*aP-pR[t]*aO;
 const double base=s.val-invB*(double)(Csm+s.reg)-pOff,link=s.last>=0?Wt[(size_t)s.last*n+t]:0.0;const double pmX=base+link-invB*(double)reg+(inc?fbHT*(d[0]+d[1])-fbHT*X.q*(double)G[t]:0.0);
 size_t better=0;if(si<=2)for(size_t i=0;i<P;i++)better+=pm[i]>pmX;
 // classes: 0 blocked, 1 blocker (has successor, not blocked), 2 free
 double cn[3]={0,0,0},ci[3]={0,0,0},co[3]={0,0,0},ri[3]={0,0,0},ro[3]={0,0,0},ri0[3]={0,0,0};int nun=0,nbw=0,carried=0,carriedB=0,maxp=-1;for(int y=0;y<n;y++)if((s.pl[y>>6]>>(y&63))&1)maxp=y;
 int inBlkSrc=0,outBlkTgt=0;
 for(int x=s.minRank;x<n;x++)if(!((s.pl[x>>6]>>(x&63))&1)){const bool b=blk(s.pl,x);const int c=b?0:(hasS(x)?1:2);nun++;if(nun<=D2&&b)nbw++;if(x<maxp){carried++;if(b)carriedB++;}
  cn[c]++;if(useH&&inc){const int ii=fbNx(s.pl,hIC.data()+(size_t)x*HK,0,HK);ci[c]+=hV[(size_t)x*H1+ii];if(ii<HK&&blk(s.pl,hIC[(size_t)x*HK+ii]))inBlkSrc++;const int j=fbNx(s.pl,hOC.data()+(size_t)x*HK,0,HK);co[c]+=(j<HK?hOV[(size_t)x*HK+j]:hOF[x])+auction[x];if(j<HK&&blk(s.pl,hOC[(size_t)x*HK+j]))outBlkTgt++;}
  const int p=s.pos[x];if(p>0){ri[c]+=Wt[(size_t)s.ord[p-1]*n+x];ri0[c]+=(steer?W0:Wt)[(size_t)s.ord[p-1]*n+x];}if(p+1<n)ro[c]+=Wt[(size_t)x*n+s.ord[p+1]];}
 const bool mb=s.minRank<n&&blk(s.pl,s.minRank);
 fprintf(stderr,"SH %d %d %d inb %d better %zu We %d P %zu cutgap %.2f bestgap %.2f spread %.2f links %.2f links0 %.2f reg %.2f Hin %.2f Hout %.2f link %.2f cnt %d minblk %d nun %d nbw %d car %d carB %d inBlk %d outBlk %d",trId,k,si,s.inb,better,We,P,(cut-pmX)*su,(best-pmX)*su,(best-med)*su,s.val*su,s.val0*su,invB*(double)s.reg*su,d[0]*su,d[1]*su,link*su,cnt,(int)mb,nun,nbw,carried,carriedB,inBlkSrc,outBlkTgt);
 for(int c=0;c<3;c++)fprintf(stderr," | %d %.2f %.2f %.2f %.2f %.2f",(int)cn[c],ci[c]*su,co[c]*su,ri[c]*su,ro[c]*su,ri0[c]*su);fprintf(stderr,"\n");}
if(trBM&&k%trBM==0&&k>0){ // beam-level stats over cur (parents of this depth)
 const int m=(int)cur.size();std::vector<char> seenL(n,0);int dl=0;double car=0,carB=0,blkW=0,mbl=0,lag=0;
 for(int i=0;i<m;i++){const St&s=cur[i];if(s.last>=0&&!seenL[s.last]){seenL[s.last]=1;dl++;}int maxp=-1;for(int w=WD-1;w>=0&&maxp<0;w--){uint64_t x=s.pl[w];if(w==WD-1&&(n&63))x&=(1ULL<<(n&63))-1;if(x)maxp=(w<<6)+63-__builtin_clzll(x);}
  int nun=0;for(int x=s.minRank;x<n;x++)if(!((s.pl[x>>6]>>(x&63))&1)){const bool b=blk(s.pl,x);nun++;if(nun<=D2&&b)blkW++;if(x<maxp){car++;if(b)carB++;}}mbl+=s.minRank<n&&blk(s.pl,s.minRank);lag+=k-s.minRank;}
 // nearest-neighbour distance and composition, sample 150 states
 std::vector<char> inc2(n,0);for(int v=0;v<n;v++){bool e=hasS(v);for(int w=0;w<WD&&!e;w++)if(predB[(size_t)v*WD+w])e=true;inc2[v]=e;}int ninc=0;for(int v=0;v<n;v++)ninc+=inc2[v];
 double nnd=0,nnE=0,nnAllE=0,bd=0,bE=0;int ns=0;const int step=max(1,m/150);
 for(int i=0;i<m;i+=step){int bj=-1,bdist=1<<30;for(int j=0;j<m;j++)if(j!=i){int dd=0;for(int w=0;w<WD;w++)dd+=__builtin_popcountll(cur[i].pl[w]^cur[j].pl[w]);if(dd<bdist||(dd==bdist&&cur[j].last==cur[i].last)){bdist=dd;bj=j;}}
  if(bj<0)continue;int e=0;for(int w=0;w<WD;w++){uint64_t x=cur[i].pl[w]^cur[bj].pl[w];while(x){int y=(w<<6)+__builtin_ctzll(x);x&=x-1;e+=inc2[y];}}ns++;nnd+=bdist;nnE+=bdist?(double)e/bdist:0;nnAllE+=(bdist>0&&e==bdist);
  int dd=0,e2=0;for(int w=0;w<WD;w++){uint64_t x=cur[i].pl[w]^cur[0].pl[w];dd+=__builtin_popcountll(x);while(x){int y=(w<<6)+__builtin_ctzll(x);x&=x-1;e2+=inc2[y];}}bd+=dd;bE+=e2;}
 fprintf(stderr,"BM %d %d m %d We %d P %zu lasts %d car %.2f carB %.2f blkW %.2f minblk %.3f lag %.2f nnd %.2f nnEfrac %.3f nnAllE %.3f d0 %.2f d0Efrac %.3f incFrac %.3f spread %.2f\n",trId,k,m,We,P,dl,car/m,carB/m,blkW/m,mbl/m,lag/m,ns?nnd/ns:0,ns?nnE/ns:0,ns?nnAllE/ns:0,ns?bd/ns:0,bd>0?bE/bd:0,(double)ninc/n,(best-med)*su);}
}}
'''
rep(a,b)
# 3. advance shadows after swap
a="if(nxt.empty())return {};\ncur.swap(nxt);\n"
b=a+r'''{TrTimer trT2;for(auto&s:shs){if(s.ord.empty())continue;const int t=s.ord[k];long long aO=0,aP=0;for(int y=s.minRank;y<t;y++)if(!((s.pl[y>>6]>>(y&63))&1)){aO+=oR[y];aP+=pR[y];}s.reg+=oR[t]*aP-pR[t]*aO;
 if(s.last>=0){s.val+=Wt[(size_t)s.last*n+t];s.val0+=(steer?W0:Wt)[(size_t)s.last*n+t];}s.last=t;s.pl[t>>6]|=1ULL<<(t&63);s.h^=zh[t];while(s.minRank<n&&((s.pl[s.minRank>>6]>>(s.minRank&63))&1))s.minRank++;
 s.inb=0;for(size_t i=0;i<cur.size();i++)if(cur[i].h==s.h&&cur[i].last==t){s.inb=1;break;}}}
'''
rep(a,b)
open(sys.argv[2],'w').write(src)

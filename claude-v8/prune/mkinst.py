# mkinst.py h.cpp inst.cpp : instrumented fixed-width build (FIXW from env ROUTE_FIXW), target-prefix tracking (ROUTE_TARGET=file of 1-based order)
import sys
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:60],s.count(a));s=s.replace(a,b)
rep('static int fbInc=1,fbAG=8;','static int fbInc=1,fbAG=8;static std::vector<int> gTgt;static int gTR=0;static int gFixW=3000;')
# per-depth hook: before proposals
rep('size_t np=0;\n','''
struct Dc{double links,cost,hin,hout,auc,tot;int st,cnt;long long reg;};
auto decomp=[&](const St&s,int t,int k,Dc&D){long long aO=0,aP=0;int cnt=0;
 for(int x=s.minRank;x<t;x++)if(!placed(s,x)){aO+=oR[x];aP+=pR[x];cnt++;}
 const long long reg=oR[t]*aP-pR[t]*aO;D.reg=reg;D.cnt=cnt;int st=0;
 if(placed(s,t))st=9;else{const int dc=s.dcrit;const bool restricted=dc<n-1;const uint64_t*grow=(useGood&&s.last>=0)?good.data()+(size_t)s.last*WD:nullptr;
  bool adm=cnt<D1||restricted||(grow&&((grow[t>>6]>>(t&63))&1));
  if(!adm)st=1;else if(lR[t]>k)st=2;else if(rR[t]>dc)st=3;else if(anyPred&&hasPred[t]){const uint64_t*pb=predB.data()+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~s.pl[x]){st=4;break;}}
  if(!st&&reg>I.B-s.cost)st=5;}
 D.st=st;const float*wr=s.last>=0?Wt.data()+(size_t)s.last*n:Z.data();D.links=s.val+(double)wr[t];D.cost=-invB*((double)s.cost+(double)reg);
 double A=0,HOl=0,AU=0;static std::vector<float> lo;static std::vector<int> qi;lo.assign(n,0.f);qi.assign(n,0);
 for(int x=s.minRank;x<n;x++){if(placed(s,x))continue;const int i=nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=i;A+=hV[(size_t)x*H1+i];
  const short*oc=hOC.data()+(size_t)x*HK;const float*ov=hOV.data()+(size_t)x*HK;const int j=nxU(s.pl,oc,0);
  if(j<HK){const int j2=nxU(s.pl,oc,j+1);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HOl+=ov[j]+auction[oc[j]];AU+=auction[x]-auction[oc[j]];}else{HOl+=hOF[x];AU+=auction[x];}}
 D.hin=fbHT*(A-hV[(size_t)t*H1+qi[t]]);D.hout=fbHT*(HOl-lo[t]);D.auc=fbHT*(AU-auction[t]);D.tot=D.links+D.cost+D.hin+D.hout+D.auc;};
const bool TR=gTR&&(int)gTgt.size()==n&&inc;
int trIn=-1;Dc trD{};int trT=-1;
if(TR){if(k==0){trS=cur[0];trTg.resize(n);for(int j=0;j<n;j++)trTg[j]=rk[gTgt[j]];trOut=-1;}
 trT=trTg[k];for(int i=0;i<(int)cur.size();i++){bool eq=cur[i].last==trS.last;for(int w=0;eq&&w<8;w++)eq=cur[i].pl[w]==trS.pl[w];if(eq){trIn=i;break;}}
 decomp(trS,trT,k,trD);}
size_t np=0;
''')
rep('vector<int> pcI,lcC(n,0);','St trS;std::vector<int> trTg;int trOut=-1;vector<int> pcI,lcC(n,0);')
rep('if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}\n',
'''if((int)uniq.size()>We){nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});uniq.resize(We);}
if(TR){int ci=-1,bi2=-1;for(int id:uniq){if(ci<0||pm[id]<pm[ci])ci=id;if(bi2<0||pm[id]>pm[bi2])bi2=id;}
 long long rank=0;for(size_t i=0;i<P;i++)rank+=pm[i]>trD.tot;
 double pmIn=1e300;int kept=0;if(trIn>=0){for(size_t i=0;i<P;i++)if(props[i].parent==trIn&&props[i].t==trT)pmIn=pm[i];for(int id:uniq)if(props[id].parent==trIn&&props[id].t==trT)kept=1;}
 // equivalent child kept (same set+last via other parent)?
 if(!kept){St tmp=trS;tmp.pl[trT>>6]|=1ULL<<(trT&63);for(int id:uniq){if(props[id].t!=trT)continue;const St&ps=cur[props[id].parent];bool eq=true;for(int w=0;eq&&w<8;w++){uint64_t a=ps.pl[w];if(w==(trT>>6))a|=1ULL<<(trT&63);eq=a==tmp.pl[w];}if(eq){kept=2;break;}}}
 if(!kept&&trOut<0)trOut=k;
 Dc cD{},bD{};if(ci>=0)decomp(cur[props[ci].parent],props[ci].t,k,cD);if(bi2>=0)decomp(cur[props[bi2].parent],props[bi2].t,k,bD);
 fprintf(stderr,"TR %d %d %d in=%d kept=%d st=%d cnt=%d rank=%lld P=%zu We=%d key=%.6f chk=%.6f cut=%.6f best=%.6f chkcut=%.6f | T %.6f %.6f %.6f %.6f %.6f | C %.6f %.6f %.6f %.6f %.6f | B %.6f %.6f %.6f %.6f %.6f\\n",
  gTR,W,k,trIn>=0,kept,trD.st,trD.cnt,rank,P,We,trD.tot,pmIn<1e299?pmIn:0.0,ci>=0?pm[ci]:0.0,bi2>=0?pm[bi2]:0.0,cD.tot,
  trD.links,trD.cost,trD.hin,trD.hout,trD.auc,cD.links,cD.cost,cD.hin,cD.hout,cD.auc,bD.links,bD.cost,bD.hin,bD.hout,bD.auc);
 // advance shadow
 {St&c=trS;const int t=trT;c.pl[t>>6]|=1ULL<<(t&63);c.pq[posR[t]>>6]|=1ULL<<(posR[t]&63);c.h^=zh[t];c.cost+=trD.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];else c.val-=dBe[t];c.val+=invB*pRg[t]-pIn[t];c.last=(short)t;if(rR[t]==n-1)c.U++;
  int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;if(k+1<n){int d=computeD(c,k+1);c.dcrit=(short)(d<0?n-1:d);if(d<0)fprintf(stderr,"TRDEAD %d\\n",k);}}
}
''')
rep('int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-dAl[cur[i].last]-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}\n',
'''int bi=-1;double bo=-1e300;for(int i=0;i<(int)cur.size();i++){if(cur[i].cost>I.B)continue;double v=cur[i].val-dAl[cur[i].last]-(double)cur[i].cost/(double)I.B;if(v>bo){bo=v;bi=i;}}
if(gTR&&(int)gTgt.size()==n&&inc)fprintf(stderr,"TRFIN %d %d out=%d tgtObj=%.6f beamObj=%.6f tgtLinks=%.6f tgtCost=%.6f beamLinks=%.6f beamCost=%.6f\\n",gTR,W,trOut,trS.val-(double)trS.cost/(double)I.B,bo,trS.val,(double)trS.cost/(double)I.B,bi>=0?cur[bi].val:0.0,bi>=0?(double)cur[bi].cost/(double)I.B:0.0);
''')
rep('gT0=tr0;const double sr=take(fastBeam(','gT0=tr0;gTR=rd+1;const double sr=take(fastBeam(')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);exit(0);','fprintf(stderr,"FBT %.4f\\n",fbSecUsed);for(int k=0;k<n;k++)printf("%d%c",fbBest[k]+1,k+1==n?\'\\n\':\' \');fflush(stdout);exit(0);')
rep('int main(){','int main(){if(getenv("ROUTE_FIXW"))gFixW=atoi(getenv("ROUTE_FIXW"));if(getenv("ROUTE_TARGET")){FILE*f=fopen(getenv("ROUTE_TARGET"),"r");int x;while(f&&fscanf(f,"%d",&x)==1)gTgt.push_back(x-1);if(f)fclose(f);}')
open(sys.argv[2],'w').write(s)

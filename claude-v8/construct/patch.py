#!/usr/bin/env python3
# patch.py IN OUT PATCHNAME...   anchor-replacement patches on the m7t2 base (construct/ experiments)
import sys
src = open(sys.argv[1]).read()
names = sys.argv[3:]

def rep(s, a, b, count=1):
    c = s.count(a)
    if c != count:
        raise SystemExit('anchor %r found %d times' % (a, c))
    return s.replace(a, b)

P = {}
# --- diagnostics: pinned width (CW), pinned lam/Gest (CLAM/CG), ghost tracking (GREF H path forced-alive, GREFL L path), log GLOG
def p_diag(s):
    s = '#include <cstdlib>\n#include <cstdio>\n' + s
    s = rep(s, 'static int gTN=1;', 'static int gTN=1;static int gCW=getenv("CW")?atoi(getenv("CW")):0,prM=0;static double gCLAM=getenv("CLAM")?atof(getenv("CLAM")):0,gCG=getenv("CG")?atof(getenv("CG")):0;static FILE*gLog=nullptr;')
    s = rep(s, 'vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);',
        'vector<int>hp((size_t) n*W);vector<short>ha((size_t) n*W);'
        'int gpi[2]={-1,-1};bool gF[2]={false,false};vector<int>gR[2];long long gRid[2]={-1,-1},gRep[2]={-1,-1};'
        'if(prM){for(int g=0;g<2;g++){const char*rf=getenv(g?"GREFL":"GREF");if(!rf)continue;FILE*f=fopen(rf,"r");int x;while(f&&fscanf(f,"%d",&x)==1)gR[g].push_back(rk[x-1]);if(f)fclose(f);if((int)gR[g].size()==n)gpi[g]=0;else gR[g].clear();}'
        'if(getenv("GLOG"))gLog=fopen(getenv("GLOG"),"w");if(gLog)fprintf(gLog,"BEGIN W %d n %d lam %.5f invB %.6g\\n",W,n,LAM,LAM/(double)I.B);}')
    s = rep(s, 'weSum+=We;', 'weSum+=We;gRid[0]=gRid[1]=-1;')
    s = rep(s, '{const bool R=restricted||useF;', 'const size_t np0=np;{const bool R=restricted||useF;')
    s = rep(s, 'if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}',
        'if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}'
        'for(int g=0;g<2;g++)if(pi==gpi[g]){gRid[g]=-1;for(size_t i=np0;i<np;i++)if((int)(props[i]&511)==gR[g][k]){gRid[g]=(long long)i;break;}'
        'if(gRid[g]<0){if(gLog)fprintf(gLog,"LOST %d %d gen\\n",g,k);gpi[g]=-1;}'
        'else if(gF[g]){props[np0]=props[gRid[g]];pm[np0]=pm[gRid[g]];pr[np0]=pr[gRid[g]];gRid[g]=(long long)np0;np=np0+1;}}')
    s = rep(s, 'int hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;',
        'for(int g=0;g<2;g++)if(gpi[g]>=0&&gRid[g]>=0){bool in=false;for(int id:sel)if(id==gRid[g]){in=true;break;}if(!in)sel.push_back((int)gRid[g]);}'
        'int hl=8;while((1<<hl)<4*W2e&&hl<hb)hl++;')
    s = rep(s, 'nxt.clear();if(fbSelA)',
        'int ngpi[2]={-1,-1};'
        'if(gLog){auto comp=[&](int id,double&V,double&C,double&H,double&SP){const FBQ q=fbQ(props[id]);const St&s=cur[q.parent];const int t=q.t;V=s.val+(s.last>=0?Wt[(size_t)s.last*n+t]:0);SP=(steer&&s.last>=0)?W0[(size_t)s.last*n+t]-Wt[(size_t)s.last*n+t]:0;C=invB*(double)(s.cost+pr[id]);H=(double)pm[id]-(V-C-pOff);};'
        'double V,C,H,SP;'
        'if((int)uniq.size()>We){vector<int>tu(uniq);nth_element(tu.begin(),tu.begin()+We,tu.end(),[&](int a,int b){return pm[a]>pm[b];});int bi=uniq[0];for(int id:uniq)if(pm[id]>pm[bi])bi=id;comp(tu[We],V,C,H,SP);fprintf(gLog,"CUT %d V %.7f C %.7f H %.7f K %.7f mr %d",k,V,C,H,(double)pm[tu[We]],(int)cur[fbQ(props[tu[We]]).parent].minRank);comp(bi,V,C,H,SP);fprintf(gLog," BEST V %.7f C %.7f H %.7f K %.7f U %zu We %d\\n",V,C,H,(double)pm[bi],uniq.size(),We);}'
        'for(int g=0;g<2;g++){gRep[g]=-1;if(gpi[g]>=0&&gRid[g]>=0){const FBQ q=fbQ(props[gRid[g]]);const uint64_t key=((cur[q.parent].h^zh[q.t])+zl[q.t])*0x9E3779B97F4A7C15ULL;size_t slot=key>>(64-hl);while(!(ht[slot].stamp==k&&ht[slot].key==key))slot=(slot+1)&((1<<hl)-1);gRep[g]=uniq[ht[slot].val];'
        'long long rnk=0;for(int id:uniq)rnk+=pm[id]>pm[gRep[g]];comp((int)gRep[g],V,C,H,SP);const FBQ q2=fbQ(props[gRep[g]]);'
        'fprintf(gLog,"G %d %d t %d mr %d rk %lld V %.7f C %.7f H %.7f K %.7f SP %.7f dup %d\\n",g,k,q2.t,(int)cur[q2.parent].minRank,rnk,V,C,H,(double)pm[gRep[g]],SP,(int)(gRep[g]!=gRid[g]));}}}'
        'else for(int g=0;g<2;g++)gRep[g]=-1;'
        'nxt.clear();if(fbSelA)')
    s = rep(s, 'uniq.resize(We);}',
        'uniq.resize(We);}'
        'for(int g=0;g<2;g++){gF[g]=false;if(gRep[g]>=0){bool in=false;for(int id:uniq)if(id==gRep[g]){in=true;break;}if(!in){uniq.push_back((int)gRep[g]);gF[g]=true;if(g==1&&gLog)fprintf(gLog,"FORCEL %d\\n",k);}}}')
    s = rep(s, 'const int idx=(int)nxt.size()-1;', 'const int idx=(int)nxt.size()-1;for(int g=0;g<2;g++)if(id==gRep[g])ngpi[g]=idx;')
    s = rep(s, 'if(nxt.empty())return{};cur.swap(nxt);}',
        'for(int g=0;g<2;g++)if(gpi[g]>=0){if(ngpi[g]<0&&k+1<n&&gLog)fprintf(gLog,"LOST %d %d dead\\n",g,k);gpi[g]=ngpi[g];}'
        'if(nxt.empty())return{};cur.swap(nxt);}'
        'if(gLog){for(int g=0;g<2;g++)if(gpi[g]>=0)fprintf(gLog,"FIN %d val %.7f cost %lld\\n",g,cur[gpi[g]].val,cur[gpi[g]].cost);fclose(gLog);gLog=nullptr;}')
    s = rep(s, 'const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock;', 'if(prM)We=W-2;const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock&&!prM;')
    s = rep(s, 'if(timeUp()){', 'if(!prM&&timeUp()){')
    s = rep(s, 'const double sr=take((tuEnd=fbHard,fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,tuF)));',
        'if(getenv("DIAG"))fprintf(stderr,"PRE rd %d Wm %d lam %.5f Gest %.3f t %.3f rounds %d\\n",rd,Wm,fbLam,Gest,elapsed(),rounds);'
        'const double sr=take((tuEnd=fbHard,(prM=gCW>0,fastBeam(FI,gCW?gCW+2:Wm,FBD1,FBD2,FBK,gCLAM>0?gCLAM:fbLam,gCG>0?gCG:Gest,tuF))));'
        'if(getenv("DIAG"))fprintf(stderr,"RD %d Wm %d lam %.5f Gest %.3f Wavg %.1f t %.3f sr %.6f\\n",rd,Wm,fbLam,Gest,fbWavg,elapsed(),sr);')
    s = rep(s, 'lastC=z.c;', 'if(prM){for(int k=0;k<n;k++)printf("%d%c",cp[k]+1,k+1==n?\'\\n\':\' \');fflush(stdout);exit(0);}lastC=z.c;')
    return s
P['diag'] = p_diag

# --- env knobs applied to the MAIN beam only (gMain): HTX lookahead scale, ASRX steering scale, GX Gest multiplier
def p_knobs(s):
    s = rep(s, 'static FILE*gLog=nullptr;', 'static FILE*gLog=nullptr;static int gMain=0;static double gEnv(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}')
    s = rep(s, 'const bool useH=fbHT>0;', 'struct RSt{double v;~RSt(){fbHT=v;}}rsHT{fbHT};if(gMain)fbHT*=gEnv("HTX",1);const bool useH=fbHT>0;')
    s = rep(s, '(float)gASR*std::min(', '(float)(gASR*(gMain?gEnv("ASRX",1):1))*std::min(')
    s = rep(s, 'const double alpha=1.0/max(1.0,I.Q+Gest);', 'const double alpha=1.0/max(1.0,I.Q+Gest*(gMain?gEnv("GX",1):1));')
    s = rep(s, '(prM=gCW>0,fastBeam(', '(prM=gCW>0,gMain=1,fastBeam(')
    s = rep(s, 'if(getenv("DIAG"))fprintf(stderr,"RD %d', 'gMain=0;if(getenv("DIAG"))fprintf(stderr,"RD %d')
    return s
P['knobs'] = p_knobs

# --- feature dump (needs diag): per level F lines for H (g0) and L (g1) reps, plus a sample of states at contested levels
def p_fdump(s):
    s = rep(s, 'else for(int g=0;g<2;g++)gRep[g]=-1;nxt.clear();if(fbSelA)',
        'else for(int g=0;g<2;g++)gRep[g]=-1;'
        'if(gLog){double oM=0,pM=0;for(int t=0;t<n;t++){oM+=oR[t];pM+=pR[t];}oM/=n;pM/=n;'
        'auto fe=[&](int id,int tag){const FBQ q=fbQ(props[id]);const St&s=cur[q.parent];const int t=q.t;double Hin=0,Hout=0,ag=0;if(inc){const size_t z=s.hist;Hin=fbHT*xD[z*2];Hout=fbHT*xD[z*2+1];ag=fbHT*X.q*(double)xF[z*n+t];}'
        'uint64_t pl[8];memcpy(pl,s.pl,sizeof pl);pl[t>>6]|=1ULL<<(t&63);int mx=-1;for(int u=n-1;u>=0;u--)if((pl[u>>6]>>(u&63))&1){mx=u;break;}'
        'int holes=0;double hO=0,hP=0;int mr=n;for(int u=0;u<mx;u++)if(!((pl[u>>6]>>(u&63))&1)){holes++;hO+=oR[u];hP+=pR[u];if(mr==n)mr=u;}'
        'fprintf(gLog,"F %d %d K %.7f V %.7f C %.7f Hin %.7f Hout %.7f ag %.7f mrRel %d tRel %d holes %d mx %d reg %.7f step %.7f rate %.7f last %.7f\\n",k,tag,(double)pm[id],s.val+(s.last>=0?Wt[(size_t)s.last*n+t]:0),invB*(double)(s.cost+pr[id]),Hin,Hout,ag,mr-k,t-k,holes,mx-k,invB*(double)(s.cost+pr[id]-Csm),invB*(double)pr[id],invB*(hP*oM-hO*pM),s.last>=0?(double)Wt[(size_t)s.last*n+t]:0.0);};'
        'for(int g=0;g<2;g++)if(gRep[g]>=0)fe((int)gRep[g],g);'
        'if(gRep[0]>=0){long long rnk=0;for(int id:uniq)rnk+=pm[id]>pm[gRep[0]];if(rnk>=We/2){size_t st=max<size_t>(1,uniq.size()/300);for(size_t i=0;i<uniq.size();i+=st)fe(uniq[i],2);}}}'
        'nxt.clear();if(fbSelA)')
    return s
P['fdump'] = p_fdump

for nm in names:
    src = P[nm](src)
open(sys.argv[2], 'w').write(src)

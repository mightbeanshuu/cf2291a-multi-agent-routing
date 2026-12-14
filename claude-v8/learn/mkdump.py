#!/usr/bin/env python3
# mkdump.py OUT.cpp : c5 + FIXW harness + state dump / forced-prefix completion (learn agent, 12 Dec)
# env: LN_OUT file, LN_K states per depth, LN_WC completion widths "1000,4000", LN_D depths in 1/8 units "1,2,4,6"
import sys,subprocess,os
D=os.path.dirname(os.path.abspath(__file__))
tmp=sys.argv[1]+'.h.cpp'
subprocess.check_call([sys.executable,D+'/../compact/harness.py',D+'/../compact/c5.cpp',tmp])
s=open(tmp).read();os.remove(tmp)
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:80],s.count(a))
    s=s.replace(a,b)
rep('static std::vector<float> gARC;','''static int lnArm=0,lnK=40;static std::vector<int> lnPre,lnDep;static FILE*lnF=nullptr;
struct LNS{int d,rank,nu,we;double pm,pval,wt,reg,hb,ag,A,HO;long long pcost;std::vector<int> pre;};static std::vector<LNS> lnOut;
static std::vector<float> gARC;''')
rep('vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;\n','vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;\nconst bool dump=lnArm;lnArm=0;vector<int> preR;for(int x:lnPre)preR.push_back(rk[x]);const int FL=(int)preR.size();\n')
rep('for(int pi=0;pi<(int)cur.size();pi++){if(inc&&pi+2',
 'for(int pi=0;pi<(int)cur.size();pi++){if(k<FL){const St&s=cur[pi];const int t=preR[k];if((s.pl[t>>6]>>(t&63))&1)continue;if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}pm[np]=0;props[np++]=(uint32_t)pi<<9|t;continue;}\nif(inc&&pi+2')
DUMP=r'''if(dump){bool hit=false;for(int dd:lnDep)if(k+1==dd)hit=true;if(hit){const int m=(int)uniq.size();vector<int> ord(uniq.begin(),uniq.end());sort(ord.begin(),ord.end(),[&](int a,int b){return pm[a]>pm[b];});
vector<int> picks;for(int r=0;r<min(m,12);r++)picks.push_back(r);const int rest=lnK-12;if(m>12&&rest>0)for(int i=0;i<rest;i++){int r=(int)llround(12.0*pow((m-1)/12.0,(i+1.0)/rest));if(r>=m)r=m-1;if(r>picks.back())picks.push_back(r);}
for(int r:picks){const int id=ord[r];const FBQ q=fbQ(props[id]);const St&s=cur[q.parent];const int t=q.t;LNS e;e.d=k+1;e.rank=r;e.nu=m;e.we=We;e.pm=pm[id]+pOff;e.pval=s.val;e.pcost=s.cost;
e.wt=s.last>=0?Wt[(size_t)s.last*n+t]:0;{long long aO=0,aP=0;for(int y=s.minRank;y<t;y++)if(!((s.pl[y>>6]>>(y&63))&1)){aO+=oR[y];aP+=pR[y];}e.reg=(double)(oR[t]*aP-pR[t]*aO);}
if(inc){const size_t z=s.hist;e.A=xD[z*2];e.HO=xD[z*2+1];e.hb=fbHT*(e.A+e.HO);e.ag=fbHT*X.q*(double)xF[z*n+t];}else{e.A=e.HO=e.hb=e.ag=0;}
e.pre.resize(k+1);e.pre[k]=sm[t];int ix=q.parent;for(int kk=k-1;kk>=0;kk--){e.pre[kk]=sm[ha[(size_t)kk*W+ix]];ix=hp[(size_t)kk*W+ix];}lnOut.push_back(e);}}}
nxt.clear();
if(fbSelA)'''
rep('nxt.clear();\nif(fbSelA)',DUMP)
rep('FastInput fi;int n=fi.number();','FastInput fi;int n=fi.number();if(getenv("LN_K"))lnK=atoi(getenv("LN_K"));{string sd=getenv("LN_D")?getenv("LN_D"):"1,2,4,6";size_t a=0;while(a<sd.size()){size_t b=sd.find(\',\',a);if(b==string::npos)b=sd.size();lnDep.push_back(n*atoi(sd.substr(a,b-a).c_str())/8);a=b+1;}}if(getenv("LN_OUT"))lnF=fopen(getenv("LN_OUT"),"w");')
old='fbRd=rd;const double tr0=elapsed();gT0=tr0;const double sr=take(fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){'
new='fbRd=rd;const double tr0=elapsed();gT0=tr0;lnArm=(lnF&&rd==rounds-1);lnOut.clear();vector<int> lnRes;const double sr=take(lnRes=fastBeam(FI,Wm,FBD1,FBD2,FBK,fbLam,Gest,[&](){'
rep(old,new)
old='fprintf(stderr,"FBW %d %d %.0f %.3f\\n",rd,fbWUsed,fbWavg,elapsed()-tr0);'
new=r'''if(lnF&&rd==rounds-1){auto tobj=[&](const vector<int>&cp)->double{if((int)cp.size()!=n)return -99;Eval z=eval(cp);if(z.c>B)return -98;return log(max(1e-100,Q+z.g))-double(z.c)/B-.002*z.e;};
fprintf(lnF,"RUN n %d rd %d W %d lam %.6f Gest %.6f Q %.6f B %lld L %lld obj %.9f\nWIN",n,rd,Wm,fbLam,Gest,Q,(long long)B,(long long)L,tobj(lnRes));for(int x:lnRes)fprintf(lnF," %d",x);fprintf(lnF,"\n");
vector<int> wcs;{string sw=getenv("LN_WC")?getenv("LN_WC"):"1000";size_t a=0;while(a<sw.size()){size_t b=sw.find(',',a);if(b==string::npos)b=sw.size();wcs.push_back(atoi(sw.substr(a,b-a).c_str()));a=b+1;}}
const double sSC=fbSC,sSF=fbSF,sWa=fbWavg;
for(const LNS&e:lnOut){fprintf(lnF,"ST %d %d %d %d %.9f %.9f %lld %.9f %.3f %.9f %.9f %.9f %.9f",e.d,e.rank,e.nu,e.we,e.pm,e.pval,e.pcost,e.wt,e.reg,e.hb,e.ag,e.A,e.HO);
for(int wc:wcs){lnPre=e.pre;fbSC=sSC;fbSF=sSF;const vector<int> res=fastBeam(FI,wc,FBD1,FBD2,FBK,fbLam,Gest,[](){return false;});lnPre.clear();fprintf(lnF," C%d %.9f",wc,tobj(res));}
fprintf(lnF," P");for(int x:e.pre)fprintf(lnF," %d",x);fprintf(lnF,"\n");fflush(lnF);}
fbSC=sSC;fbSF=sSF;fbWavg=sWa;lnOut.clear();}
fprintf(stderr,"FBW %d %d %.0f %.3f\n",rd,fbWUsed,fbWavg,elapsed()-tr0);'''
rep(old,new)
open(sys.argv[1],'w').write(s)
print('ok')

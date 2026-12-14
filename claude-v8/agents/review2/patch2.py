#!/usr/bin/env python3
# second batch of knobs applied directly to r2.cpp (v14k.cpp upstream changed while this review ran, so r2_base_snapshot.cpp is the frozen base)
src=open('r2_base_snapshot.cpp').read()
def rep(a,b,cnt=1):
    global src
    assert src.count(a)==cnt,(a,src.count(a))
    src=src.replace(a,b)
rep("const double shr=(rounds==2&&!spIid&&!wall&&rd==0)?2*R0F:1.0;",'if(rd>0&&getenv("R2_MINREM")&&remain<atof(getenv("R2_MINREM")))break;const double shr=(rounds==2&&!spIid&&!wall&&rd==0)?2*R0F:1.0;')
rep("(spIid?min<double>(FBSECSP0,limit-elapsed()-.4):FBSEC0));","(spIid?min<double>(FBSECSP0,limit-elapsed()-.4):(getenv(\"R2_PATHSEC\")?min<double>(atof(getenv(\"R2_PATHSEC\")),limit-elapsed()-.4):FBSEC0)));")
# calibration width knob (FBCAL) and finish reserve knob
rep("(spIid?FBDSP0:128),FBCAL=300;",'(spIid?FBDSP0:128),FBCAL=getenv("R2_CAL")?atoi(getenv("R2_CAL")):300;')
rep("double finishReserve=FINSEC;",'double finishReserve=getenv("R2_FINSEC")?atof(getenv("R2_FINSEC")):FINSEC;')
rep('if(getenv("R2_W")){Wm=(int)spv("R2_W",rd,Wm);fbSoft=0;fbW0=0;fbWUsed=Wm;}','if(getenv("R2_W")){Wm=(int)spv("R2_W",rd,Wm);fbSoft=0;fbW0=0;fbWUsed=Wm;}if(getenv("R2_WMUL")){Wm=(int)(Wm*spv("R2_WMUL",rd,1.0));fbWUsed=Wm;}')
# depth-dependent lookahead weight (incremental path only): theta(k)=fbHT*(1+slope*(2k/n-1))
rep("static int r2ConsFix=0,","static double r2Slope=0;static int r2ConsFix=0,")
rep("Hb=fbHT*(xD[(size_t)pi*2]+xD[(size_t)pi*2+1]);}","Hb=htK*(xD[(size_t)pi*2]+xD[(size_t)pi*2+1]);}")
rep("(inc?Hb-fbHT*(double)(hwi*","(inc?Hb-htK*(double)(hwi*")
rep("props.clear();pm.clear();\nfor(int pi=0;pi<(int)cur.size();pi++){","props.clear();pm.clear();const double htK=fbHT*(1+r2Slope*(2.0*k/n-1));\nfor(int pi=0;pi<(int)cur.size();pi++){")
rep('if(getenv("R2_CONSFIX"))','if(getenv("R2_SLOPE"))r2Slope=atof(getenv("R2_SLOPE"));if(getenv("R2_CONSFIX"))')
# polish stages (window DP, insertion climb) accept by obj() with LAMC (=3 on ordinary); knob to use another weight once the beam order won
rep("p=found?best:minP;cur=eval(p);refresh(0,n-1);\nwhile(n>=4&&elapsed()<limit-min(.035,limit*.04)){",'if(fbWon&&getenv("R2_PL"))LAMC=atof(getenv("R2_PL"));\np=found?best:minP;cur=eval(p);refresh(0,n-1);\nwhile(n>=4&&elapsed()<limit-min(.035,limit*.04)){')
# ---- in-side auction: prices on SOURCES (competition of several agents for the same best predecessor), mirror of the out-side auction
rep("static double r2Slope=0;","static double r2Slope=0,r2InAu=0;")
rep('if(getenv("R2_SLOPE"))','if(getenv("R2_INAU"))r2InAu=atof(getenv("R2_INAU"));if(getenv("R2_SLOPE"))')
rep("vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;","vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;vector<float> aucIn(n,0.f);auto origIC=hIC;auto origIV=hIV;")
rep("const int i=nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=(uint8_t)i;A+=i<HK?hIV[(size_t)x*HK+i]:hIF[x];","const int i=nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=(uint8_t)i;A+=(i<HK?hIV[(size_t)x*HK+i]:hIF[x])+aucIn[x];")
rep("{const int i=qi[t];d[0]-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];","{const int i=qi[t];d[0]-=(i<HK?hIV[(size_t)t*HK+i]:hIF[t])+aucIn[t];")
rep("sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t)x*HK+j]=tmp[j].first;hOC[(size_t)x*HK+j]=tmp[j].second;}}\n}",
'''sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t)x*HK+j]=tmp[j].first;hOC[(size_t)x*HK+j]=tmp[j].second;}}
if(r2InAu>0&&inc){fill(aucIn.begin(),aucIn.end(),0.f);
for(int iteration=0;iteration<fbAuctionIterations;iteration++){
fill(increments.begin(),increments.end(),0.f);
for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const short*ic=origIC.data()+(size_t)x*HK;const float*iv=origIV.data()+(size_t)x*HK;int first=-1;float b1=-1e10f,b2=-1e10f;
for(int i=0;i<HK;i++){int y=ic[i];if(y<0)break;if(placed(s,y))continue;float v=iv[i]-aucIn[y];if(v>b1){b2=b1;b1=v;first=y;}else b2=max(b2,v);}
if(first>=0&&b2> -1e9f){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
}}
for(int x=0;x<n;x++)increments[x]+=float(r2InAu/samples)*bidSecond[x];
}
for(int x=0;x<n;x++)aucIn[x]+=increments[x];
}
for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origIC[(size_t)x*HK+j];if(y<0)break;tmp.emplace_back(origIV[(size_t)x*HK+j]-aucIn[y],(short)y);}
sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hIV[(size_t)x*HK+j]=tmp[j].first;hIC[(size_t)x*HK+j]=tmp[j].second;}}
}
}''')
rep("buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);","buildRev(hOC,rOs,rOx,rOi);if(k==0||r2InAu>0)buildRev(hIC,rIs,rIx,rIi);")
rep('fbAG=(int)spv("ROUTE_SPAG",rd,8);}','fbAG=(int)spv("ROUTE_SPAG",rd,8);fbHG=spv("R2_SPHG",rd,0.0);fbHM=(int)spv("R2_SPHM",rd,0);}')
# family-gated versions for the combined 'recommended' test
rep('if(!spIid){const int c1=rd>0;','if(!spIid){const int c1=rd>0||(getenv("R2_PATHCFG")&&!ordFam);')
rep('fbHT=getenv("R2_HT")?atof(getenv("R2_HT")):FBHT0;','if(!ordFam)r2InAu=0;fbHT=getenv("R2_HT")?atof(getenv("R2_HT")):FBHT0;')
# emulate a stalled calibration (tc inflated) and test the fix (no break at rd==0, controller cap not tied to the bad tc)
rep("double tc=max(1e-4,elapsed()-t1);",'double tc=max(1e-4,elapsed()-t1);if(getenv("R2_TCMUL"))tc*=atof(getenv("R2_TCMUL"));')
rep("if(Wm<=FBCAL&&rd==0)break;",'if(Wm<=FBCAL&&rd==0&&!getenv("R2_NOBRK"))break;')
rep("Wm=(int)min<double>(FBWMAX,max(200.0,Wp*1.4));",'Wm=(int)min<double>(FBWMAX,max(200.0,Wp*(getenv("R2_CAPM")?atof(getenv("R2_CAPM")):1.4)));')
open('r2.cpp','w').write(src)

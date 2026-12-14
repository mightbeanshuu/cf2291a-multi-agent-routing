#!/usr/bin/env python3
"""Applies the recommended edits (REPORT.md section 5) to a copy of claude-v8/v14k.cpp (upstream state of 11 Dec 19:59).
   v14k_rec.cpp  = edits 1-5 and 7 (robustness + path/sparse family changes)
   v14k_rec6.cpp = the same + optional edit 6 (in-side auction prices in the second ordinary round)"""
import sys
base=open('v14k_upstream_2000.cpp').read()
def build(with_inau):
    src=base
    def rep(a,b):
        nonlocal src
        assert src.count(a)==1,(a[:60],src.count(a))
        src=src.replace(a,b)
    # 1. candidate-scan starvation: keep scanning past the first D unplaced ranks until 8 placeable children exist
    rep("const bool cons=cnt<D1||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||","const bool cons=cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted||")
    rep("aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>0)break;}","aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}")
    rep("static int fbSelA=1;","#define FBKMIN 8\nstatic double fbKill=1e9;\nstatic int fbSelA=1;")
    # 2. a round that runs into its deadline finishes with a 64-wide beam instead of being thrown away
    rep("if(timeUp())return {};\nif(ctl&&k>=8","if(timeUp()){if(!fbClock||fbClock()>fbKill)return {};sprint=true;We=min(We,64);}\nif(!sprint&&ctl&&k>=8")
    rep("double selMul=2;int We=","bool sprint=false;double selMul=2;int We=")
    rep("const double fbHard=min(fbEnd+.3,limit-.12);","const double fbHard=min(fbEnd+.3,limit-.12);fbKill=limit-.06;")
    # 3. the second ordinary round costs ~1.145x per state (auction refresh): size it accordingly
    rep("int Wm=(int)min<double>(FBWMAX,Wp*.85);","int Wm=(int)min<double>(FBWMAX,Wp*(rd>0&&!spIid?.74:.85));")
    # 4. path family (clustered / clique-like): second-round lookahead configuration from the start, 4.2 s beam budget
    rep("(spIid?min<double>(FBSECSP0,limit-elapsed()-.4):FBSEC0));","min<double>(FBSECSP0,limit-elapsed()-.4));")
    rep("fbAuction=spIid?1.0:0.0;double Gest=.92*100*(n-1);","fbAuction=ordFam?0.0:1.0;if(!ordFam&&!spIid){fbHG=FBHG10;fbHM=4;fbHB=FBHB10;}double Gest=.92*100*(n-1);")
    # 5. nearest-neighbour constructions are only a fallback once the beam runs on every family: 0.95 s -> 0.14 s
    rep("#define NNW_FRAC .2","#define NNW_FRAC .03")
    # 7. one slow calibration sample must not cancel the wide rounds; let the width controller recover from it
    rep("if(Wm<=FBCAL&&rd==0)break;","if(Wm<=FBCAL&&rd==0&&!fbCtl)break;")
    rep("Wm=(int)min<double>(FBWMAX,max(200.0,Wp*1.4));","Wm=(int)min<double>(FBWMAX,max(200.0,Wp*3));")
    if with_inau:
        # 6. optional: prices on predecessors as well (mirror of the successor auction), ordinary second round only
        rep("static double fbKill=1e9;","static double fbKill=1e9,fbInAu=0;")
        rep("vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;","vector<float> auction(n),bidMax(n),bidSecond(n);auto origOC=hOC;auto origOV=hOV;vector<float> aucIn(n,0.f);auto origIC=hIC;auto origIV=hIV;")
        rep("qi[x]=(uint8_t)i;A+=i<HK?hIV[(size_t)x*HK+i]:hIF[x];","qi[x]=(uint8_t)i;A+=(i<HK?hIV[(size_t)x*HK+i]:hIF[x])+aucIn[x];")
        rep("{const int i=qi[t];d[0]-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];","{const int i=qi[t];d[0]-=(i<HK?hIV[(size_t)t*HK+i]:hIF[t])+aucIn[t];")
        rep("sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t)x*HK+j]=tmp[j].first;hOC[(size_t)x*HK+j]=tmp[j].second;}}\n}",
'''sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hOV[(size_t)x*HK+j]=tmp[j].first;hOC[(size_t)x*HK+j]=tmp[j].second;}}
if(fbInAu>0&&inc){fill(aucIn.begin(),aucIn.end(),0.f);
for(int iteration=0;iteration<fbAuctionIterations;iteration++){
fill(increments.begin(),increments.end(),0.f);
for(int si=0;si<samples;si++){const St&s=cur[(size_t)si*cur.size()/samples];
fill(bidMax.begin(),bidMax.end(),0.f);fill(bidSecond.begin(),bidSecond.end(),0.f);
for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;
const short*ic=origIC.data()+(size_t)x*HK;const float*iv=origIV.data()+(size_t)x*HK;int first=-1;float b1=-1e10f,b2=-1e10f;
for(int i=0;i<HK;i++){int y=ic[i];if(y<0)break;if(placed(s,y))continue;float v=iv[i]-aucIn[y];if(v>b1){b2=b1;b1=v;first=y;}else b2=max(b2,v);}
if(first>=0&&b2> -1e9f){float gap=max(0.f,b1-b2);if(gap>bidMax[first]){bidSecond[first]=bidMax[first];bidMax[first]=gap;}else bidSecond[first]=max(bidSecond[first],gap);}
}}
for(int x=0;x<n;x++)increments[x]+=float(fbInAu/samples)*bidSecond[x];
}
for(int x=0;x<n;x++)aucIn[x]+=increments[x];
}
for(int x=0;x<n;x++){tmp.clear();for(int j=0;j<HK;j++){int y=origIC[(size_t)x*HK+j];if(y<0)break;tmp.emplace_back(origIV[(size_t)x*HK+j]-aucIn[y],(short)y);}
sort(tmp.begin(),tmp.end(),[](auto a,auto b){return a.first>b.first;});for(int j=0;j<(int)tmp.size();j++){hIV[(size_t)x*HK+j]=tmp[j].first;hIC[(size_t)x*HK+j]=tmp[j].second;}}
}
}''')
        rep("buildRev(hOC,rOs,rOx,rOi);if(k==0)buildRev(hIC,rIs,rIx,rIi);","buildRev(hOC,rOs,rOx,rOi);if(k==0||fbInAu>0)buildRev(hIC,rIs,rIx,rIi);")
        rep("if(rd>0&&!spIid){fbAuction=1.0;fbHG=FBHG10;fbHM=4;fbHB=FBHB10;}","if(rd>0&&!spIid){fbAuction=1.0;fbHG=FBHG10;fbHM=4;fbHB=FBHB10;fbInAu=ordFam?.7:0;}")
    return src
open('v14k_rec.cpp','w').write(build(False)); open('v14k_rec6.cpp','w').write(build(True))

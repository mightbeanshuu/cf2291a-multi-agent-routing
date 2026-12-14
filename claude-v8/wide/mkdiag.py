import sys
src=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14a1/submission.cpp').read()
def rep(a,b):
    global src
    assert src.count(a)==1,(src.count(a),a[:80]);src=src.replace(a,b)
# globals
rep('static double fbKill=1e9;','static double fbKill=1e9;static int gDiag=-1;static double dgGen=0,dgSel=0,dgExp=0;')
# start-of-loop timer
rep('for(int k=0;k<n;k++){\nif(timeUp()){if(!fbClock',
 'if(gDiag<0)gDiag=getenv("ROUTE_DIAG")?1:0;double dgT0=fbClock?fbClock():0;dgGen=dgSel=dgExp=0;long long dgCand=0,dgStates=0;double dgSets=0,dgMaxSet=0,dgMaxLast=0;int dgL=0;\nfor(int k=0;k<n;k++){\nauto dgA=Clock::now();\nif(timeUp()){if(!fbClock')
rep('const size_t P=np;totalProps+=P;','const size_t P=np;totalProps+=P;auto dgB=Clock::now();dgGen+=chrono::duration<double>(dgB-dgA).count();dgCand+=P;dgStates+=cur.size();')
rep('cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}\n}',
 '''cur.swap(nxt);if(inc){xB.swap(yB);xF.swap(yF);xD.swap(yD);}
dgSel+=chrono::duration<double>(Clock::now()-dgB).count();
if(gDiag&&(k%25==12)){vector<uint64_t> hs;vector<int> lc(n,0);for(auto&s:cur){hs.push_back(s.h);lc[s.last]++;}sort(hs.begin(),hs.end());int ds=0,mx=0,run=0;for(size_t i=0;i<hs.size();i++){if(i==0||hs[i]!=hs[i-1]){ds++;run=1;}else run++;mx=max(mx,run);}int ml=*max_element(lc.begin(),lc.end());
dgSets+=ds/(double)cur.size();dgMaxSet+=mx;dgMaxLast+=ml;dgL++;if(gDiag>1)fprintf(stderr,"DL rd %d k %d W %zu sets %d maxSet %d maxLast %d\\n",fbRd,k,cur.size(),ds,mx,ml);}
}''')
rep('fbWavg=weSum/n;','fbWavg=weSum/n;if(gDiag){double tt=(fbClock?fbClock():0)-dgT0;fprintf(stderr,"DR rd %d Wcap %d Weavg %.0f time %.3f gen %.3f sel %.3f cand/state %.1f exp/s %.2fM setfrac %.3f maxSet %.1f maxLast %.1f D1 %d D2 %d K %d HT %.2f au %.1f\\n",fbRd,W,weSum/n,tt,dgGen,dgSel,dgCand/(double)max(1LL,dgStates),dgCand/tt/1e6,dgSets/max(1,dgL),dgMaxSet/max(1,dgL),dgMaxLast/max(1,dgL),D1,D2,K,fbHT,fbAuction);}')
open(sys.argv[1],'w').write(src)

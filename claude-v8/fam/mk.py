# mk.py OUT [dev] [KEY=VAL...] : v14a1 + fam patches. dev -> env knobs ROUTE_EWF/EWM/SPWMAX/DIAG
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
outp=sys.argv[1];dev='dev' in sys.argv[2:];P=dict(a.split('=',1) for a in sys.argv[2:] if '=' in a)
src=open(R+'/releases/v14a1/submission.cpp').read()
def rep(a,b):
    global src
    assert src.count(a)==1,(src.count(a),a[:90]);src=src.replace(a,b)
NAME=P.get('NAME','v14fdev')
L0=src.split('\n')[0]
src=src.replace(L0,'// %s: v14a1 + sparse-iid family only: %s'%(NAME,P.get('DESC','early-wide beam schedule')),1)
# globals
rep('static std::vector<float> gARC;','static double fbEWF=0,fbEWM=1;static int fbDG=0;static std::vector<float> gARC;')
# lazy memory: history per layer offsets, aux buffers on demand
rep('vector<int> hp((size_t)n*W);vector<short> ha((size_t)n*W);','vector<int> hp;vector<short> ha;vector<size_t> ho(n+1,0);hp.reserve((size_t)n*min(W,fbW0>0?fbW0:W));ha.reserve(hp.capacity());')
rep('props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));','props.resize((size_t)min(W,4000)*min(n,D2+8));pm.resize(props.size());')
rep('if(inc){xB.resize((size_t)W*AB);yB.resize((size_t)W*AB);xF.resize((size_t)W*n);yF.resize((size_t)W*n);xD.resize((size_t)W*2);yD.resize((size_t)W*2);}',
    'auto aRs=[&](vector<uint8_t>&b,vector<float>&f,vector<double>&d,size_t m){if(d.size()<2*m){b.resize(m*AB);f.resize(m*n);d.resize(2*m);}};')
rep('const int idx=(int)nxt.size()-1;hp[(size_t)k*W+idx]=q.parent;ha[(size_t)k*W+idx]=(short)t;c.hist=idx;',
    'const int idx=(int)nxt.size()-1;hp[ho[k]+idx]=q.parent;ha[ho[k]+idx]=(short)t;c.hist=idx;')
rep('nxt.clear();\nif(fbSelA)','nxt.clear();\nif(fbSelA)')
rep('for(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);',
    'ho[k+1]=ho[k]+uniq.size();hp.resize(ho[k+1]);ha.resize(ho[k+1]);if(inc)aRs(yB,yF,yD,uniq.size());\nfor(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);')
rep('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){','if(inc&&k==0)aRs(xB,xF,xD,cur.size());\nif(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){')
rep('const int t=ha[(size_t)k*W+idx];if(nx>=0)v+=W0[(size_t)t*n+nx];nx=t;idx=hp[(size_t)k*W+idx];','const int t=ha[ho[k]+idx];if(nx>=0)v+=W0[(size_t)t*n+nx];nx=t;idx=hp[ho[k]+idx];')
rep('order[k]=sm[ha[(size_t)k*W+idx]];idx=hp[(size_t)k*W+idx];','order[k]=sm[ha[ho[k]+idx]];idx=hp[ho[k]+idx];')
# early-wide schedule
rep('const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock;if(ctl)ctT=fbClock();',
    'const bool ctl=fbSoft>0&&fbCtl&&(bool)fbClock;if(ctl)ctT=fbClock();const bool ew=ctl&&fbEWM!=1;const int EWk=(int)(fbEWF*n);auto ewR=[&](int k){return fbEWM*max(0,EWk-k)+(double)(n-max(k,EWk));};if(ew)We=(int)min((double)W,We*fbEWM*n/ewR(0));')
rep('want=(fbSoft-now)/(n-k);','want=ew?(fbSoft-now)*(k<EWk?fbEWM:1.)/ewR(k):(fbSoft-now)/(n-k);')
rep('weSum+=We;const int W2e','if(ew&&k==EWk&&k>0)We=max(64,(int)(We/fbEWM));\nif(fbDG&&(k%45==0||k==n-1))cerr<<"k "<<k<<" We "<<We<<" t "<<(fbClock?fbClock():0)<<"\\n";\nweSum+=We;const int W2e')
# driver: sparse only
if dev:
    drv='fbEWF=spIid&&getenv("ROUTE_EWF")?atof(getenv("ROUTE_EWF")):0;fbEWM=spIid&&getenv("ROUTE_EWM")?atof(getenv("ROUTE_EWM")):1;fbDG=getenv("ROUTE_DIAG")!=nullptr;const int FBWMAX=spIid&&getenv("ROUTE_SPWMAX")?atoi(getenv("ROUTE_SPWMAX")):FBWMAX0;'
else:
    drv='fbEWF=spIid?%s:0;fbEWM=spIid?%s:1;const int FBWMAX=spIid?%s:FBWMAX0;'%(P['EWF'],P['EWM'],P['SPWMAX'])
rep('const int FBDUAL=0;const int FBWMAX=FBWMAX0;','const int FBDUAL=0;'+drv)
open(outp,'w').write(src);print(len(src.encode()),'bytes')

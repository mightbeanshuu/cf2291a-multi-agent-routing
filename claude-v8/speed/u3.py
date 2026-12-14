# mask walk also for unrestricted states when, in the previous depth, most scanned agents were not yet allowed (window start > k);
# both paths give the same proposals in the same order, the choice only affects speed
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('size_t np=0;\n','size_t np=0;const bool useF=fbSF<.45*fbSC&&D1>=D2&&!useGood;fbSC=fbSF=0;\n')
rep('if(restricted){const uint64_t*em=EM.data()+(size_t)dc*WD,*fm','if(restricted||useF){const uint64_t*em=restricted?EM.data()+(size_t)dc*WD:EM.data()+(size_t)(n-1)*WD,*fm')
rep('rdone:continue;}','rdone:if(!restricted){fbSC+=cnt;fbSF+=found;}continue;}')
rep('aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}\n','aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}\nfbSC+=cnt;fbSF+=found;\n')
rep('static int fbInc=1,fbAG=8;','static int fbInc=1,fbAG=8;static double fbSC=0,fbSF=0;')
open(sys.argv[2],'w').write(s)

# p16.py IN OUT : drop dead code (unused globals/params/locals, K-neighbour 'good' path, unused lambda) to fit 65535 bytes
import sys,re
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
rep('static double fbAuction=0;static int fbAuctionIterations=4;static bool fbDag=true;static bool fbMandatory=false;','static double fbAuction=0;static int fbAuctionIterations=4;static bool fbDag=true;')
rep('static double fbHR=0,fbHG=0,fbHS=0;','static double fbHR=0,fbHG=0;')
rep('static const std::vector<std::vector<int>>* fbAllow=nullptr;\nstatic double fbLT=0;\n','')
rep('static int fbFC=0,fbFM=1,fbFP=4;\nstatic double fbDK=1.0;\nstatic int fbPC=0,fbLC=0;\n','')
rep('static int cbUsed=0;static double cbScore=0;\n','')
rep(',FBStat*stat=nullptr,int dualMode=0,double dualBand=0,double dualMix=1,const double*potIn=nullptr,const double*potReg=nullptr){',',FBStat*stat=nullptr){')
rep('[&](){return elapsed()>fbHard;},nullptr,rd>0?FBDUAL:0,.2,.5));','[&](){return elapsed()>fbHard;}));')
a=s.index('if(D1<D2||K>0)return {};const bool useGood=false;');b=s.index('vector<unsigned char> adjacency')
s=s[:a]+'if(D1<D2||K>0)return {};\n'+s[b:]
rep('const float hwi=fbHM==2?0.f:fbHM==1?2.f:1.f,hwo=fbHM==1?0.f:fbHM==2?2.f:1.f;const float hcs=1.f/(1+fbHR+fbHR*fbHR),hc0=hcs,hc1=hcs*(float)fbHR,hc2=hcs*(float)(fbHR*fbHR);vector<short> hIC,hOC;vector<float> hIV,hOV,hIF,hOF,hA1,hDI,hLO;','vector<short> hIC,hOC;vector<float> hIV,hOV,hIF,hOF;')
rep('hIF.assign(n,0);hOF.assign(n,0);hA1.assign(n,0);hDI.assign(n,0);hLO.assign(n,0);','hIF.assign(n,0);hOF.assign(n,0);')
rep('const int W2=(fbFC>0?max(2,fbFP):2)*W;','const int W2=2*W;')
rep('vector<double> samp;vector<uint64_t> skey;','vector<double> samp;')
rep('uniq.clear();skey.clear();','uniq.clear();')
rep('const bool useF=fbSF<.45*fbSC&&D1>=D2&&!useGood;','const bool useF=fbSF<.45*fbSC;')
rep('const St&s=cur[pi];const int last=s.last,dc=s.dcrit;long long aO=0,aP=0;int cnt=0,found=0;\nconst float*wrow=last>=0?Wt.data()+(size_t)last*n:Z.data();const uint64_t*grow=(useGood&&last>=0)?good.data()+(size_t)last*WD:nullptr;',
    'const St&s=cur[pi];const int last=s.last,dc=s.dcrit;\nconst float*wrow=last>=0?Wt.data()+(size_t)last*n:Z.data();')
rep('int w=s.minRank>>6;if(w>=WD)continue;uint64_t bits=~s.pl[w]&(~0ULL<<(s.minRank&63));','if((s.minRank>>6)>=WD)continue;')
a=s.index('auto nxU=[&]');b=s.index('vector<short> xc0(n)')
s=s[:a]+s[b:]
rep('bool anyPred=false;vector<uint64_t> predB((size_t)n*WD,0);vector<char> hasPred(n,0);','bool anyPred=false;vector<uint64_t> predB((size_t)n*WD,0);')
rep('predB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);hasPred[a]=1;anyPred=true;','predB[(size_t)a*WD+(b>>6)]|=1ULL<<(b&63);anyPred=true;')
open(sys.argv[2],'w').write(s)

# normal-mode diag: total time from fastBeam entry to the first depth step (allocation/precompute), printed at exit
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static int fbW0=0,fbCtl=1;static double gSetup=0;static inline double pnow2(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}')
rep('using namespace std;\nconst int n=I.n,WD=(n+63)>>6;','using namespace std;const double sT0=pnow2();\nconst int n=I.n,WD=(n+63)>>6;')
rep('for(int k=0;k<n;k++){\nif(timeUp())','gSetup+=pnow2()-sT0;for(int k=0;k<n;k++){\nif(timeUp())')
rep('cerr<<"{\\"valid\\":"','cerr<<"SETUP "<<gSetup<<"\\n";cerr<<"{\\"valid\\":"')
open(sys.argv[2],'w').write(s)

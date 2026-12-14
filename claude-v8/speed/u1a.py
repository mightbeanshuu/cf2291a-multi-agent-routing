# exact build-phase trims: computeD suffix-min early exit, minRank via ctz, dead zero terms (pIn/pRg/dBe/dAl, fbMandatory) removed
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('struct CG{int e,rv,sg;};','struct CG{int e,rv,sg,ms;};')
rep('if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau});}}','if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau,0});}for(int i=(int)cg.size()-1,m=1<<29;i>=0;i--)cg[i].ms=m=min(m,cg[i].sg);}')
rep('for(const CG&g:cg){for(const int e=g.e+1;p<e;)','for(const CG&g:cg){if(g.ms+pc>0)break;for(const int e=g.e+1;p<e;)')
open(sys.argv[2],'w').write(s)

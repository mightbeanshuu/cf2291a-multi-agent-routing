# exact build-phase trims: computeD suffix-min early exit, minRank via ctz, dead zero terms (pIn/pRg/dBe/dAl, fbMandatory) removed
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('vector<double> dAl(n,0),dBe(n,0);\n','')
rep('vector<double> pIn(n,0),pRg(n,0);if(potIn)for(int t=0;t<n;t++)pIn[t]=potIn[sm[t]];if(potReg)for(int t=0;t<n;t++)pRg[t]=potReg[sm[t]];\n','')
rep('if(fbMandatory)for(int t=0;t<n;t++)for(int u=0;u<t;u++)if((reach[t][u>>6]>>(u&63))&1)pRg[t]+=(double)(oR[t]*pR[u]-pR[t]*oR[u]);\n','')
rep('if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];else c.val-=dBe[t];c.val+=invB*pRg[t]-pIn[t];','if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];')
rep('double v=cur[i].val-dAl[cur[i].last]-(double)cur[i].cost/(double)I.B;','double v=cur[i].val-(double)cur[i].cost/(double)I.B;')
# minRank: first unplaced via ctz (padding bits >= n are set)
rep('int mr=c.minRank;while(mr<n&&((c.pl[mr>>6]>>(mr&63))&1))mr++;c.minRank=(short)mr;','if(t==c.minRank){int w=t>>6;uint64_t b=~c.pl[w]&(~0ULL<<(t&63));while(!b&&++w<WD)b=~c.pl[w];c.minRank=(short)(w<WD?(w<<6)+__builtin_ctzll(b):n);}')
# computeD: suffix minimum of sg; placed count only grows, so stop once no later group can be tight
rep('struct CG{int e,rv,sg;};','struct CG{int e,rv,sg,ms;};')
rep('if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau});}}','if(rrv[j+1]!=rv&&rv-j<=tau)cg.push_back(CG{j,rv,rv-j-tau,0});}for(int i=(int)cg.size()-1,m=1<<29;i>=0;i--)cg[i].ms=m=min(m,cg[i].sg);}')
rep('for(const CG&g:cg){for(const int e=g.e+1;p<e;)','for(const CG&g:cg){if(g.ms+pc>0)break;for(const int e=g.e+1;p<e;)')
rep('bool ok=(cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1))||restricted)&','bool ok=(cnt<D1||found<FBKMIN||(grow&&((grow[t>>6]>>(t&63))&1)))&')
open(sys.argv[2],'w').write(s)

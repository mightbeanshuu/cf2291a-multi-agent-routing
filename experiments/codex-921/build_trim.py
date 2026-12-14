from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE.parent/'codex-919/baseline.cpp').read_text()
def rep(a,b):
    global s
    assert s.count(a)==1,(a[:90],s.count(a))
    s=s.replace(a,b)

rep('static double fbAuction=0;', 'static bool fbTrim=true;static long long trimCopied=0,trimFull=0;\nstatic double fbAuction=0;')
rep('short last,minRank,dcrit,U;};','short last,minRank,dcrit,U,high;};')
rep('s.cost=Csm;s.last=-1;', 's.cost=Csm;s.last=-1;s.high=-1;')
rep('vector<uint8_t> xB;vector<float> xF;', 'vector<uint8_t> baseB(AB);vector<float> baseF(n);double baseD[2];uint64_t empty[8]={};for(int t=n;t<WD*64;t++)empty[t>>6]|=1ULL<<(t&63);\nvector<uint8_t> xB;vector<float> xF;')
rep('X=mkX();\nfor(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;fbFull', '''X=mkX();
if(fbTrim)fbFull(X,empty,0,baseB.data(),baseF.data(),baseD,false);
for(size_t i=0;i<cur.size();i++){const size_t z=cur[i].hist;
if(fbTrim&&k>0){int end=min(n,cur[i].high+2*fbHB+1);memcpy(xB.data()+z*AB+end,baseB.data()+end,n-end);}
fbFull''')
rep('const St&s=cur[pi];const int last=s.last,dc=s.dcrit;', '''const St&s=cur[pi];const int last=s.last,dc=s.dcrit;
if(fbTrim&&inc&&(anyPred||maxL>k||dc<n-1||D2>2*fbHB)){
    const int end=min(n,s.high+2*fbHB+1);const size_t z=s.hist;
    memcpy(xB.data()+z*AB+end,baseB.data()+end,n-end);
    memcpy(xF.data()+z*n+end,baseF.data()+end,(n-end)*sizeof(float));
}''')
rep('c.h^=zh[t];c.cost+=q.reg;', 'c.h^=zh[t];c.high=max<int>(c.high,t);c.cost+=q.reg;')
old='if(!own){const int m0=cur[q.parent].minRank,ml=n-m0;const uint8_t*sb=xB.data()+z0*AB;memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+z0*n+m0,ml*sizeof(float));}d[0]=xD[z0*2];d[1]=xD[z0*2+1];}fbUpd(X,c.pl,t,b,lo,d,o);'
rep(old,'''const int end=fbTrim?min(n,cur[q.parent].high+2*fbHB+1):n;
const int end2=fbTrim?min(n,c.high+2*fbHB+1):n;
if(!own){const int m0=cur[q.parent].minRank,ml=end-m0;const uint8_t*sb=xB.data()+z0*AB;
memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+z0*n+m0,ml*sizeof(float));}
d[0]=xD[z0*2];d[1]=xD[z0*2+1];
trimCopied+=(1+5*o)*ml;trimFull+=(1+5*o)*(n-m0);}
if(end2>end){memcpy(b+end,baseB.data()+end,end2-end);if(o){memcpy(b+n+end,baseB.data()+n+end,end2-end);memcpy(lo+end,baseF.data()+end,(end2-end)*sizeof(float));}}
fbUpd(X,c.pl,t,b,lo,d,o);
#ifdef TRIM_AUDIT
if(o){vector<uint8_t> checkB(AB);vector<float> checkF(n);double checkD[2];
fbFull(X,c.pl,c.minRank,checkB.data(),checkF.data(),checkD,false);
for(int x=c.minRank;x<n;x++)if(!placed(c,x)){
const int qi=x<end2?b[x]:baseB[x],qo=x<end2?b[n+x]:baseB[n+x];const float f=x<end2?lo[x]:baseF[x];
if(qi!=checkB[x]||qo!=checkB[n+x]||fabs(f-checkF[x])>1e-7){fprintf(stderr,"trim mismatch k=%d x=%d hi=%d indices=%d/%d,%d/%d values=%.9g/%.9g\\n",k,x,c.high,qi,checkB[x],qo,checkB[n+x],f,checkF[x]);abort();}}
if(fabs(d[0]-checkD[0])>1e-5||fabs(d[1]-checkD[1])>1e-5)abort();}
#endif
''')
(HERE/'trim-full.cpp').write_text(s)
(HERE/'trim.h').write_text(s[:s.index('typedef unsigned long long ull;')])
driver=(HERE.parent/'codex-918/smooth.cpp').read_text().replace('beam-smooth.h','trim.h')
driver=driver.replace('fbSmooth=setting("DB_WEIGHT",0);','fbTrim=setting("DB_WEIGHT",1)!=0;')
driver=driver.replace('fbHB=setting("DB_BAND",96);','fbHB=setting("DB_BAND",96);')
driver=driver.replace('"{\\"seconds\\":%.6f}\\n",double(clock()-start)/CLOCKS_PER_SEC',
    '"{\\"seconds\\":%.6f,\\"copied\\":%lld,\\"full\\":%lld}\\n",double(clock()-start)/CLOCKS_PER_SEC,trimCopied,trimFull')
(HERE/'trim.cpp').write_text(driver)

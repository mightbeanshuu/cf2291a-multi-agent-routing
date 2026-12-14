# stat1.py IN OUT : survivor statistics per layer
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static int fbW0=0,fbCtl=1;static double ST[16];')
rep('size_t np=0;const bool useF','vector<size_t> pst(cur.size()+1,0);size_t np=0;const bool useF')
rep('const St&s=cur[pi];const int last=s.last,dc=s.dcrit;','pst[pi]=np;const St&s=cur[pi];const int last=s.last,dc=s.dcrit;')
rep('const size_t P=np;totalProps+=P;','const size_t P=np;totalProps+=P;pst[cur.size()]=np;')
rep('const double thr=samp[want];','const double thr=samp[want];if(W>=1000){ST[0]++;ST[1]+=cur.size();ST[2]+=P;double mx=-1e300;for(size_t i=0;i<P;i++)mx=max(mx,pm[i]);int npar=0;double ub=0;\n'
 'for(size_t pi=0;pi<cur.size();pi++){int c=0,last=-1;for(size_t i=pst[pi];i<pst[pi+1];i++)if(pm[i]>=thr){c++;last=i-pst[pi];}if(c){npar++;ST[4]+=last;ST[5]+=pst[pi+1]-pst[pi];ST[6]+=c;}\n'
 'double bm=-1e300;for(size_t i=pst[pi];i<pst[pi+1];i++)bm=max(bm,pm[i]);if(pst[pi+1]>pst[pi]){ST[7]+=bm<thr;}}\n'
 'ST[3]+=npar;ST[8]+=(mx-thr);}')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f layers %.0f avgW %.0f P/parent %.1f parents-with-survivor %.3f survivors/parent %.2f lastSurvivorIdx %.1f of %.1f\\n",fbSecUsed,ST[0],ST[1]/ST[0],ST[2]/ST[1],ST[3]/ST[1],ST[6]/ST[3],ST[4]/ST[3],ST[5]/ST[3]);')
open(sys.argv[2],'w').write(s)

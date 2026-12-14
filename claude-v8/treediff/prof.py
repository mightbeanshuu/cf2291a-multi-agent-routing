# prof.py IN OUT : c5 + per-phase beam timers (printed at FBT) + -DXUPD=r extra fbUpd calls per kept child on an L1 scratch
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('static long long fbCostOff=0;','static long long fbCostOff=0;static double tA_=0,tG_=0,tS_=0,tC_=0,tU_=0;static long long nKid=0,nOwn=0,nCpyB=0,nLay=0,nSt=0;static short scrG[512];static double scrD[2];\nstatic inline double nowS(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}')
rep('for(int k=0;k<n;k++){\nif(timeUp())','for(int k=0;k<n;k++){double q0_=nowS();nLay++;nSt+=cur.size();\nif(timeUp())')
rep('const double pOff=cur[0].val','double q1_=nowS();tA_+=q1_-q0_;const double pOff=cur[0].val')
rep('const size_t P=np;totalProps+=P;','double q2_=nowS();tG_+=q2_-q1_;const size_t P=np;totalProps+=P;')
rep('if(inc){pc.assign(cur.size(),0);','double q3_=nowS();tS_+=q3_-q2_;if(inc){pc.assign(cur.size(),0);')
rep('if(nxt.empty())return {};\ncur.swap(nxt);','tC_+=nowS()-q3_;if(nxt.empty())return {};\ncur.swap(nxt);')
rep('if(!own){const int m0=c.minRank;if(o)memcpy','nKid++;if(own)nOwn++;else nCpyB+=2*(n-c.minRank);\n#ifdef XUPD\nfor(int r_=0;r_<XUPD;r_++)fbUpd(X,c.pl,t,scrG,scrD,o);\n#endif\nif(!own){const int m0=c.minRank;if(o)memcpy')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f\\n",fbSecUsed);fprintf(stderr,"PROF auc+full %.3f gen %.3f sel %.3f child %.3f | layers %lld states %lld kids %lld own %.2f cpyB/kid %.0f\\n",tA_,tG_,tS_,tC_,nLay,nSt,nKid,(double)nOwn/nKid,(double)nCpyB/max(1LL,nKid-nOwn));')
open(sys.argv[2],'w').write(s)

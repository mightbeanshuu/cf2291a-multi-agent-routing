import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static int fbW0=0,fbCtl=1;static double PT[8];static inline double pnow(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}')
rep('weSum+=We;const int W2e=(int)(selMul*We);','weSum+=We;const int W2e=(int)(selMul*We);double pt0=pnow();')
rep('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev','double pt1=pnow();PT[0]+=pt1-pt0;if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){buildRev')
if 'size_t np=0' in s: s=s.replace('size_t np=0','double pt2=pnow();PT[1]+=pt2-pt1;size_t np=0',1)
else: rep('props.clear();pm.clear();\nfor(int pi=0;','double pt2=pnow();PT[1]+=pt2-pt1;props.clear();pm.clear();\nfor(int pi=0;')
s=s.replace('const size_t P=','double pt3=pnow();PT[2]+=pt3-pt2;const size_t P=')
rep('uniq.clear();skey.clear();','double pt4=pnow();PT[3]+=pt4-pt3;uniq.clear();skey.clear();')
rep('nxt.clear();\nif(fbSelA)','double pt5=pnow();PT[4]+=pt5-pt4;nxt.clear();\nif(fbSelA)')
rep('if(nxt.empty())return {};\ncur.swap(nxt);if(inc)','PT[5]+=pnow()-pt5;if(nxt.empty())return {};\ncur.swap(nxt);if(inc)')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f  auction %.3f aux %.3f props %.3f sel %.3f dedup %.3f build %.3f\\n",fbSecUsed,PT[0],PT[1],PT[2],PT[3],PT[4],PT[5]);')
open(sys.argv[2],'w').write(s)

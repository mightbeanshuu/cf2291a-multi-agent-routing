# build children in place in nxt (one St copy instead of two)
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('for(int id:uniq){const Pr&q=props[id];St c=cur[q.parent];const int t=q.t;','for(int id:uniq){const Pr&q=props[id];nxt.push_back(cur[q.parent]);St&c=nxt.back();const int t=q.t;')
rep('if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;continue;}c.dcrit=(short)d;}\nconst int idx=(int)nxt.size();','if(k+1<n){int d=computeD(c,k+1);if(d<0){deadCount++;nxt.pop_back();continue;}c.dcrit=(short)d;}\nconst int idx=(int)nxt.size()-1;')
rep('nxt.push_back(c);}','}')
open(sys.argv[2],'w').write(s)

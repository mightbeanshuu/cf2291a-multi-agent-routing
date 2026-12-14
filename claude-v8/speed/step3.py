# computeD: walk a precomputed rR-in-deadline-order array (sentinel at n) instead of rR[rord[j]] twice per step
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('vector<int> startJ(n+2,n);','vector<int> rrv(n+1,-1);for(int j=0;j<n;j++)rrv[j]=rR[rord[j]];vector<int> startJ(n+2,n);')
rep('''while(j<n){int a=rord[j],rv=rR[a];if(rv>=nearEnd)break;if(!placed(s,a))c++;
if(j+1==n||rR[rord[j+1]]!=rv){int cap=rv-kN+1;if(c>cap)return -1;if(c==cap)return rv;}j++;}''','''for(;j<n;j++){const int rv=rrv[j];if(rv>=nearEnd)break;c+=!placed(s,rord[j]);if(rrv[j+1]!=rv){const int cap=rv-kN+1;if(c>=cap)return c>cap?-1:rv;}}''')
open(sys.argv[2],'w').write(s)

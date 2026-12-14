import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static double PT[8];','static double PT[8];static long long PC[8];')
rep('while(j<n){int a=rord[j],rv=rR[a];if(rv>=nearEnd)break;','PC[0]++;while(j<n){PC[1]++;int a=rord[j],rv=rR[a];if(rv>=nearEnd)break;')
rep('if(nearEnd<=n-2){int mn=sufMin[nearEnd];','PC[2]+=nearEnd<=n-2;if(nearEnd<=n-2){int mn=sufMin[nearEnd];')
rep('const size_t P=props.size();totalProps+=P;','const size_t P=props.size();totalProps+=P;PC[3]+=P;PC[4]+=cur.size();')
rep('"FBT %.4f  auction','"maxW %d cD %lld it %lld tail %lld props %lld states %lld\\nFBT %.4f  auction')
rep('fbSecUsed,PT[0]','gMaxW,PC[0],PC[1],PC[2],PC[3],PC[4],fbSecUsed,PT[0]')
rep('int maxW=0;for(int t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);','int maxW=0;for(int t=0;t<n;t++)if(rR[t]<n-1)maxW=max(maxW,rR[t]-lR[t]+1);gMaxW=maxW;')
rep('static long long PC[8];','static long long PC[8];static int gMaxW;')
open(sys.argv[2],'w').write(s)

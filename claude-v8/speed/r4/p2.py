# p2.py IN OUT : predecessor check via CSR of nonzero (word,mask) pairs instead of a WD-word scan
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:60],s.count(a));s=s.replace(a,b)
rep('if((F&4)&&ok&&hasPred[t]){const uint64_t*pb=predB+(size_t)t*WD;for(int x=0;x<WD;x++)if(pb[x]&~pl[x]){ok=false;break;}}',
    'if((F&4)&&ok){for(int j=pS[t],e=pS[t+1];j<e;j++)if(pM[j]&~pl[pW[j]]){ok=false;break;}}')
rep('const uint64_t*__restrict predB,const char*__restrict hasPred,','const int*__restrict pS,const uint8_t*__restrict pW,const uint64_t*__restrict pM,')
rep('const uint64_t*,const char*,const float*,const float*,int,','const int*,const uint8_t*,const uint64_t*,const float*,const float*,int,')
rep('cO2.data(),cP2.data(),predB.data(),hasPred.data(),wrow,','cO2.data(),cP2.data(),pS.data(),pW.data(),pM.data(),wrow,')
rep('vector<int> rord(n);','vector<int> pS(n+1,0);vector<uint8_t> pW;vector<uint64_t> pM;for(int t=0;t<n;t++){for(int x=0;x<WD;x++)if(predB[(size_t)t*WD+x]){pW.push_back(x);pM.push_back(predB[(size_t)t*WD+x]);}pS[t+1]=(int)pW.size();}\nvector<int> rord(n);')
open(sys.argv[2],'w').write(s)

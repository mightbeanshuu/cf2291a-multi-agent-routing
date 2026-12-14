# p1: candidate record 24 B -> 12 B: (double value, uint32 parent<<9|t); regret recomputed exactly (integers) for the kept children
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('struct FBPr{long long reg;int parent;short t;};','struct FBQ{int parent,t;};static inline FBQ fbQ(uint32_t v){return FBQ{(int)(v>>9),(int)(v&511)};}')
rep('double*__restrict PM,FBPr*__restrict PP,','double*__restrict PM,uint32_t*__restrict PP,')
rep('{FBPr*r=PP+np++;r->reg=reg;const uint64_t v=(uint32_t)pi|((uint64_t)(uint16_t)t<<32);memcpy(&r->parent,&v,8);}','PP[np++]=(uint32_t)pi<<9|t;')
rep('int,int,double*,FBPr*,size_t,long long*)','int,int,double*,uint32_t*,size_t,long long*)')
rep('typedef FBPr Pr;vector<Pr> props;','vector<uint32_t> props;')
rep('const Pr&q=props[id];','const FBQ q=fbQ(props[id]);',2)
rep('pc[props[id].parent]++','pc[props[id]>>9]++')
rep('cur[props[uniq[ui+6]].parent]','cur[props[uniq[ui+6]]>>9]')
rep('c.cost+=q.reg;','{const St&s=cur[q.parent];long long aO=0,aP=0;const int m=s.minRank;for(int w=m>>6;w<=(t>>6);w++){uint64_t x=~s.pl[w];if(w==(m>>6))x&=~0ULL<<(m&63);if(w==(t>>6))x&=(1ULL<<(t&63))-1;while(x){const int y=(w<<6)+__builtin_ctzll(x);x&=x-1;aO+=oR[y];aP+=pR[y];}}c.cost+=oR[t]*aP-pR[t]*aO;}')
rep("vector<int> pcI,lcC(n,0);vector<Pr> pcP;vector<double> pcM;","")
open(sys.argv[2],'w').write(s)

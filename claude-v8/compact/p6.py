# p6: per-parent cap: the kernel writes a parent's candidates to an L1 scratch, only its top FBKP (by value) go to the global arrays
import sys
s=open(sys.argv[1]).read();K=sys.argv[3] if len(sys.argv)>3 else '24'
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
rep('struct FBQ{','#define FBKP %s\nstruct FBQ{'%K)
rep('if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}','if(np+FBKP>props.size()){props.resize(2*(np+FBKP));pm.resize(2*(np+FBKP));}')
rep('props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));','props.resize((size_t)W*FBKP+n);pm.resize((size_t)W*FBKP+n);vector<float> sV(n+1);vector<uint32_t> sI(n+1);vector<uint64_t> sK(n+1);')
rep('np=gTab[F](','{size_t m=gTab[F](')
rep('pm.data(),props.data(),np,cf);','sV.data(),sI.data(),0,cf);if(m>FBKP){for(size_t i=0;i<m;i++){uint32_t u;memcpy(&u,&sV[i],4);u^=(u>>31)?0xFFFFFFFFu:0x80000000u;sK[i]=(uint64_t)u<<32|sI[i];}nth_element(sK.begin(),sK.begin()+FBKP,sK.begin()+m,greater<uint64_t>());for(int i=0;i<FBKP;i++){uint32_t u=(uint32_t)(sK[i]>>32);u^=(u>>31)?0x80000000u:0xFFFFFFFFu;memcpy(&pm[np+i],&u,4);props[np+i]=(uint32_t)sK[i];}np+=FBKP;}else{memcpy(&pm[np],sV.data(),m*4);memcpy(&props[np],sI.data(),m*4);np+=m;}}')
open(sys.argv[2],'w').write(s)

#!/usr/bin/env python3
"""patch15.py : build claude-v8/v15/v15_unshort.cpp from claude-v8/speed2/v8_unshort.cpp (= m7_unshort + speed2 p5/p7/p8).
v15 changes on top of v8 (all exact at fixed width except (d)):
 (a) lookahead slot pool 2W -> max(W,64)+2 slots (xF/xM/xD). Peak slots in use <= surviving children <= We <= W
     (zero-survivor parents are freed before children are built; the last child of a parent inherits its slot).
     Fallback if the pool is ever empty: the child is dropped (never observed; no crash possible).
 (b) beam back-pointers hp int -> uint16 (W <= 12000 by FBWMAX0 / table widths; clamped to 65535 anyway).
     (a)+(b) pay for p5's 3n-byte index rows: peak memory below m7.
 (c) speed2 v8 itself (p5 maintained lookahead indices, p7 trimmed gen loop, p8) = 1.07x, identical output.
 (d) auction / fbFull refresh period fbAG: 32 for every non-sparse-iid beam, 8 for sparse-iid (unchanged).
 (e) p5 index rows packed: J1|J2<<4 in one byte (HK clamped to 15; release HK = 12) -> 2n bytes per slot."""
import sys
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8'
s=open(R+'/speed2/v8_unshort.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a[:80],s.count(a));s=s.replace(a,b)
# (a) slot pool
rep('if(inc){xF.resize((size_t) 2*W*n);xM.resize((size_t) 6*W*n);xD.resize((size_t) 4*W);for(int i=2*W-1;i>0;i--)fr. push_back(i);}',
    'if(inc){const int PS=max(W,64)+2;xF.resize((size_t) PS*n);xM.resize((size_t) 3*PS*n);xD.resize((size_t) 2*PS);for(int i=PS-1;i>0;i--)fr. push_back(i);}')
rep('if(!own){z=fr.back();fr.pop_back();}','if(!own){if(fr.empty()){nxt.pop_back();continue;}z=fr.back();fr.pop_back();}')
# (b) uint16 back-pointers
rep('vector<int>hp((size_t) n*W);','if(W>65535)W=65535;vector<uint16_t>hp((size_t) n*W);')
# (d) refresh period
rep('fbAuction=ordFam?0.0:1.0;','fbAG=spIid?8:32;fbAuction=ordFam?0.0:1.0;')
# (e) pack the two out-candidate indices J1|J2<<4 into one byte row (HK <= 15): index rows 3n -> 2n bytes per slot
rep('const int HK=max(2,fbHK);','const int HK=min(15,max(2,fbHK));')
rep('uint8_t*__restrict MI=M,*__restrict MJ1=M+n,*__restrict MJ2=M+2*n;','uint8_t*__restrict MI=M,*__restrict MJ=M+n;',2)
rep('if(a0<0){HO+=r.s;MJ1[x]=MJ2[x]=(uint8_t)HK;}','if(a0<0){HO+=r.s;MJ[x]=(uint8_t)(HK|HK<<4);}')
rep('G[a0]+=r.d;HO+=r.s;MJ1[x]=0;MJ2[x]=(uint8_t)(a1<0?HK:1);}','G[a0]+=r.d;HO+=r.s;MJ[x]=(uint8_t)((a1<0?HK:1)<<4);}')
rep('else HO+=hOF[x]+auc[x];MJ1[x]=(uint8_t)j;MJ2[x]=(uint8_t)j2;}}}','else HO+=hOF[x]+auc[x];MJ[x]=(uint8_t)(j|j2<<4);}}}')
rep('const int j=MJ1[t],j2=MJ2[t];','const int j=MJ[t]&15,j2=MJ[t]>>4;')
rep('const int j1=MJ1[x],j2=MJ2[x];','const int j1=MJ[x]&15,j2=MJ[x]>>4;')
rep('MJ1[x]=(uint8_t)j2;MJ2[x]=(uint8_t)j3;}else{d1+=hOF[x]-ov[idx];MJ1[x]=(uint8_t)HK;}}','MJ[x]=(uint8_t)(j2|j3<<4);}else{d1+=hOF[x]-ov[idx];MJ[x]=(uint8_t)(HK|j2<<4);}}')
rep('MJ2[x]=(uint8_t)nj;}}','MJ[x]=(uint8_t)(j1|nj<<4);}}')
rep('memcpy(mo+m1,mp+m1,n-m1);memcpy(mo+n+m1,mp+n+m1,n-m1);memcpy(mo+2*n+m1,mp+2*n+m1,n-m1);','memcpy(mo+m1,mp+m1,n-m1);memcpy(mo+n+m1,mp+n+m1,n-m1);')
rep('xM.data()+z*3*n','xM.data()+z*2*n',2)
rep('xM.data()+z0*3*n','xM.data()+z0*2*n')
rep('xM.resize((size_t) 3*PS*n);','xM.resize((size_t) 2*PS*n);')
assert 'MJ1' not in s and 'MJ2' not in s and '3*n' not in s.split('static std::vector<int>hbLS')[0].split('static void fbFull')[1]
open(R+'/v15/v15_unshort.cpp','w').write(s);print('ok',len(s))

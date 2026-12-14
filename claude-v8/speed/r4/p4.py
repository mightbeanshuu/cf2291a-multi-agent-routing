# p4.py IN OUT : per-slot float G[x] = hV[x][qi[x]] + (lo[x] + auction[x]) kept current, so the kernel reads one float per candidate
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
# kernel
rep('const float*__restrict wrow,const float*__restrict hV,const int H1,const uint8_t*__restrict aPI,const float*__restrict aLO,const float*__restrict auc,',
    'const float*__restrict wrow,const float*__restrict G,')
rep('((F&1)?Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])):0.0)','((F&1)?Hb-ht*(double)G[t]:0.0)')
rep('const float*,const float*,int,const uint8_t*,const float*,const float*,double,','const float*,const float*,double,')
rep('wrow,hV.data(),H1,aPI,aLO,auction.data(),base,','wrow,aG,base,')
rep('double Hb=0;const uint8_t*aPI=nullptr;const float*aLO=nullptr;','double Hb=0;const float*aG=nullptr;')
rep('if(inc){const size_t z=s.hist;aPI=xB.data()+z*AB;aLO=xF.data()+z*n;Hb=','if(inc){const size_t z=s.hist;aG=xF.data()+z*n2+n;Hb=')
# slot float block = lo[n] then G[n]
rep('if(inc){xB.resize((size_t)2*W*AB);xF.resize((size_t)2*W*n);','const size_t n2=2*n;if(inc){xB.resize((size_t)2*W*AB);xF.resize((size_t)2*W*n2);')
rep('fullAux(cur[i],xB.data()+z*AB,xF.data()+z*n,xD.data()+z*2,k>0);','fullAux(cur[i],xB.data()+z*AB,xF.data()+z*n2,xD.data()+z*2,k>0);')
rep('float*lo=xF.data()+z*n;double*d=xD.data()+z*2;','float*lo=xF.data()+z*n2;double*d=xD.data()+z*2;')
rep('memcpy(lo+m0,xF.data()+z0*n+m0,ml*sizeof(float));','memcpy(lo+m0,xF.data()+z0*n2+m0,ml*sizeof(float));memcpy(lo+n+m0,xF.data()+z0*n2+n+m0,ml*sizeof(float));')
# fullAux: G pass
rep('if(j<HK){const int j2=nxU(s.pl,oc,j+1);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auction[x];}else HO+=hOF[x]+auction[x];}}\nd[0]=A;d[1]=HO;};',
    'if(j<HK){const int j2=nxU(s.pl,oc,j+1);lo[oc[j]]+=ov[j]-(j2<HK?ov[j2]:hOF[x]);HO+=ov[j]+auction[x];}else HO+=hOF[x]+auction[x];}}\n'
    'float*G=lo+n;for(int ww=s.minRank>>6;ww<WD;ww++){uint64_t bb=~s.pl[ww];while(bb){const int x=(ww<<6)+__builtin_ctzll(bb);bb&=bb-1;G[x]=hV[(size_t)x*H1+qi[x]]+(lo[x]+auction[x]);}}\n'
    'd[0]=A;d[1]=HO;};')
# updAux: refresh G after each change (only when o; otherwise the next layer recomputes everything)
rep('auto updAux=[&](const St&c,int t,uint8_t*b,float*lo,double*d,bool o){uint8_t*qi=b,*q1=b+n;const uint64_t*pl=c.pl;',
    'auto updAux=[&](const St&c,int t,uint8_t*b,float*lo,double*d,bool o){uint8_t*qi=b,*q1=b+n;const uint64_t*pl=c.pl;float*G=lo+n;auto ug=[&](int y){G[y]=hV[(size_t)y*H1+qi[y]]+(lo[y]+auction[y]);};')
rep('if(j<HK){const int j2=nxU(pl,oc,j+1);lo[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);d[1]-=ov[j]+auction[t];}',
    'if(j<HK){const int j2=nxU(pl,oc,j+1);lo[oc[j]]-=ov[j]-(j2<HK?ov[j2]:hOF[t]);ug(oc[j]);d[1]-=ov[j]+auction[t];}')
rep('d[0]+=(ni<HK?hIV[(size_t)x*HK+ni]:hIF[x])-hIV[(size_t)x*HK+idx];qi[x]=(uint8_t)ni;}',
    'd[0]+=(ni<HK?hIV[(size_t)x*HK+ni]:hIF[x])-hIV[(size_t)x*HK+idx];qi[x]=(uint8_t)ni;if(o)ug(x);}')
rep('lo[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);d[1]+=ov[j2]-ov[j];}','lo[oc[j2]]+=ov[j2]-(j3<HK?ov[j3]:hOF[x]);ug(oc[j2]);d[1]+=ov[j2]-ov[j];}')
rep('if(j2>idx)lo[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);}}};','if(j2>idx){lo[oc[j]]+=ov[idx]-(j2<HK?ov[j2]:hOF[x]);ug(oc[j]);}}}};')
open(sys.argv[2],'w').write(s)

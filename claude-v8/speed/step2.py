import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('auto fullAux=[&](const St&s,uint8_t*b,float*lo,double*d){','auto fullAux=[&](const St&s,uint8_t*b,float*lo,double*d,bool kp){')
rep('const int i=nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=(uint8_t)i;A+=i<HK?hIV[(size_t)x*HK+i]:hIF[x];','const int i=kp?qi[x]:nxU(s.pl,hIC.data()+(size_t)x*HK,0);qi[x]=(uint8_t)i;A+=hV[(size_t)x*H1+i];')
rep('auto updAux=[&](const St&c,int t,uint8_t*b,float*lo,double*d){','auto updAux=[&](const St&c,int t,uint8_t*b,float*lo,double*d,bool o){')
rep('{const int i=qi[t];d[0]-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];const short*oc','{const int i=qi[t];d[0]-=i<HK?hIV[(size_t)t*HK+i]:hIF[t];if(o){const short*oc')
rep('else d[1]-=hOF[t]+auction[t];}','else d[1]-=hOF[t]+auction[t];}}')
rep('for(int e=rOs[t];e<rOs[t+1];e++){const int x=rOx[e]','if(o)for(int e=rOs[t];e<rOs[t+1];e++){const int x=rOx[e]')
rep('fullAux(cur[i],xB.data()+i*AB,xF.data()+i*n,xD.data()+i*2);','fullAux(cur[i],xB.data()+i*AB,xF.data()+i*n,xD.data()+i*2,k>0);')
rep('if(inc&&k+1<n&&!(fbAuction>0&&(k+1)%fbAG==0)){uint8_t*b','if(inc&&k+1<n){const bool o=!(fbAuction>0&&(k+1)%fbAG==0);uint8_t*b')
rep('memcpy(b+m0,sb+m0,ml);memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+(size_t)q.parent*n+m0,ml*sizeof(float));}','memcpy(b+m0,sb+m0,ml);if(o){memcpy(b+n+m0,sb+n+m0,ml);memcpy(lo+m0,xF.data()+(size_t)q.parent*n+m0,ml*sizeof(float));}}')
rep('updAux(c,t,b,lo,d);}','updAux(c,t,b,lo,d,o);}')
open(sys.argv[2],'w').write(s)

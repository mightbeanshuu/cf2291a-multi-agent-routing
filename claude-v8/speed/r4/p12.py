# p12.py IN OUT : all candidate values still go to pm[] (needed for the exact strided sample), but parent/t/reg (+value) are kept
# only for candidates >= a conservative guess of the threshold (estimated from the first 1/16 of the parents); exact fallback = regenerate
import sys
s=open(sys.argv[1]).read()
def rep(a,b,c=1):
    global s
    assert s.count(a)==c,(a[:70],s.count(a));s=s.replace(a,b)
# kernel
rep('const long long room,const int D2,const int pi,double*__restrict PM,FBPr*__restrict PP,size_t np,long long*cf){\nlong long aO=0,aP=0;',
    'const long long room,const int D2,const int pi,double*__restrict PM,FBPr*__restrict PP,size_t np,long long*cf,const double gs,double*__restrict CV,size_t*ncp){\nsize_t nc=*ncp;long long aO=0,aP=0;')
rep('if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])):0.0);{FBPr*r=PP+np++;r->reg=reg;const uint64_t v=(uint32_t)pi|((uint64_t)(uint16_t)t<<32);memcpy(&r->parent,&v,8);}}}}',
    'if(ok){found++;if(reg<=room){const double v=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auc[t])):0.0);PM[np++]=v;if(v>=gs){CV[nc]=v;FBPr*r=PP+nc++;r->reg=reg;const uint64_t u=(uint32_t)pi|((uint64_t)(uint16_t)t<<32);memcpy(&r->parent,&u,8);}}}}')
rep('done:cf[0]+=cnt;cf[1]+=found;return np;}','done:cf[0]+=cnt;cf[1]+=found;*ncp=nc;return np;}')
rep('double,double,double,double,long long,int,int,double*,FBPr*,size_t,long long*);','double,double,double,double,long long,int,int,double*,FBPr*,size_t,long long*,double,double*,size_t*);')
# generation loop -> lambda gen(cmp)
rep('size_t np=0;const bool useF=fbSF<.45*fbSC&&D1>=D2&&!useGood;fbSC=fbSF=0;\nfor(int pi=0;pi<(int)cur.size();pi++){',
    'size_t np=0,nc=0;double gsU=-1e300;const bool useF=fbSF<.45*fbSC&&D1>=D2&&!useGood;\n'
    'auto gen=[&](bool cmp){np=0;nc=0;fbSC=fbSF=0;gsU=-1e300;const int G0=cmp?max(32,(int)cur.size()/16):1<<30;\n'
    'for(int pi=0;pi<(int)cur.size();pi++){if(pi==G0&&np){const double f=7.2*W2e*pi/((double)np*cur.size());if(f<.5){const size_t st=max<size_t>(1,np/8192);g2.clear();for(size_t i=0;i<np;i+=st)g2.push_back(pm[i]);const size_t r=(size_t)(f*g2.size());nth_element(g2.begin(),g2.begin()+r,g2.end(),[](double a,double b){return a>b;});gsU=g2[r];}}\n')
rep('if(np+n>props.size()){props.resize(2*(np+n));pm.resize(2*(np+n));}','if(np+n>pm.size())pm.resize(2*(np+n));if(nc+n>props.size()){props.resize(2*(nc+n));cv.resize(2*(nc+n));}')
rep('room,D2,pi,pm.data(),props.data(),np,cf);','room,D2,pi,pm.data(),props.data(),np,cf,gsU,cv.data(),&nc);')
rep('if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}}\n}\nconst size_t P=np;totalProps+=P;\nif(!P)return {};\nsel.clear();\nif((int)P<=W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}\nelse{',
    'if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}}\n}};\ngen((double)cur.size()*min(D2,n-k)>=16.0*W2e);\nconst size_t P=np;totalProps+=P;\nif(!P)return {};\nsel.clear();\nif((int)P<=W2e){if(nc<P)gen(false);sel.resize(P);iota(sel.begin(),sel.end(),0);}\nelse{')
rep('nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];\n'
    '{if(sB.size()<P)sB.resize(P);int*q=sB.data();const double*pp=pm.data();size_t m=0;for(size_t i=0;i<P;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}\n'
    'if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}\n'
    'if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}',
    'nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];if(thr<gsU)gen(false);\n'
    '{if(sB.size()<nc)sB.resize(nc);int*q=sB.data();const double*pp=cv.data();size_t m=0;for(size_t i=0;i<nc;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);}\n'
    'if((int)sel.size()<W2e){if(nc<P)gen(false);sel.resize(P);iota(sel.begin(),sel.end(),0);}\n'
    'if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return cv[a]>cv[b];});sel.resize(W2e);}')
rep('else{int&u=uniq[ht[slot].val];if(pm[u]<pm[id])u=id;}}','else{int&u=uniq[ht[slot].val];if(cv[u]<cv[id])u=id;}}')
rep('nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return pm[a]>pm[b];});','nth_element(uniq.begin(),uniq.begin()+We,uniq.end(),[&](int a,int b){return cv[a]>cv[b];});')
rep('typedef FBPr Pr;vector<Pr> props;vector<double> pm;props.resize((size_t)W*min(n,D2+8));pm.resize((size_t)W*min(n,D2+8));',
    'typedef FBPr Pr;vector<Pr> props;vector<double> pm,cv,g2;pm.resize((size_t)W*min(n,D2+8));props.resize((size_t)W*min(n,D2+8)/8+n);cv.resize(props.size());')
open(sys.argv[2],'w').write(s)

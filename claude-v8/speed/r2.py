# admission bound: only proposals >= the W2e-th best value seen so far in this step are stored; buffer compacted every 2*W2e admissions
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('size_t np=0;\nfor(int pi=0;','size_t np=0,NPt=0,nR=(size_t)3*W2e;double Lc=-1e300;\nfor(int pi=0;')
rep('if(ok){found++;if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);PP[np++]=Pr{reg,pi,(short)t};}}',
    'if(ok){found++;if(reg<=room){const double v=base+(double)wrow[t]-invB*(double)reg+(inc?Hb-fbHT*(double)(hV[(size_t)t*H1+aPI[t]]+(aLO[t]+auction[t])):0.0);NPt++;if(v>=Lc){PM[np]=v;PP[np++]=Pr{reg,pi,(short)t};}}}')
rep('''aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}
}
const size_t P=np;totalProps+=P;''','''aO+=oR[t];aP+=pR[t];cnt++;if(cnt>=D2&&found>=FBKMIN)break;}
if(np>=nR){samp.assign(pm.begin(),pm.begin()+np);nth_element(samp.begin(),samp.begin()+(W2e-1),samp.end(),[](double a,double b){return a>b;});Lc=samp[W2e-1];
size_t m=0;for(size_t i=0;i<np;i++)if(pm[i]>=Lc){pm[m]=pm[i];props[m++]=props[i];}np=m;nR=np+2*(size_t)W2e;}
}
const size_t P=NPt;totalProps+=P;''')
rep('''if((int)P<=W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
else{
const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pm[i]);
size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);
nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});const double thr=samp[want];
{sel.resize(P);size_t m=0;for(size_t i=0;i<P;i++){sel[m]=(int)i;m+=pm[i]>=thr;}sel.resize(m);}
if((int)sel.size()<W2e){sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
}''','''sel.resize(np);iota(sel.begin(),sel.end(),0);
if((int)np>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}''')
open(sys.argv[2],'w').write(s)

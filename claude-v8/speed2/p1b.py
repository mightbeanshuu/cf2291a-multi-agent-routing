#!/usr/bin/env python3
# p1.py IN OUT : fused generation + threshold side list (exact).
# fbGen writes every candidate score to pa[] (needed for the strided sample) but writes (score, parent|t, reg)
# only when score >= guess g (branch-free side list). After the sample threshold thr is known, if thr >= g the side
# list holds every candidate with pm >= thr in the original order, so selection runs on it unchanged; otherwise the
# level is regenerated with g = -inf (side list == full arrays, original behaviour).
import sys
s = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a[:80], s.count(a)); s = s.replace(a, b)

rep('float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf){\nlong long aO=0,aP=0;',
    'float*__restrict PM,uint32_t*__restrict PP,long long*__restrict PR,size_t np,long long*cf,float*__restrict PA,const float g,size_t*nsp){size_t ns=*nsp;\nlong long aO=0,aP=0;')
rep('if(reg<=room){PM[np]=base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0);PR[np]=reg;PP[np++]=(uint32_t)pi<<9|t;}',
    'if(reg<=room){const float sc=(float)(base+(double)wrow[t]-invB*(double)reg+((F&1)?Hb-ht*(double)aG[t]:0.0));PA[np++]=sc;if(__builtin_expect(sc>=g,0)){PM[ns]=sc;PR[ns]=reg;PP[ns++]=(uint32_t)pi<<9|t;}}')
rep('done:cf[0]+=cnt;cf[1]+=found;return np;}', 'done:cf[0]+=cnt;cf[1]+=found;*nsp=ns;return np;}')
rep('vector<int>sel,uniq,sB;vector<double>samp;', 'vector<int>sel,uniq,sB;vector<double>samp;float gss=-INFINITY;double thL=NAN,thP=0,thS=0,thE=0,thD=0;')
rep('pm.resize(props.size());pr.reserve(props.size());', 'pm.resize(props.size());vector<float>pa(props.size());pr.reserve(props.size());')
rep('size_t np=0;const bool useF=fbSF<.45*fbSC;fbSC=fbSF=0;for(int pi=0;pi<(int)cur.size();pi++){',
    'size_t np=0,ns=0;const bool useF=fbSF<.45*fbSC;if(thL==thL)gss=(float)(thP-pOff-thS-thE);else gss=-INFINITY;auto gen=[&](float g){np=0;ns=0;fbSC=fbSF=0;for(int pi=0;pi<(int)cur.size();pi++){')
rep('if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}}',
    'if(pr.size()>pm.size()){props.resize(pr.size());pm.resize(pr.size());}if(pr.size()>pa.size())pa.resize(pr.size());}')
rep('pi,pm.data(),props.data(),pr.data(),np,cf);', 'pi,pm.data(),props.data(),pr.data(),np,cf,pa.data(),g,&ns);')
old_sel_start = '}\n}const size_t P=np;totalProps+=P;if(!P)return{};sel.clear();'
i = s.index(old_sel_start); j = s.index('sel.resize(W2e);}\n}', i) + len('sel.resize(W2e);}\n}')
new_sel = r'''}
}};gen(gss);const size_t P=np;totalProps+=P;if(!P)return{};sel.clear();bool all=(int)P<=W2e;float thr=0;double spr=0;
if(!all){const size_t SN=4096;size_t stride=max<size_t>(1,P/SN);samp.clear();for(size_t i=stride/2;i<P;i+=stride)samp.push_back(pa[i]);size_t want=(size_t)min<double>(samp.size()-1,(double)samp.size()*(1.2*W2e/(double)P)+8);
nth_element(samp.begin(),samp.begin()+want,samp.end(),[](double a,double b){return a>b;});thr=samp[want];
{const size_t w4=min(samp.size()-1,4*want+8);if(w4>want){nth_element(samp.begin()+want+1,samp.begin()+w4,samp.end(),[](double a,double b){return a>b;});spr=thr-samp[w4];}}}
#ifdef STATS
gS.lv++;gS.P+=P;gS.ns+=ns;
#endif
if((all||thr<gss)&&ns<P){gen(-INFINITY);
#ifdef STATS
gS.rg++;
#endif
}
if(all){sel.resize(P);iota(sel.begin(),sel.end(),0);thL=NAN;}
else{if(sB.size()<ns)sB.resize(ns);int*q=sB.data();const float*pp=pm.data();size_t m=0;for(size_t i=0;i<ns;i++){q[m]=(int)i;m+=pp[i]>=thr;}sel.assign(q,q+m);
if((int)sel.size()<W2e){if(ns<P){gen(-INFINITY);
#ifdef STATS
gS.rg2++;
#endif
}sel.resize(P);iota(sel.begin(),sel.end(),0);}
if((int)sel.size()>W2e){nth_element(sel.begin(),sel.begin()+W2e,sel.end(),[&](int a,int b){return pm[a]>pm[b];});sel.resize(W2e);}
const double ta=(double)thr+pOff;if(thL==thL){thE=max(thP-ta,.5*thE);thD=.7*thD+.3*(ta-thL);}thP=ta+thD;thL=ta;thS=spr;}'''
s = s[:i] + new_sel + s[j:]
# stats struct
rep('struct FBR{', '#ifdef STATS\nstruct GS{long long lv=0,P=0,ns=0,rg=0,rg2=0;~GS(){fprintf(stderr,"STATS lv %lld P %.0f ns/P %.4f regen %lld %lld\\n",lv,(double)P/max(1LL,lv),(double)ns/max(1LL,P),rg,rg2);}}gS;\n#endif\nstruct FBR{')
open(sys.argv[2], 'w').write(s)
print('ok', len(s))

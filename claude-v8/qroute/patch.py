# patch.py SRC OUT : k1clk.cpp + q-route relaxation (qr.h) used as beam heuristic (env-controlled for the kill test)
import sys
src=open(sys.argv[1]).read();D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/qroute/'
def rep(a,b):
    global src
    assert src.count(a)==1,a
    src=src.replace(a,b,1)
L=src.split('\n');src=src.replace(L[0],'// qroute q1: k1clk + Lagrangian q-route V(k,a) beam heuristic',1)
QH=open(D+'qr.h').read().split('\n',1)
rep('static std::vector<int> asgnBuild(',QH[0]+'\nstatic std::vector<int> asgnBuild(')
rep('typedef unsigned long long ull;\nint main(){',QH[1]+'typedef unsigned long long ull;\nint main(){')
rep('vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;','vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;const bool useQ=(int)gQV.size()==n*n&&gQB!=0;vector<float> qvr;if(useQ){qvr.resize((size_t)n*n);for(int k=0;k<n;k++)for(int t=0;t<n;t++)qvr[(size_t)k*n+t]=(float)(gQB*gQV[(size_t)k*n+sm[t]]);}vector<float> qlr(n,0.f);if(useQ&&gQLC&&(int)gQB0L.size()==n)for(int t=0;t<n;t++)qlr[t]=(float)(gQB*gQB0L[sm[t]]);')
rep('const bool useH=fbHT>0;','const bool useH=fbHT>0&&!(gQH&&useQ);')
rep('long long cf[2]={0,0};\nnp=gTab[F](','long long cf[2]={0,0};const size_t np0=np;\nnp=gTab[F](')
rep('pm.data(),props.data(),np,cf);','pm.data(),props.data(),np,cf);if(useQ){const float*qq=qvr.data()+(size_t)k*n;for(size_t i=np0;i<np;i++){const int t=props[i]&511;pm[i]+=qq[t]-s.ql-qlr[t];}}')
rep('{gASM=3;gASR=.5;if(gASR>0){vector<int> sk;asgnBuild(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}',
 '{gASM=3;gASR=.5;if(gASR>0){vector<int> sk;asgnBuild(n,o,pin,S,R,out,in,l,r,1.0/max(1.0,Q+Gest),1,B,n,sk);}}'
 '\nauto qe=[](const char*s,double d){const char*v=getenv(s);return v?atof(v):d;};gQB=qe("QRB",0);gQH=(int)qe("QRH",0);gQV0=(int)qe("QRV",0);gQF=qe("QRF",1);gQLC=(int)qe("QRL",1);gQRM=(int)qe("QRM",0);gQW=(int)qe("QRW",0);const int qA=(int)qe("QRA",1);'
 'auto qrun=[&](const vector<int>&lbo,bool refo){vector<int> so(n);iota(so.begin(),so.end(),0);sort(so.begin(),so.end(),[&](int a,int b){__int128 x=(__int128)o[a]*pin[b],y=(__int128)o[b]*pin[a];return x!=y?x<y:a<b;});'
 'const double tq=elapsed();qrSolve(n,L,B,o,pin,S,R,out,lt.data(),rt.data(),1.0/max(1.0,Q+Gest),refo&&(int)lbo.size()==n?lbo:so,lbo,(int)qe("QRI",100),(int)qe("QRK",12),(int)qe("QRS",4),(int)qe("QRP",0),qe("QRC",.5));if(gQV0)fprintf(stderr,"QRTIME judge %.3f\\n",elapsed()-tq);if(gQRM&&(int)gQRC.size()==n*n&&(int)gARC.size()==n*n){for(size_t i=0;i<gARC.size();i++)if(gQRC[i]>=0)gARC[i]=gQRM==1?max(gARC[i],gQRC[i]):gQRC[i];}if(qe("QRFREE",0))gQOff+=elapsed()-tq;else if(qe("QRX",0)>0)fbEnd=min(fbEnd+qe("QRX",0)*(elapsed()-tq),max(fbEnd,limit-qe("QRY",.25)));};'
 'if((gQB!=0||gQV0)&&!qA)qrun(found?best:p,false);')
rep('double tc=max(1e-4,elapsed()-t1);','double tc=max(1e-4,elapsed()-t1);if((gQB!=0||gQV0)&&qA){if(fbHave)Gest=fbE.g;qrun(fbHave?fbBest:(found?best:p),(int)qe("QRT",0));}')
rep('return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap);};','return CLK*max(processCpuSeconds()-cpu0,wall*limit/wallCap)-gQOff;};')
rep('struct St{uint64_t pl[8],pq[8];uint64_t h;long long cost;double val;int hist;','struct St{uint64_t pl[8],pq[8];uint64_t h;long long cost;double val;float ql;int hist;')
rep('c.h^=zh[t];','c.h^=zh[t];if(useQ)c.ql+=qlr[t];')
rep('vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;','vector<int> succ(N1);for(int j=1;j<=N1;j++)succ[pp[j]-1]=j-1;gAPd.assign(n,0.);for(int a=0;a<n;a++)gAPd[a]=u[a+1]+v[a+1];')
rep('const double fb0=elapsed(),fbEnd=fb0+FBSEC;','const double fb0=elapsed();double fbEnd=fb0+FBSEC;')
open(sys.argv[2],'w').write(src)

from pathlib import Path
H=Path(__file__).resolve().parent;s=(H/'control.cpp').read_text()
a='vector<int>rk(n);';assert s.count(a)==1
# Prefix IDs are provided in an environment string, consumed only in main beam rounds.
s=s.replace(a,'vector<int> mcPrefix; if(fbRd<7&&getenv("MC_PREFIX")){const char*p=getenv("MC_PREFIX");while(*p){char*e;int x=strtol(p,&e,10);if(e==p)break;mcPrefix.push_back(x);p=e;while(*p==44||*p==32)p++;}}\n'+a)
a='}const size_t P=np;';assert s.count(a)==1
s=s.replace(a,''' }if(k<(int)mcPrefix.size()){size_t out=0;int want=rk[mcPrefix[k]];for(size_t i=0;i<np;i++)if((props[i]&511)==(unsigned)want){props[out]=props[i];pr[out]=pr[i];pm[out]=pm[i];out++;}np=out;}
const size_t P=np;''')
(H/'complete.cpp').write_text(s)

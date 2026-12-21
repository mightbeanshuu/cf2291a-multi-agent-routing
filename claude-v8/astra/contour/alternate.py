# Residual incoming estimate is the best available bid minus a capped part of the
# gap to the second available bid. If exactly one survives, fallback is the alternate.
sub('int n,HK,H1,WD;};','int n,HK,H1,WD,cap;float weight;};')
before('static void fbFull(',r'''
static inline int penalty(const FBX& X,const int* q,int i,int j){
 return int(X.weight*min(X.cap,max(0,q[i]-q[j])));
}
''')
sub('buildRev(hIC,rIs,rIx,rIi,1);','buildRev(hIC,rIs,rIx,rIi,2);')
before('bool sprint=false;',r'''
double bound=Y6*(gK0?20.:10.)*(getenv("BOUND")?atof(getenv("BOUND")):1.);
float risk=awake?(getenv("RISK")?atof(getenv("RISK")):.35):0;
''')
after('X=mkX();','X.weight=risk;X.cap=lrint(bound/X.q);')
sub('const FBR r=X.r[x];if(r.i<0||FBPL(r.i)){', 'const FBR r=X.r[x];int best=0;if(r.i<0||FBPL(r.i)){')
after('G[x]+=qV[x*H1+i]-qV[x*H1];','best=i;')
after('else A+=r.h;', r'''
if(X.weight){
 int j=fbNx(pl,hIC+x*HK,best+1,HK);
 int pen=penalty(X,qV+x*H1,best,j);
 A-=X.q*pen;
 G[x]-=pen;
}
''')
sub('d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)];',r'''
int f=fbNx(pl,hIC+t*HK,0,HK);
d0-=hV[t*H1+f];
if(X.weight)d0+=X.q*penalty(X,qV+t*H1,f,fbNx(pl,hIC+t*HK,f+1,HK));
''')
before('if(ni<idx)continue;',r'''
if(X.weight){
 int ns=fbNx(pl,hIC+x*HK,ni+1,HK);
 if(ns<idx)continue;
 const int* q=qV+x*H1;
 int dd=penalty(X,q,min(idx,ni),max(idx,ni))-penalty(X,q,ni,ns);
 d0+=X.q*dd;G[x]+=dd;
}
''')

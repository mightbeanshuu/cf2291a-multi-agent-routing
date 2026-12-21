# Charge the residual assignment when multiple destinations need the same predecessor.
# The low 9 bits XOR the claimants. A singleton's loss is reflected directly in G.
sub('int n,HK,H1,WD;};','int n,HK,H1,WD,bonus;};')
before('static void fbFull(',r'''
static inline int claim(int*book,short*g,int a,int b,int add,int v){
 int x=book[a],y=book[a]=(x+add*512)^b;
 if((x>>9)==1)g[x&511]-=v;
 if((y>>9)==1)g[y&511]+=v;
 return int(!x)-int(!y);
}
''')
sub('short*__restrict G,double*__restrict d){','short*__restrict G,double*__restrict d,int* book){',2)
after('double A=0,HO=0;', 'int delta=0;if(X.bonus)fill(book+YK,book+n,0);')
sub('const FBR r=X.r[x];if(r.i<0||FBPL(r.i)){','const FBR r=X.r[x];int owner=r.i;if(r.i<0||FBPL(r.i)){')
after('G[x]+=qV[x*H1+i]-qV[x*H1];','owner=i<HK?hIC[x*HK+i]:-1;')
after('else A+=r.h;', 'if(X.bonus&&owner>=0)delta+=claim(book,G,owner,x,1,X.bonus);')
sub('d[0]=A;d[1]=HO;', 'd[0]=A+delta*(X.q*X.bonus);d[1]=HO;')
sub('d0-=hV[(size_t)t*H1+fbNx(pl,hIC+(size_t)t*HK,0,HK)];',r'''
int z=fbNx(pl,hIC+(size_t)t*HK,0,HK);
d0-=hV[(size_t)t*H1+z];
if(X.bonus&&z<HK)d0+=claim(book,G,hIC[t*HK+z],t,-1,X.bonus)*(X.q*X.bonus);
''')
after('if(ni<idx)continue;',r'''
if(X.bonus){
 int d=claim(book,G,t,x,-1,X.bonus);
 if(ni<HK)d+=claim(book,G,hIC[x*HK+ni],x,1,X.bonus);
 d0+=d*(X.q*X.bonus);
}
''')
sub('if(inc){xF.resize((size_t) 2*W*n);xD.resize((size_t) 4*W);for(int i=2*W-1;',r'''
double pay=(steer&&n>=180&&gStar<0)?Y6*(gK0?9:4)*(getenv("PAY")?atof(getenv("PAY")):1.):0;
vector<int> book;
if(inc){book.resize((size_t)W*n);xF.resize((size_t)W*n);xD.resize((size_t)2*W);for(int i=W-1;''')
after('X=mkX();','X.bonus=lrint(pay/X.q);')
sub('xD.data()+z*2);}}','xD.data()+z*2,book.data()+z*n);}}')
before('memcpy(lo+m0,','if(X.bonus){int a=min(m0,t);memcpy(book.data()+z*n+a,book.data()+z0*n+a,4*(n-a));}')
sub('Ye(X,c.pl,t,lo,d);','Ye(X,c.pl,t,lo,d,book.data()+z*n);')

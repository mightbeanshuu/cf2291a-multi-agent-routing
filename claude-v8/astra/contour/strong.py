# Count only contention over links whose next alternative is materially weaker.
sub('int n,HK,H1,WD,bonus;};','int n,HK,H1,WD,bonus;float cut;};')
after('int x=book[a],y=book[a]=(x+add*512)^b;', 'g[b]-=v*add;')
sub('return int(!x)-int(!y);','return int(!x)-int(!y)-add;')
after('X.bonus=lrint(pay/X.q);','X.cut=Y6*(gK0?4.:2.5)*(getenv("CUT")?atof(getenv("CUT")):1.);')
sub('buildRev(hIC,rIs,rIx,rIi,1);','buildRev(hIC,rIs,rIx,rIi,2);')
sub('int owner=r.i;', 'int owner=r.i,ri0=0;')
sub('owner=i<HK?hIC[x*HK+i]:-1;', 'owner=i<HK?hIC[x*HK+i]:-1;ri0=i;')
sub('if(X.bonus&&owner>=0)delta+=claim(book,G,owner,x,1,X.bonus);',r'''
if(X.bonus&&owner>=0){
 int second=fbNx(pl,hIC+x*HK,ri0+1,HK);
 if(hV[x*H1+ri0]-hV[x*H1+second]>=X.cut)delta+=claim(book,G,owner,x,1,X.bonus);
}''')
sub('if(X.bonus&&z<HK)d0+=claim', 'if(X.bonus&&z<HK&&hV[t*H1+z]-hV[t*H1+fbNx(pl,hIC+t*HK,z+1,HK)]>=X.cut)d0+=claim')
start=s.index('if(ni<idx)continue;')
end=s.index('d0+=hV[(size_t) x*H1+ni]',start)
sub(s[start:end],r'''
if(X.bonus){
 int d=0;const float* iv=hV+x*H1;const short* r0=hIC+x*HK;
 int ns=ni<HK?fbNx(pl,r0,ni+1,HK):HK;
 if(ns<idx)continue;
 int oi=min(idx,ni),os=max(idx,ni);
 if(iv[oi]-iv[os]>=X.cut)d=claim(book,G,r0[oi],x,-1,X.bonus);
 if(ni<HK&&iv[ni]-iv[ns]>=X.cut)d+=claim(book,G,r0[ni],x,1,X.bonus);
 d0+=d*(X.q*X.bonus);
}
if(ni<idx)continue;
''')

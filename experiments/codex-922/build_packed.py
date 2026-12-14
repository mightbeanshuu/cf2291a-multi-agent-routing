from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'backup-native.h').read_text()
def rep(a,b):
    global s
    assert s.count(a)==1,(a[:90],s.count(a))
    s=s.replace(a,b)
rep('A+=bm(X.hV[x*h1+i],X.hV[x*h1+j]);', 'G[X.n+x]=i|(j<<4);A+=bm(X.hV[x*h1+i],X.hV[x*h1+j]);')
rep('int qu=oq(X,x,u),qv=oq(X,x,v),qz=oq(X,x,z),mix=bq(qu,qv);\n        HO+=', 'G[2*X.n+x]=u|(v<<4)|(z<<8);\n        int qu=oq(X,x,u),qv=oq(X,x,v),qz=oq(X,x,z),mix=bq(qu,qv);\n        HO+=')
rep('const short*ic=X.hIC+t*hk;int i=fbNx(pl,ic,0,hk),j=fbNx(pl,ic,i+1,hk);', 'int it=G[X.n+t],i=it&15,j=it>>4;')
rep('const short*oc=X.hOC+t*hk;int u=fbNx(pl,oc,0,hk),v=fbNx(pl,oc,u+1,hk),z=fbNx(pl,oc,v+1,hk);', 'const short*oc=X.hOC+t*hk;int it=G[2*X.n+t],u=it&15,v=(it>>4)&15,z=it>>8;')
rep('''const short*ic=X.hIC+x*hk;int u=fbNx(pl,ic,0,hk),v=fbNx(pl,ic,u+1,hk);if(idx>v)continue;
        int a=idx<u?idx:u,b=idx<u?u:idx;''', '''int it=G[X.n+x],a=it&15,b=it>>4;if(idx>b)continue;
        const short*ic=X.hIC+x*hk;int u=idx==a?b:a,v=fbNx(pl,ic,b+1,hk);
        G[X.n+x]=u|(v<<4);''')
rep('''const short*oc=X.hOC+x*hk;
        int u=fbNx(pl,oc,0,hk),v=fbNx(pl,oc,u+1,hk),z=fbNx(pl,oc,v+1,hk);if(idx>z)continue;
        int a,b,c;
        if(idx<u){a=idx;b=u;c=v;}else if(idx<v){a=u;b=idx;c=v;}else{a=u;b=v;c=idx;}''', '''int it=G[2*X.n+x],a=it&15,b=(it>>4)&15,c=it>>8;if(idx>c)continue;
        const short*oc=X.hOC+x*hk;
        int u=idx==a?b:a,v=idx==a||idx==b?c:b,z=fbNx(pl,oc,c+1,hk);
        G[2*X.n+x]=u|(v<<4)|(z<<8);''')
rep('std::vector<short>check(X.n);','std::vector<short>check(3*X.n);')
rep('if(!FBPL(x)&&G[x]!=check[x])abort();','if(!FBPL(x)&&(G[x]!=check[x]||G[X.n+x]!=check[X.n+x]||G[2*X.n+x]!=check[2*X.n+x]))abort();')
rep('xF.resize((size_t)2*W*n);','xF.resize((size_t)6*W*n);')
s=s.replace('xF.data()+z*n','xF.data()+z*3*n').replace('xF.data()+z0*n','xF.data()+z0*3*n')
rep('if(o)memcpy(lo+m0,xF.data()+z0*3*n+m0,(n-m0)*sizeof(short));', 'if(o)memcpy(lo+m0,xF.data()+z0*3*n+m0,(n-m0)*sizeof(short));memcpy(lo+n,xF.data()+z0*3*n+n,2*n*sizeof(short));')
(HERE/'backup-packed.h').write_text(s)
(HERE/'backup-packed.cpp').write_text((HERE/'backup.cpp').read_text().replace('backup.h','backup-packed.h'))

from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/compact/c5.cpp').read_text()
s=s[:s.index('typedef unsigned long long ull;')]
s=s.replace('static double fbAuction=0;', 'static double fbBackup=.25;static int fbBackupSide=3;\nstatic double fbAuction=0;')
a=s.index('static void fbFull(');b=s.index('template<class TU>',a)
new=r'''
static inline double bm(double a,double b){return a+fbBackup*(b-a);}
static inline int bq(int a,int b){
    const int iw=(int)(fbBackup*1024+.5);const long long v=(long long)a*(1024-iw)+(long long)b*iw;
    return v>=0?(int)((v+512)/1024):-(int)((-v+512)/1024);
}
static inline int oq(const FBX&X,int x,int j){return j<X.HK?X.qO[x*X.HK+j]:X.qF[x];}
static inline float ov(const FBX&X,int x,int j){return j<X.HK?X.hOV[x*X.HK+j]:X.hOF[x];}
static void fbFull(const FBX&X,const uint64_t*__restrict pl,int minRank,short*__restrict G,double*d){
    const int hk=X.HK,h1=X.H1;double A=0,HO=0;
    for(int x=minRank;x<X.n;x++)G[x]=(short)X.qA[x];
    for(int w=minRank>>6;w<X.WD;w++){uint64_t bits=~pl[w];while(bits){
        int x=(w<<6)+__builtin_ctzll(bits);bits&=bits-1;
        const short*ic=X.hIC+x*hk,*oc=X.hOC+x*hk;
        int i=fbNx(pl,ic,0,hk),j=fbNx(pl,ic,i+1,hk);
        A+=bm(X.hV[x*h1+i],X.hV[x*h1+j]);G[x]+=bq(X.qV[x*h1+i],X.qV[x*h1+j]);
        int u=fbNx(pl,oc,0,hk),v=fbNx(pl,oc,u+1,hk),z=fbNx(pl,oc,v+1,hk);
        int qu=oq(X,x,u),qv=oq(X,x,v),qz=oq(X,x,z),mix=bq(qu,qv);
        HO+=bm(ov(X,x,u),ov(X,x,v))+X.auc[x];
        if(u<hk)G[oc[u]]+=mix-bq(qv,qz);
        if(v<hk)G[oc[v]]+=mix-bq(qu,qz);
    }}d[0]=A;d[1]=HO;
}
static void fbUpd(const FBX&X,const uint64_t*__restrict pl,int t,short*__restrict G,double*d,bool outgoing){
    const int hk=X.HK,h1=X.H1;double A=d[0],HO=d[1];
    const short*ic=X.hIC+t*hk;int i=fbNx(pl,ic,0,hk),j=fbNx(pl,ic,i+1,hk);
    A-=bm(X.hV[t*h1+i],X.hV[t*h1+j]);
    if(outgoing){
        const short*oc=X.hOC+t*hk;int u=fbNx(pl,oc,0,hk),v=fbNx(pl,oc,u+1,hk),z=fbNx(pl,oc,v+1,hk);
        int qu=oq(X,t,u),qv=oq(X,t,v),qz=oq(X,t,z),mix=bq(qu,qv);
        HO-=bm(ov(X,t,u),ov(X,t,v))+X.auc[t];
        if(u<hk)G[oc[u]]-=mix-bq(qv,qz);
        if(v<hk)G[oc[v]]-=mix-bq(qu,qz);
    }
    for(int e=X.rIs[t];e<X.rIs[t+1];e++){
        int x=X.rIx[e],idx=X.rIi[e];if(FBPL(x))continue;
        const short*ic=X.hIC+x*hk;int u=fbNx(pl,ic,0,hk),v=fbNx(pl,ic,u+1,hk);if(idx>v)continue;
        int a=idx<u?idx:u,b=idx<u?u:idx;
        const float*vv=X.hV+x*h1;const int*qq=X.qV+x*h1;
        A+=bm(vv[u],vv[v])-bm(vv[a],vv[b]);G[x]+=bq(qq[u],qq[v])-bq(qq[a],qq[b]);
    }
    if(outgoing)for(int e=X.rOs[t];e<X.rOs[t+1];e++){
        int x=X.rOx[e],idx=X.rOi[e];if(FBPL(x))continue;
        const short*oc=X.hOC+x*hk;
        int u=fbNx(pl,oc,0,hk),v=fbNx(pl,oc,u+1,hk),z=fbNx(pl,oc,v+1,hk);if(idx>z)continue;
        int a,b,c;
        if(idx<u){a=idx;b=u;c=v;}else if(idx<v){a=u;b=idx;c=v;}else{a=u;b=v;c=idx;}
        int qa=oq(X,x,a),qb=oq(X,x,b),qc=oq(X,x,c),old=bq(qa,qb);
        if(a<hk&&a!=idx)G[oc[a]]-=old-bq(qb,qc);
        if(b<hk&&b!=idx)G[oc[b]]-=old-bq(qa,qc);
        int qu=oq(X,x,u),qv=oq(X,x,v),qz=oq(X,x,z),mix=bq(qu,qv);
        if(u<hk)G[oc[u]]+=mix-bq(qv,qz);
        if(v<hk)G[oc[v]]+=mix-bq(qu,qz);
        HO+=bm(ov(X,x,u),ov(X,x,v))-bm(ov(X,x,a),ov(X,x,b));
    }
    d[0]=A;d[1]=HO;
#ifdef BACKUP_AUDIT
    if(outgoing){std::vector<short>check(X.n);double vals[2];fbFull(X,pl,0,check.data(),vals);
        for(int x=0;x<X.n;x++)if(!FBPL(x)&&G[x]!=check[x])abort();
        if(fabs(vals[0]-A)>1e-6||fabs(vals[1]-HO)>1e-6)abort();}
#endif
}
'''
s=s[:a]+new+s[b:]
(HERE/'backup-native.h').write_text(s)
(HERE/'backup-native.cpp').write_text((HERE/'backup.cpp').read_text().replace('backup.h','backup-native.h'))

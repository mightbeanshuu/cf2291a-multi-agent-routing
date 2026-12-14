from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/compact/c5.cpp').read_text()
old='static double fbAuction=0;'
assert s.count(old)==1
s=s.replace(old,'static double fbBackup=0;static int fbBackupSide=3;\n'+old)
a=s.index('static void fbFull(')
b=s.index('template<class TU> static std::vector<int> fastBeam',a)
original=s[a:b].replace('static void fbFull(','static void fbFullBase(').replace('static void fbUpd(','static void fbUpdBase(')
new=r'''
static inline void backupTop(const uint64_t*pl,const short*c,int hk,int allow,int*ix){
    int count=0;for(int i=0;i<hk&&count<3;i++){int y=c[i];if(y<0)break;
    if(y==allow||!((pl[y>>6]>>(y&63))&1))ix[count++]=i;}
    while(count<3)ix[count++]=hk;
}
static inline double backupMix(double a,double b,double w){return a+w*(b-a);}
static inline int backupQ(int a,int b,double w){return (int)lrint(a+w*(b-a));}
static inline float backupOV(const FBX&X,int x,int j){return j<X.HK?X.hOV[(size_t)x*X.HK+j]:X.hOF[x];}
static inline int backupOQ(const FBX&X,int x,int j){return j<X.HK?X.qO[(size_t)x*X.HK+j]:X.qF[x];}
static inline void backupOut(const FBX&X,int x,const int*ix,double w,short*G,int sign,const uint64_t*pl){
    int q1=backupOQ(X,x,ix[0]),q2=backupOQ(X,x,ix[1]),q3=backupOQ(X,x,ix[2]);
    int v=backupQ(q1,q2,w);const short*oc=X.hOC+(size_t)x*X.HK;
    if(ix[0]<X.HK){int t=oc[ix[0]];if(!((pl[t>>6]>>(t&63))&1))G[t]+=sign*(v-backupQ(q2,q3,w));}
    if(ix[1]<X.HK&&w>0){int t=oc[ix[1]];if(!((pl[t>>6]>>(t&63))&1))G[t]+=sign*(v-backupQ(q1,q3,w));}
}
static void fbFull(const FBX&X,const uint64_t*pl,int minRank,short*G,double*d){
    if(fbBackup==0){fbFullBase(X,pl,minRank,G,d);return;}
    const int n=X.n,hk=X.HK,h1=X.H1;const double wi=(fbBackupSide&1)?fbBackup:0,wo=(fbBackupSide&2)?fbBackup:0;
    double a=0,b=0;for(int x=minRank;x<n;x++)G[x]=(short)X.qA[x];
    for(int ww=minRank>>6;ww<X.WD;ww++){uint64_t bits=~pl[ww];while(bits){
        int x=(ww<<6)+__builtin_ctzll(bits);bits&=bits-1;int ii[3],jj[3];
        backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,ii);backupTop(pl,X.hOC+(size_t)x*hk,hk,-1,jj);
        a+=backupMix(X.hV[(size_t)x*h1+ii[0]],X.hV[(size_t)x*h1+ii[1]],wi);
        G[x]+=backupQ(X.qV[(size_t)x*h1+ii[0]],X.qV[(size_t)x*h1+ii[1]],wi);
        b+=backupMix(backupOV(X,x,jj[0]),backupOV(X,x,jj[1]),wo)+X.auc[x];
        backupOut(X,x,jj,wo,G,1,pl);
    }}d[0]=a;d[1]=b;
}
static void fbUpd(const FBX&X,const uint64_t*pl,int t,short*G,double*d,bool outgoing){
    if(fbBackup==0){fbUpdBase(X,pl,t,G,d,outgoing);return;}
    const int hk=X.HK,h1=X.H1;const double wi=(fbBackupSide&1)?fbBackup:0,wo=(fbBackupSide&2)?fbBackup:0;
    int ii[3],jj[3];double a=d[0],b=d[1];
    backupTop(pl,X.hIC+(size_t)t*hk,hk,-1,ii);
    a-=backupMix(X.hV[(size_t)t*h1+ii[0]],X.hV[(size_t)t*h1+ii[1]],wi);
    if(outgoing){backupTop(pl,X.hOC+(size_t)t*hk,hk,-1,jj);
        b-=backupMix(backupOV(X,t,jj[0]),backupOV(X,t,jj[1]),wo)+X.auc[t];backupOut(X,t,jj,wo,G,-1,pl);}
    for(int e=X.rIs[t];e<X.rIs[t+1];e++){
        const int x=X.rIx[e],idx=X.rIi[e];if((pl[x>>6]>>(x&63))&1)continue;
        backupTop(pl,X.hIC+(size_t)x*hk,hk,t,ii);
        if(idx!=ii[0]&&(wi==0||idx!=ii[1]))continue;
        backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,jj);
        const float*v=X.hV+(size_t)x*h1;const int*q=X.qV+(size_t)x*h1;
        a+=backupMix(v[jj[0]],v[jj[1]],wi)-backupMix(v[ii[0]],v[ii[1]],wi);
        G[x]+=backupQ(q[jj[0]],q[jj[1]],wi)-backupQ(q[ii[0]],q[ii[1]],wi);
    }
    if(outgoing)for(int e=X.rOs[t];e<X.rOs[t+1];e++){
        const int x=X.rOx[e],idx=X.rOi[e];if((pl[x>>6]>>(x&63))&1)continue;
        backupTop(pl,X.hOC+(size_t)x*hk,hk,t,ii);
        if(idx!=ii[0]&&idx!=ii[1]&&(wo==0||idx!=ii[2]))continue;
        backupTop(pl,X.hOC+(size_t)x*hk,hk,-1,jj);
        backupOut(X,x,ii,wo,G,-1,pl);backupOut(X,x,jj,wo,G,1,pl);
        b+=backupMix(backupOV(X,x,jj[0]),backupOV(X,x,jj[1]),wo)
          -backupMix(backupOV(X,x,ii[0]),backupOV(X,x,ii[1]),wo);
    }
    d[0]=a;d[1]=b;
#ifdef BACKUP_AUDIT
    if(outgoing){std::vector<short> check(X.n);double vals[2];fbFull(X,pl,0,check.data(),vals);
        for(int x=0;x<X.n;x++)if(!((pl[x>>6]>>(x&63))&1)&&G[x]!=check[x]){fprintf(stderr,"backup cache mismatch node %d: %d %d\n",x,G[x],check[x]);abort();}
        if(fabs(vals[0]-a)>1e-6||fabs(vals[1]-b)>1e-6){fprintf(stderr,"backup sum mismatch\n");abort();}}
#endif
}
'''
s=s[:a]+original+new+s[b:]
(HERE/'backup-full.cpp').write_text(s)
(HERE/'backup.h').write_text(s[:s.index('typedef unsigned long long ull;')])
driver=(ROOT/'experiments/codex-918/smooth.cpp').read_text().replace('beam-smooth.h','backup.h')
driver=driver.replace('fbSmooth=setting("DB_WEIGHT",0);','fbBackup=setting("DB_WEIGHT",0);fbBackupSide=setting("DB_SIDE",3);')
(HERE/'backup.cpp').write_text(driver)
pilot=(ROOT/'experiments/codex-919/pilot.py').read_text().replace('c919-','c922-').replace('experiments/codex-919','experiments/codex-922').replace("default='retro'","default='backup'").replace("default=['0','2','4','8']","default=['0','0.1','0.25','0.5']")
(HERE/'pilot.py').write_text(pilot)

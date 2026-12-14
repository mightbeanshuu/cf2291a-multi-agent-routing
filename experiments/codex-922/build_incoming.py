from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'backup-fast.h').read_text()
old='if(fbBackup==0){fbFullBase(X,pl,minRank,G,d);return;}'
assert s.count(old)==1
s=s.replace(old,old+r'''
    if(fbBackupSide==1){
        fbFullBase(X,pl,minRank,G,d);const int hk=X.HK,h1=X.H1;int ii[3];
        for(int ww=minRank>>6;ww<X.WD;ww++){uint64_t bits=~pl[ww];while(bits){
            int x=(ww<<6)+__builtin_ctzll(bits);bits&=bits-1;
            backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,ii,2);
            const float*v=X.hV+(size_t)x*h1;const int*q=X.qV+(size_t)x*h1;
            d[0]+=fbBackup*((double)v[ii[1]]-v[ii[0]]);
            G[x]+=backupQ(q[ii[0]],q[ii[1]],fbBackup)-q[ii[0]];
        }}return;
    }
''')
old='if(fbBackup==0){fbUpdBase(X,pl,t,G,d,outgoing);return;}'
assert s.count(old)==1
s=s.replace(old,old+r'''
    if(fbBackupSide==1){
        fbUpdBase(X,pl,t,G,d,outgoing);const int hk=X.HK,h1=X.H1;int ii[3],jj[3];
        backupTop(pl,X.hIC+(size_t)t*hk,hk,-1,ii,2);const float*vt=X.hV+(size_t)t*h1;
        d[0]-=fbBackup*((double)vt[ii[1]]-vt[ii[0]]);
        for(int e=X.rIs[t];e<X.rIs[t+1];e++){
            const int x=X.rIx[e],idx=X.rIi[e];if((pl[x>>6]>>(x&63))&1)continue;
            backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,jj,2);if(idx>jj[1])continue;
            if(idx<jj[0]){ii[0]=idx;ii[1]=jj[0];}else{ii[0]=jj[0];ii[1]=idx;}
            const float*v=X.hV+(size_t)x*h1;const int*q=X.qV+(size_t)x*h1;
            d[0]+=fbBackup*(((double)v[jj[1]]-v[jj[0]])-((double)v[ii[1]]-v[ii[0]]));
            G[x]+=backupQ(q[jj[0]],q[jj[1]],fbBackup)-q[jj[0]]
                 -backupQ(q[ii[0]],q[ii[1]],fbBackup)+q[ii[0]];
        }
#ifdef BACKUP_AUDIT
        if(outgoing){std::vector<short> check(X.n);double vals[2];fbFull(X,pl,0,check.data(),vals);
            for(int x=0;x<X.n;x++)if(!((pl[x>>6]>>(x&63))&1)&&G[x]!=check[x]){fprintf(stderr,"incoming cache mismatch %d\n",x);abort();}
            if(fabs(vals[0]-d[0])>1e-6||fabs(vals[1]-d[1])>1e-6)abort();}
#endif
        return;
    }
''')
(HERE/'backup-in.h').write_text(s)
(HERE/'backup-in.cpp').write_text((HERE/'backup.cpp').read_text().replace('backup.h','backup-in.h').replace('setting("DB_SIDE",3)','setting("DB_SIDE",1)'))

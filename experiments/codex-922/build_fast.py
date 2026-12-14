from pathlib import Path
HERE=Path(__file__).resolve().parent
s=(HERE/'backup.h').read_text()
def rep(a,b):
    global s
    assert s.count(a)==1,(a[:100],s.count(a))
    s=s.replace(a,b)
rep('static inline int backupQ(int a,int b,double w){return (int)lrint(a+w*(b-a));}', '''static inline int backupQ(int a,int b,double w){
    if(w==0)return a;const int iw=(int)(w*1024+.5);const long long v=(long long)a*(1024-iw)+(long long)b*iw;
    return v>=0?(int)((v+512)/1024):-(int)((-v+512)/1024);
}''')
rep('const short*c,int hk,int allow,int*ix){\n    int count=0;for(int i=0;i<hk&&count<3;i++)',
    'const short*c,int hk,int allow,int*ix,int take=3){\n    int count=0;for(int i=0;i<hk&&count<take;i++)')
rep('backupTop(pl,X.hIC+(size_t)t*hk,hk,-1,ii);', 'backupTop(pl,X.hIC+(size_t)t*hk,hk,-1,ii,2);')
rep('backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,ii);backupTop(pl,X.hOC', 'backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,ii,2);backupTop(pl,X.hOC')
rep('''backupTop(pl,X.hIC+(size_t)x*hk,hk,t,ii);
        if(idx!=ii[0]&&(wi==0||idx!=ii[1]))continue;
        backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,jj);''', '''backupTop(pl,X.hIC+(size_t)x*hk,hk,-1,jj,2);
        if(idx>jj[wi>0?1:0])continue;
        if(idx<jj[0]){ii[0]=idx;ii[1]=jj[0];}else{ii[0]=jj[0];ii[1]=idx;}''')
rep('''backupTop(pl,X.hOC+(size_t)x*hk,hk,t,ii);
        if(idx!=ii[0]&&idx!=ii[1]&&(wo==0||idx!=ii[2]))continue;
        backupTop(pl,X.hOC+(size_t)x*hk,hk,-1,jj);''', '''backupTop(pl,X.hOC+(size_t)x*hk,hk,-1,jj,wo>0?3:2);
        if(idx>jj[wo>0?2:1])continue;
        if(idx<jj[0]){ii[0]=idx;ii[1]=jj[0];ii[2]=jj[1];}
        else if(idx<jj[1]){ii[0]=jj[0];ii[1]=idx;ii[2]=jj[1];}
        else{ii[0]=jj[0];ii[1]=jj[1];ii[2]=idx;}''')
(HERE/'backup-fast.h').write_text(s)
(HERE/'backup-fast.cpp').write_text((HERE/'backup.cpp').read_text().replace('backup.h','backup-fast.h'))

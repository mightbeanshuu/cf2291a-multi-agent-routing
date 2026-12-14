from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/compact/c5.cpp').read_text()
s=s[:s.index('typedef unsigned long long ull;')]
s=s.replace('static double fbAuction=0;', 'static int fbSchedule=0;\nstatic double fbAuction=0;')
needle='for(int k=0;k<n;k++){\nif(timeUp())'
assert s.count(needle)==1
s=s.replace(needle,'''for(int k=0;k<n;k++){
const double z=double(k)/max(1,n-1);double cm=1,hm=1;
if(fbSchedule==1){cm=1.5;hm=1.1;}
if(fbSchedule==2){cm=z<.25?1.4+.8*z:z<.5?1.7-.4*z:2.-z;hm=1.2-.2*z;}
if(fbSchedule==3){cm=1+1.2*(1-z);hm=1+.4*(1-z);}
if(fbSchedule==4){hm=1+.4*(1-z);}
if(fbSchedule==5){cm=1.5;}
if(fbSchedule==6){cm=1.5;hm=1.3;}
if(fbSchedule==7){cm=1+.8*z;hm=1+.3*z;}
const double layerInvB=invB*cm,layerHT=fbHT*hm;
if(timeUp())''')
s=s.replace('const double pOff=cur[0].val-invB*','const double pOff=cur[0].val-layerInvB*')
s=s.replace('const double base=s.val-invB*','const double base=s.val-layerInvB*')
s=s.replace('Hb=fbHT*(xD[z*2]+xD[z*2+1]);','Hb=layerHT*(xD[z*2]+xD[z*2+1]);')
s=s.replace('base,Hb,invB,fbHT*X.q,room,','base,Hb,layerInvB,layerHT*X.q,room,')
(HERE/'schedule.h').write_text(s)
d=(HERE/'backup.cpp').read_text().replace('backup.h','schedule.h')
d=d.replace('fbBackup=setting("DB_WEIGHT",0);fbBackupSide=setting("DB_SIDE",3);','fbSchedule=setting("DB_WEIGHT",0);')
(HERE/'schedule.cpp').write_text(d)

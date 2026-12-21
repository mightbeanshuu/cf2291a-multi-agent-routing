s=open('stack/stack.cpp').read()
def sub(a,b,c=1):
    global s
    assert s.count(a)==c,(a,s.count(a));s=s.replace(a,b)
E=lambda k,d:'(getenv("%s")?atof(getenv("%s")):%s)'%(k,k,d)
sub('double beta=(gK0?.55:1.);','double beta=(gK0?%s:%s);'%(E('B0','.55'),E('B1','1.')))
sub('double path=(0);','double path=%s;'%E('PATH','0'))
sub('double wid=1,eff=gK0?(.75):0,tempC=(.6)*13,update=(.45);','double wid=%s,eff=gK0?%s:0,tempC=%s*13,update=%s;'%(E('WID','1'),E('EFF','.75'),E('TC','.6'),E('UP','.45')))
sub('if(eff>0)temp*=(1.3);','if(eff>0)temp*=%s;'%E('TEMP','1.3'))
sub('const double mix=gK0?.55:1.;','const double mix=gK0?%s:1.;'%E('MIX','.55'))
sub('(getenv("SH")?atof(getenv("SH")):.65)','(getenv("SH")?atof(getenv("SH")):.45)')
open('c21t/tstack.cpp','w').write(s)

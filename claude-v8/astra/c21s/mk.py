s=open('stack/stack.cpp').read()
def sub(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
E=lambda k,d:'(getenv("%s")?atof(getenv("%s")):%s)'%(k,k,d)
sub('const int FBR=(Yv&&gStar>0?2:1);','const int FBR=(Yv&&gStar>0?(int)%s:1);'%E('FBR','2'))
sub('for(int it=0;it<3;it++){gLast=-1;take((tuEnd=YZ,Yc(FI,60,','for(int it=0;it<(int)%s;it++){gLast=-1;take((tuEnd=YZ,Yc(FI,60,'%E('GIT','3'))
sub('const double lamEnd=fb0+FBSEC*.45;','const double lamEnd=fb0+FBSEC*%s;'%E('LAMF','.45'))
open('c21s/split.cpp','w').write(s)

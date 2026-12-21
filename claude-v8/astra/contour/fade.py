sub('double val;int hist;', 'double val,aging;int hist;')
before('bool sprint=false;', '''double carry=getenv("CARRY")?atof(getenv("CARRY")):.90;
double refund=awake?(getenv("REFUND")?atof(getenv("REFUND")):1.):0;
''')
sub('double Y8=s.val-invB*(double)s.YN-pOff;', 'double Y8=s.val-invB*(double)s.YN-pOff+s.aging*(1-carry);')
sub('if(c.YO>=0)c.val+=Wt[(size_t)c.YO*n+t];', '''if(c.YO>=0){
int ix=c.YO*n+t;c.val+=Wt[ix]+c.aging*(1-carry);
if(refund)c.aging=c.aging*carry+refund*(W0[ix]-Wt[ix]);
}''')

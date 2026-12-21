# Limit the effect of copying a single fortunate prefix many times in the last few generations.
# Compare two staggered generations so changing the anchor needn't reset the pressure.
sub('short YO,YK,dcrit,U;', 'short YO,YK,dcrit,U;int kin[2];')
before('bool sprint=false;',r'''
int period=getenv("PERIOD")?atoi(getenv("PERIOD")):12;
float familyPrice=Y6*(gK0?1.6f:1.f)*(getenv("FAMILY")?atof(getenv("FAMILY")):1.);
bool lineage=awake&&W>300&&period>=2;
vector<int> votes(W);
vector<float> costL(W+1);
for(int i=0;i<=W;i++)costL[i]=familyPrice*logf(1.f+i*.25f);
''')
sub('samp.size()*(1.3*We/', 'samp.size()*((lineage?1.72:1.3)*We/')
before('const int Wu=min(W,int(1.3*We));',r'''
if(lineage&&k>period){
int older=1-(((k-1)/period)&1);
fill(votes.begin(),votes.end(),0);
for(int id:uniq)votes[Y4[props[id]>>9].kin[older]]++;
for(int id:uniq)pm[id]-=costL[min(W,votes[Y4[props[id]>>9].kin[older]])];
}
''')
after('const int idx=(int)Y5.size()-1;',r'''
if(lineage&&k%period==0)c.kin[(k/period)&1]=idx;
''')

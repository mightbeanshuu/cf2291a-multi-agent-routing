from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
source = (ROOT / 'claude-v8/spx/base.cpp').read_text()
source = source[:source.index('int main(){')]
source = '#define GASR0 0\n' + source

def replace(old, new):
    global source
    assert source.count(old) == 1, (old[:90], source.count(old))
    source = source.replace(old, new)

replace('static double fbAuction=0;', 'static int temporalMode=0, temporalPeriod=8;\nstatic double fbAuction=0;')
replace('vector<unsigned char> adjacency((size_t)n*n,1);', '''
vector<vector<uint64_t>> temporalBefore(n,vector<uint64_t>(WD)), temporalAfter(n,vector<uint64_t>(WD));
vector<unsigned char> adjacency((size_t)n*n,1);''')
replace('for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=', '''
temporalBefore=back;temporalAfter=reach;
for(int x=0;x<n;x++)for(int y=0;y<n;y++){bool ok=''')
replace('auto origOC=hOC;auto origOV=hOV;', '''auto origOC=hOC;auto origOV=hOV;
const auto temporalIC=hIC, temporalOC=hOC;
const auto temporalIV=hIV, temporalOV=hOV;
const auto temporalIF=hIF, temporalOF=hOF;
''')
replace('if(fbAuction>0&&useH&&hardH&&k%fbAG==0){', '''
const bool temporalRefresh=(temporalMode&3)&&inc&&k%temporalPeriod==0;
if(temporalRefresh){
 vector<int> earliest(n),latest(n);
 const int ns=min(4,(int)cur.size());
 for(int x=0;x<n;x++){
  int ba=n,bd=n;
  for(int si=0;si<ns;si++){
   const St&s=cur[(size_t)si*cur.size()/ns];
   if(placed(s,x))continue;
   int ca=0,cd=0;
   for(int w=0;w<WD;w++){
    ca+=__builtin_popcountll(temporalBefore[x][w]&~s.pl[w]);
    cd+=__builtin_popcountll(temporalAfter[x][w]&~s.pl[w]);
   }
   ba=min(ba,ca);bd=min(bd,cd);
  }
  if(ba==n)ba=bd=0;
  earliest[x]=max(lR[x],k+((temporalMode&3)>=2?ba:0));
  latest[x]=min(rR[x],n-1-((temporalMode&3)>=2?bd:0));
 }
 auto compatible=[&](int x,int y){return max(earliest[x]+1,earliest[y])<=min(latest[x]+1,latest[y]);};
 fill(hIC.begin(),hIC.end(),-1);fill(origOC.begin(),origOC.end(),-1);
 for(int x=0;x<n;x++){
  int ci=0,co=0;
  for(int j=0;j<HK;j++){
   int y=temporalIC[(size_t)x*HK+j];
   if(y>=0&&compatible(y,x)){
    hIC[(size_t)x*HK+ci]=y;hIV[(size_t)x*HK+ci++]=temporalIV[(size_t)x*HK+j];
   }
   y=temporalOC[(size_t)x*HK+j];
   if(y>=0&&compatible(x,y)){
    origOC[(size_t)x*HK+co]=y;origOV[(size_t)x*HK+co++]=temporalOV[(size_t)x*HK+j];
   }
  }
  hIF[x]=ci?temporalIF[x]:0;hOF[x]=co?temporalOF[x]:0;
  for(int j=0;j<HK;j++)hV[(size_t)x*H1+j]=hIV[(size_t)x*HK+j];
  hV[(size_t)x*H1+HK]=hIF[x];
 }
 hOC=origOC;hOV=origOV;
}
if(fbAuction>0&&useH&&hardH&&k%fbAG==0){''')
replace('if(inc&&(k==0||(fbAuction>0&&k%fbAG==0))){', 'if(inc&&(k==0||temporalRefresh||(fbAuction>0&&k%fbAG==0))){')
replace('if(k==0)buildRev(hIC,rIs,rIx,rIi);', 'if(k==0||temporalRefresh)buildRev(hIC,rIs,rIx,rIi);')

replace('const bool inc=useH&&hardH&&fbInc;', '''const bool inc=useH&&hardH&&fbInc;
vector<int> sinkNodes;
for(int x=0;x<n;x++){
 bool ok=rR[x]==n-1;
 for(int w=0;w<WD;w++)if(temporalAfter[x][w])ok=false;
 if(ok)sinkNodes.push_back(x);
}
vector<float> sinkCorrection(n), sinkBest(n), sinkSecond(n);
vector<int> sinkTarget(n);
''')
replace('const bool R=restricted||useF;', '''
if((temporalMode&8)&&inc&&k+1<n){
 float first=1e20f,second=1e20f;int arg=-1;
 for(int x:sinkNodes)if(!placed(s,x)){
  const short*oc=hOC.data()+(size_t)x*HK;
  const int j=fbNx(s.pl,oc,0,HK),j2=j<HK?fbNx(s.pl,oc,j+1,HK):HK;
  const float v=j<HK?hOV[(size_t)x*HK+j]:hOF[x];
  sinkBest[x]=v;sinkSecond[x]=j2<HK?hOV[(size_t)x*HK+j2]:hOF[x];
  sinkTarget[x]=j<HK?oc[j]:-1;
  if(v<first){second=first;first=v;arg=x;}else second=min(second,v);
 }
 fill(sinkCorrection.begin(),sinkCorrection.end(),first);
 if(arg>=0)sinkCorrection[arg]=second;
 for(int x:sinkNodes)if(!placed(s,x)&&sinkTarget[x]>=0){
  int t=sinkTarget[x];sinkCorrection[t]=min(sinkCorrection[t],sinkSecond[x]);
 }
}
const size_t endpointNp=np;
const bool R=restricted||useF;''')
replace('if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}', '''
if((temporalMode&8)&&inc&&k+1<n)for(size_t j=endpointNp;j<np;j++){
 const float correction=sinkCorrection[props[j]&511];
 if(correction<1e19f)pm[j]-=(float)(fbHT*correction);
}
if(!restricted){fbSC+=cf[0];fbSF+=cf[1];}''')

(HERE / 'temporal_beam.h').write_text(source)

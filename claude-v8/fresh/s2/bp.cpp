// Block or-opt polish: cut order at links whose W value < thr, move runs of 1..KB consecutive blocks to any block boundary,
// exact objective, first-improvement until no gain. usage: bp IN ORDER thr KB
#include "common.h"
int main(int argc,char**argv){FILE*f=fopen(argv[1],"r");Inst I=readInst(f);fclose(f);int n=I.n;vector<int>p=readOrder(argv[2],n);
  double thr=atof(argv[3]);int KB=atoi(argv[4]);Ev z0=evalP(I,p);double kr=.002*(I.Q+z0.g);
  auto W=[&](int a,int b){return (double)I.s(a,b)-kr*I.rr(a,b);};
  double best=objOf(I,z0);fprintf(stderr,"start %.4f\n",pointsOf(I,z0));int moves=0;
  for(int pass=0;pass<50;pass++){bool imp=false;
    // block boundaries
    vector<int>bd;bd.push_back(0);for(int k=0;k+1<n;k++)if(W(p[k],p[k+1])<thr)bd.push_back(k+1);bd.push_back(n);int nb=bd.size()-1;
    for(int x=0;x<nb&&!imp;x++)for(int kb=1;kb<=KB&&x+kb<=nb&&!imp;kb++){int i=bd[x],e=bd[x+kb];
      for(int y=0;y<=nb&&!imp;y++){int q=bd[y];if(q>=i&&q<=e)continue;vector<int>c;c.reserve(n);
        if(q<i){c.insert(c.end(),p.begin(),p.begin()+q);c.insert(c.end(),p.begin()+i,p.begin()+e);c.insert(c.end(),p.begin()+q,p.begin()+i);c.insert(c.end(),p.begin()+e,p.end());}
        else{c.insert(c.end(),p.begin(),p.begin()+i);c.insert(c.end(),p.begin()+e,p.begin()+q);c.insert(c.end(),p.begin()+i,p.begin()+e);c.insert(c.end(),p.begin()+q,p.end());}
        Ev z=evalP(I,c);if(!z.ok)continue;double o=objOf(I,z);if(o>best+1e-12){best=o;p=c;imp=true;moves++;}}}
    if(!imp)break;}
  Ev z=evalP(I,p);fprintf(stderr,"end %.4f moves %d\n",pointsOf(I,z),moves);for(int k=0;k<n;k++)printf("%d%c",p[k]+1,k+1==n?'\n':' ');}

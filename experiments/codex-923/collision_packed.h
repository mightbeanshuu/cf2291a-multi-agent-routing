struct CPCache{uint8_t choices[2][512];int penalty[2];};
static int cpValue(const FBX&X,int side,int x,int i){return side?(i<X.HK?X.qO[x*X.HK+i]:X.qF[x]):X.qV[x*X.H1+i];}
static int cpGap(const FBX&X,int side,int x,int a,int b){return std::max(0,cpValue(X,side,x,a)-cpValue(X,side,x,b));}
static void cpBuild(const FBX&X,const uint64_t*pl,CPCache&c){
    for(int side=0;side<2;side++){
        const short*C=side?X.hOC:X.hIC;int maximum[512]={},sum=0;
        for(int x=0;x<X.n;x++)if(!((pl[x>>6]>>(x&63))&1)){
            const short*row=C+(size_t)x*X.HK;int a=fbNx(pl,row,0,X.HK),b=a<X.HK?fbNx(pl,row,a+1,X.HK):X.HK;
            c.choices[side][x]=a|(b<<4);int gap=cpGap(X,side,x,a,b);sum+=gap;
            if(a<X.HK)maximum[row[a]]=std::max(maximum[row[a]],gap);
        }
        for(int x=0;x<X.n;x++)sum-=maximum[x];c.penalty[side]=sum;
    }
}
static int cpRemove(const FBX&X,const uint64_t*pl,int t,const CPCache&p,int side,CPCache*child=nullptr){
    const short*C=side?X.hOC:X.hIC,*rx=side?X.rOx:X.rIx;
    const int*rs=side?X.rOs:X.rIs;const uint8_t*ri=side?X.rOi:X.rIi,*choice=p.choices[side];
    int groups[512],ng=0;uint64_t seen[8]={};
    auto touch=[&](int x,int i){if(i>=X.HK)return;int g=C[(size_t)x*X.HK+i];uint64_t bit=1ULL<<(g&63);if(!(seen[g>>6]&bit)){seen[g>>6]|=bit;groups[ng++]=g;}};
    int change=-cpGap(X,side,t,choice[t]&15,choice[t]>>4);touch(t,choice[t]&15);
    for(int e=rs[t];e<rs[t+1];e++){
        int x=rx[e],i=ri[e];if((pl[x>>6]>>(x&63))&1)continue;int f=choice[x]&15,s=choice[x]>>4;if(i!=f&&i!=s)continue;
        const short*row=C+(size_t)x*X.HK;int a=fbNx(pl,row,f,X.HK),b=a<X.HK?fbNx(pl,row,a+1,X.HK):X.HK;
        change+=cpGap(X,side,x,a,b)-cpGap(X,side,x,f,s);touch(x,f);touch(x,a);
        if(child)child->choices[side][x]=a|(b<<4);
    }
    for(int j=0;j<ng;j++){
        int g=groups[j],oldMax=0,newMax=0;
        for(int e=rs[g];e<rs[g+1];e++){
            int x=rx[e];if(x!=t&&((pl[x>>6]>>(x&63))&1))continue;const short*row=C+(size_t)x*X.HK;
            int a=choice[x]&15,b=choice[x]>>4;
            if(a<X.HK&&row[a]==g)oldMax=std::max(oldMax,cpGap(X,side,x,a,b));
            if(x==t)continue;
            if(a<X.HK&&row[a]==t){a=fbNx(pl,row,a+1,X.HK);b=a<X.HK?fbNx(pl,row,a+1,X.HK):X.HK;}
            else if(b<X.HK&&row[b]==t)b=fbNx(pl,row,b+1,X.HK);
            if(a<X.HK&&row[a]==g)newMax=std::max(newMax,cpGap(X,side,x,a,b));
        }
        change-=newMax-oldMax;
    }
    int result=p.penalty[side]+change;if(child)child->penalty[side]=result;
    return result;
}

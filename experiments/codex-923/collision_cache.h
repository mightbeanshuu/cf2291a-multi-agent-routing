struct CPCache{uint8_t first[2][512],second[2][512];uint16_t maximum[2][512];int penalty[2];};
static int cpValue(const FBX&X,int side,int x,int i){return side?(i<X.HK?X.qO[x*X.HK+i]:X.qF[x]):X.qV[x*X.H1+i];}
static int cpGap(const FBX&X,int side,int x,int a,int b){return std::max(0,cpValue(X,side,x,a)-cpValue(X,side,x,b));}
static void cpBuild(const FBX&X,const uint64_t*pl,CPCache&c){
    for(int side=0;side<2;side++){
        const short*C=side?X.hOC:X.hIC;std::fill(c.maximum[side],c.maximum[side]+X.n,0);int sum=0;
        for(int x=0;x<X.n;x++)if(!((pl[x>>6]>>(x&63))&1)){
            const short*row=C+(size_t)x*X.HK;int a=fbNx(pl,row,0,X.HK),b=a<X.HK?fbNx(pl,row,a+1,X.HK):X.HK;
            c.first[side][x]=a;c.second[side][x]=b;int gap=cpGap(X,side,x,a,b);sum+=gap;
            if(a<X.HK)c.maximum[side][row[a]]=std::max<int>(c.maximum[side][row[a]],gap);
        }
        for(int x=0;x<X.n;x++)sum-=c.maximum[side][x];c.penalty[side]=sum;
    }
}
static int cpRemove(const FBX&X,const uint64_t*pl,int t,const CPCache&p,int side,CPCache*child=nullptr){
    const short*C=side?X.hOC:X.hIC,*rx=side?X.rOx:X.rIx;
    const int*rs=side?X.rOs:X.rIs;const uint8_t*ri=side?X.rOi:X.rIi;
    const uint8_t*f=p.first[side],*s=p.second[side];int groups[512],ng=0;uint64_t seen[8]={};
    auto touch=[&](int x,int i){if(i>=X.HK)return;int g=C[(size_t)x*X.HK+i];uint64_t bit=1ULL<<(g&63);if(!(seen[g>>6]&bit)){seen[g>>6]|=bit;groups[ng++]=g;}};
    int change=-cpGap(X,side,t,f[t],s[t]);touch(t,f[t]);
    for(int e=rs[t];e<rs[t+1];e++){
        int x=rx[e],i=ri[e];if((pl[x>>6]>>(x&63))&1)continue;if(i!=f[x]&&i!=s[x])continue;
        const short*row=C+(size_t)x*X.HK;int a=fbNx(pl,row,f[x],X.HK),b=a<X.HK?fbNx(pl,row,a+1,X.HK):X.HK;
        change+=cpGap(X,side,x,a,b)-cpGap(X,side,x,f[x],s[x]);touch(x,f[x]);touch(x,a);
        if(child){child->first[side][x]=a;child->second[side][x]=b;}
    }
    for(int j=0;j<ng;j++){
        int g=groups[j],maximum=0;
        for(int e=rs[g];e<rs[g+1];e++){
            int x=rx[e];if((pl[x>>6]>>(x&63))&1)continue;const short*row=C+(size_t)x*X.HK;
            int a=f[x],b=s[x];if(a<X.HK&&row[a]==t){a=fbNx(pl,row,a+1,X.HK);b=a<X.HK?fbNx(pl,row,a+1,X.HK):X.HK;}
            else if(b<X.HK&&row[b]==t)b=fbNx(pl,row,b+1,X.HK);
            if(a<X.HK&&row[a]==g)maximum=std::max(maximum,cpGap(X,side,x,a,b));
        }
        change-=maximum-p.maximum[side][g];if(child)child->maximum[side][g]=maximum;
    }
    int result=p.penalty[side]+change;if(child)child->penalty[side]=result;
    return result;
}

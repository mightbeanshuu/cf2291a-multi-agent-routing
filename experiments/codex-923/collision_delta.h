// Exact change in the first-choice collision bound when one row and column disappear.
struct CollisionSide {
    int n,hk,stride;const short*C;const float*V,*fallback;
    const int*revStart;const short*revRow;const uint8_t*revIndex;
    int first[512],second[512],top[512],head[512],next[512];
    float gap[512],maximum[512];double penalty=0;
    int revision=0,mark[512]={},groupMark[512]={},newTop[512];float newGap[512];
    CollisionSide(int n_,int hk_,int stride_,const short*c,const float*v,const float*f,const int*rs,const short*rr,const uint8_t*ri):n(n_),hk(hk_),stride(stride_),C(c),V(v),fallback(f),revStart(rs),revRow(rr),revIndex(ri){}
    float value(int x,int i)const{return i<hk?V[(size_t)x*stride+i]:fallback[x];}
    void prepare(const uint64_t*pl){
        std::fill(head,head+n,-1);std::fill(maximum,maximum+n,0.f);penalty=0;
        for(int x=0;x<n;x++)if(!((pl[x>>6]>>(x&63))&1)){
            const short*c=C+(size_t)x*hk;
            int a=fbNx(pl,c,0,hk),b=a<hk?fbNx(pl,c,a+1,hk):hk;
            first[x]=a;second[x]=b;top[x]=a<hk?c[a]:-1;gap[x]=std::max(0.f,value(x,a)-value(x,b));
            penalty+=gap[x];if(top[x]>=0){int g=top[x];maximum[g]=std::max(maximum[g],gap[x]);next[x]=head[g];head[g]=x;}
        }
        for(int g=0;g<n;g++)penalty-=maximum[g];
    }
    double remove(const uint64_t*pl,int t){
        ++revision;int changed[512],groups[512],nc=0,ng=0;double ds=0;
        auto touch=[&](int g){if(g>=0&&groupMark[g]!=revision){groupMark[g]=revision;groups[ng++]=g;}};
        auto update=[&](int x,int g,float v){mark[x]=revision;newTop[x]=g;newGap[x]=v;changed[nc++]=x;touch(top[x]);touch(g);ds+=v-gap[x];};
        update(t,-1,0);
        for(int e=revStart[t];e<revStart[t+1];e++){
            int x=revRow[e],ix=revIndex[e];if((pl[x>>6]>>(x&63))&1)continue;
            if(ix!=first[x]&&ix!=second[x])continue;
            const short*c=C+(size_t)x*hk;int a=fbNx(pl,c,first[x],hk),b=a<hk?fbNx(pl,c,a+1,hk):hk;
            update(x,a<hk?c[a]:-1,std::max(0.f,value(x,a)-value(x,b)));
        }
        for(int j=0;j<ng;j++){
            int g=groups[j];float m=0;
            for(int x=head[g];x>=0;x=next[x]){
                if(mark[x]==revision){if(newTop[x]==g)m=std::max(m,newGap[x]);}
                else m=std::max(m,gap[x]);
            }
            for(int j=0;j<nc;j++){int x=changed[j];if(top[x]!=g&&newTop[x]==g)m=std::max(m,newGap[x]);}
            ds-=m-maximum[g];
        }
        const double result=penalty+ds;
#ifdef COLLISION_AUDIT
        double sum=0;float mx[512]={};
        for(int x=0;x<n;x++)if(!((pl[x>>6]>>(x&63))&1)){
            const short*c=C+(size_t)x*hk;int a=fbNx(pl,c,0,hk);if(a>=hk)continue;int b=fbNx(pl,c,a+1,hk);
            float v=std::max(0.f,value(x,a)-value(x,b));sum+=v;mx[c[a]]=std::max(mx[c[a]],v);
        }
        for(int g=0;g<n;g++)sum-=mx[g];
        if(std::abs(result-sum)>1e-8){fprintf(stderr,"collision delta mismatch %.12g %.12g\n",result,sum);abort();}
#endif
        return result;
    }
};

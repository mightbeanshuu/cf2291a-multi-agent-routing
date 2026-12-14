from pathlib import Path

HERE = Path(__file__).resolve().parent
BASE = HERE.parent / 'codex-918/current-baseline.cpp'
s = BASE.read_text()

def replace(old, new):
    global s
    assert s.count(old) == 1, (old[:100], s.count(old))
    s = s.replace(old, new)

replace('struct FBPr{long long reg;int parent;short t;};',
        'static int fbRetro=0;\nstruct FBPr{long long reg;int parent;short t;unsigned short off;double dv;};')
replace('memcpy(&r->parent,&v,8);', 'memcpy(&r->parent,&v,8);r->dv=0;')
replace('short last,minRank,dcrit,U;};', 'short last,minRank,dcrit,U,tail[9];};')
replace('vector<short> ha((size_t)n*W);', 'vector<short> ha((size_t)n*W);vector<unsigned char> hoff((size_t)n*W);')
replace('uniq.clear();\nfor(int id:sel)', '''
if(fbRetro!=0&&k>0){
    const size_t ns=sel.size();
    if(props.size()<np+ns){props.resize(np+ns);pm.resize(np+ns);}
    for(size_t si=0;si<ns;si++){
        const int id=sel[si];const Pr q=props[id];const St&st=cur[q.parent];
        const int t=q.t,len=min(k,9),mx=min(min(k,8),abs(fbRetro));
        long long os=0,ps=0;double bestDelta=-1e100,bestDv=0;long long bestReg=0;int bestOff=0;
        for(int off=1;fbRetro>0&&off<=mx;off++){
            const int u=st.tail[len-off];os+=oR[u];ps+=pR[u];
            if(rR[u]<k-off+1)break;
            if((predB[(size_t)t*WD+(u>>6)]>>(u&63))&1)break;
            if(lR[t]>k-off||rR[t]<k-off)continue;
            const int v=len-off>0?st.tail[len-off-1]:-1;
            const long long dr=oR[t]*ps-pR[t]*os,reg=q.reg+dr;
            if(st.cost+reg>I.B)continue;
            const double dv=(v<0?0.0:Wt[(size_t)v*n+t]-Wt[(size_t)v*n+u])
                +Wt[(size_t)t*n+u]-Wt[(size_t)st.last*n+t];
            const double delta=dv-invB*(double)dr;
            if(delta>bestDelta){bestDelta=delta;bestOff=off;bestDv=dv;bestReg=reg;}
        }
        if(fbRetro<0)for(int dist=2;dist<=mx;dist++){
            const int a=len-dist,b=len-1,u=st.tail[a],v=st.tail[b];
            if(rR[u]<k-1||lR[v]>k-dist)continue;
            bool ok=true;long long mo=0,mp=0;
            for(int z=a+1;z<=b;z++)if((predB[(size_t)st.tail[z]*WD+(u>>6)]>>(u&63))&1)ok=false;
            for(int z=a;z<b;z++)if((predB[(size_t)v*WD+(st.tail[z]>>6)]>>(st.tail[z]&63))&1)ok=false;
            if(!ok)continue;
            for(int z=a+1;z<b;z++){mo+=oR[st.tail[z]];mp+=pR[st.tail[z]];}
            const long long dr=(oR[v]-oR[u])*mp+(pR[u]-pR[v])*mo+oR[v]*pR[u]-oR[u]*pR[v];
            if(st.cost+q.reg+dr>I.B)continue;
            auto node=[&](int z,bool change){if(z<0)return -1;if(z==len)return t;
                if(change){if(z==a)return v;if(z==b)return u;}return (int)st.tail[z];};
            auto edge=[&](int z,bool change){int x=node(z,change),y=node(z+1,change);return x<0?0.0:(double)Wt[(size_t)x*n+y];};
            double dv=0;for(int z=a-1;z<=b;z++)if(z==a-1||z==a||z==b-1||z==b)dv+=edge(z,true)-edge(z,false);
            const double delta=dv-invB*(double)dr;
            if(delta>0&&delta>bestDelta){bestDelta=delta;bestOff=16+dist;bestDv=dv;bestReg=q.reg+dr;}
        }
        if(bestOff){Pr z=q;z.off=bestOff;z.dv=bestDv;z.reg=bestReg;props[np]=z;
            pm[np]=pm[id]+bestDelta;sel.push_back((int)np++);}
    }
}
uniq.clear();
for(int id:sel)''')
replace('((cur[q.parent].h^zh[q.t])+zl[q.t])',
        '((cur[q.parent].h^zh[q.t])+zl[q.off&&q.off<16?cur[q.parent].last:q.t])')
replace('c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.last=(short)t;', '''
c.cost+=q.reg;if(c.last>=0)c.val+=Wt[(size_t)c.last*n+t];c.val+=q.dv;
{const int len=min(k,9),pos=len-(q.off<16?q.off:0);short tmp[10];for(int j=0;j<pos;j++)tmp[j]=c.tail[j];
tmp[pos]=(short)t;for(int j=pos;j<len;j++)tmp[j+1]=c.tail[j];
if(q.off>=16)swap(tmp[len-1],tmp[len-(q.off-16)]);
const int skip=len==9;for(int j=skip;j<=len;j++)c.tail[j-skip]=tmp[j];c.last=tmp[len];}''')
replace('ha[(size_t)k*W+idx]=(short)t;', 'ha[(size_t)k*W+idx]=(short)t;hoff[(size_t)k*W+idx]=(unsigned char)q.off;')
start=s.index('if(steer){for(int i=0;i<(int)cur.size();i++){int idx=i,nx=-1;')
end=s.index('int bi=-1;',start)
s=s[:start]+'''auto reconstruct=[&](int idx){vector<int>nodes(n),offs(n),route;route.reserve(n);
for(int k=n-1;k>=0;k--){nodes[k]=ha[(size_t)k*W+idx];offs[k]=hoff[(size_t)k*W+idx];idx=hp[(size_t)k*W+idx];}
for(int k=0;k<n;k++){if(offs[k]<16)route.insert(route.end()-offs[k],nodes[k]);
else{route.push_back(nodes[k]);iter_swap(route.end()-2,route.end()-1-(offs[k]-16));}}return route;};
if(steer){for(int i=0;i<(int)cur.size();i++){auto route=reconstruct(i);double v=0;
for(int k=1;k<n;k++)v+=W0[(size_t)route[k-1]*n+route[k]];cur[i].val=v;}}
#ifdef RETRO_AUDIT
for(int i=0;i<(int)cur.size();i++){
    const auto route=reconstruct(i);long long cost=fbCostOff,tok=I.L0;double val=0;
    vector<int>pos(n,-1);for(int k=0;k<n;k++){
        const int x=route[k],v=sm[x];if(pos[v]>=0||k<lR[x]||k>rR[x])abort();pos[v]=k;
        cost+=I.pin[v]*tok+I.pout[v]*I.o[v];tok+=I.o[v];
        if(k)val+=(steer?W0:Wt)[(size_t)route[k-1]*n+x];
    }
    if(I.preds)for(int v=0;v<n;v++)for(int u:(*I.preds)[v])if(pos[u]>=pos[v])abort();
    if(cost!=cur[i].cost||fabs(val-cur[i].val)>1e-5){fprintf(stderr,"retro delta mismatch %lld %lld %.12f %.12f\\n",cost,cur[i].cost,val,cur[i].val);abort();}
}
#endif
'''+s[end:]
replace('vector<int> order(n);int idx=bi;for(int k=n-1;k>=0;k--){order[k]=sm[ha[(size_t)k*W+idx]];idx=hp[(size_t)k*W+idx];}',
        'vector<int> order=reconstruct(bi);for(int&v:order)v=sm[v];')
replace('fbHT=FBHT0;fbHB=', 'fbRetro=getenv("ROUTE_RETRO")?atoi(getenv("ROUTE_RETRO")):4;fbHT=FBHT0;fbHB=')
(HERE/'retro-full.cpp').write_text(s)
header=s[:s.index('typedef unsigned long long ull;')]
(HERE/'retro.h').write_text(header)
driver=(HERE.parent/'codex-918/smooth.cpp').read_text().replace('beam-smooth.h','retro.h')
driver=driver.replace('fbSmooth=setting("DB_WEIGHT",0);','fbRetro=setting("DB_WEIGHT",0);')
(HERE/'retro.cpp').write_text(driver)

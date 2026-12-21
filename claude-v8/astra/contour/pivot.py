# When the new internal arc is known, draw the middle cut by a heat bath over feasible rotations.
before('const double T0=15,T1=6;',r'''
float pivot=getenv("PIV")?atof(getenv("PIV")):.20;
float heat=getenv("HEAT")?atof(getenv("HEAT")):.88;
int guided=getenv("GUIDE")?atoi(getenv("GUIDE")):1;
''')
sub('len++;if(rn()<1288490188u){',r'''len++;
if(rn()<pivot*4294967296.){
 int u=ri(n),a=ps[co[u*K+ri(K)]],b=ps[u]+1;
 if(!guided){
 a=1+ri(n-1);b=min(n,a+2+ri(85));
 for(int e=0;e<3;e++){
 int z=1+ri(n-1);if(lk[z-1]<lk[a-1])a=z;
 }
 b=min(n,a+2+ri(85));
 for(int e=0;e<4;e++){
 int z=min(n,a+2+ri(85));if(z==n||lk[z-1]<lk[b-1])b=z;
 }
 }
 if(b-a<2||b-a>160)continue;
 int low=a+1,high=b-1,limit[161];limit[b-a]=n;
 for(int k=b-1;k>a;k--)limit[k-a]=min(limit[k-a+1],FL[k]);
 double so=PO[b]-PO[a],sp=PP[b]-PP[a];
 double best=T*heat*gu[rn()&GM],change=0;
 int split=0;U4 g=rn();
 for(int m=a+1;m<=high;m++){
 int k=m-1;
 low=max(low,b-FR[k]);
 if(m<low||m-a>limit[m-a])continue;
 double dc=so*(PP[m]-PP[a])-sp*(PO[m]-PO[a]);
 double f=rl(a,m,b,Wp,M)-kap*dc+T*heat*gu[(g+m)&GM];
 if(f<=best)continue;
 bool ok=true;
 if(hasE){
 if(m-a<=b-m){
 for(int q=a;q<m&&ok;q++)if(NS[q]<b)for(int v:sc[p[q]])if(ps[v]>=m&&ps[v]<b){ok=false;break;}
 }else{
 for(int q=m;q<b&&ok;q++)if(PS[q]>=a)for(int v:pr[p[q]])if(ps[v]>=a&&ps[v]<m){ok=false;break;}
 }
 }
 if(ok)best=f,split=m,change=dc;
 }
 if(split)ap(a,split,b,change);
 continue;
}
if(rn()<1288490188u){''')

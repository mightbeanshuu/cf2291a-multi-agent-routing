# v14b2a: v14s4 + backward solve (whole instance reversed: o<->pin, S/R transposed, edges reversed, windows mirrored, constant cost matched) on sparse-iid family
import sys
s=open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/releases/v14s4/submission.cpp').read()
a='vector<int> deg(n),top;for(int i=0;i<n;i++){deg[i]=in[i].size();if(!deg[i])top.push_back(i);}\nfor(int t=0;t<n;t++)for(int v:out[top[t]])if(!--deg[v])top.push_back(v);\nfor(int u:top)'
assert s.count(a)==1
blk=r'''bool REVI=false;{double sm=0,mx=0;for(int a=0;a<n;a++){double rm=0;for(int b=0;b<n;b++)if(a!=b){sm+=S[a][b];rm=max(rm,S[a][b]);}mx+=rm;}ll so=0;for(int i=0;i<n;i++)so+=o[i];
REVI=n>22&&so>0&&sm/(double(n)*(n-1))<.3*mx/n;if(getenv("ROUTE_REV"))REVI=so>0&&atoi(getenv("ROUTE_REV"));
if(REVI){__int128 C0=0;for(int i=0;i<n;i++)C0+=(__int128)pin[i]*L+(__int128)pout[i]*o[i];ll L2=(ll)(C0/so),res=(ll)(C0-(__int128)L2*so);int j=0;for(int i=1;i<n;i++)if(pin[i]<pin[j])j=i;
for(int i=0;i<n;i++){swap(o[i],pin[i]);pout[i]=0;}pout[j]=res/o[j];B-=res-pout[j]*o[j];L=L2;
for(int a=0;a<n;a++)for(int b=a+1;b<n;b++){swap(S[a][b],S[b][a]);swap(R[a][b],R[b][a]);bool t=edge[a][b];edge[a][b]=edge[b][a];edge[b][a]=t;}
swap(in,out);for(int i=0;i<n;i++){int x=n-1-r[i];r[i]=n-1-l[i];l[i]=x;}}}
'''
s=s.replace(a,blk+a,1)
b='for(int k=0;k<n;k++)cout<<best[k]+1<<(k+1==n?\'\\n\':\' \');'
assert s.count(b)==1
s=s.replace(b,'if(REVI)reverse(best.begin(),best.end());'+b,1)
open(sys.argv[1],'w').write(s)

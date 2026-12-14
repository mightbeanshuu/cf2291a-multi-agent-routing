import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('static int fbW0=0,fbCtl=1;','static int fbW0=0,fbCtl=1;static double ST[16];')
rep('nxt.clear();\nif(fbSelA)','if(W>=1000){vector<char> seen(cur.size(),0);int dp=0;size_t lim=min<size_t>(uniq.size(),(size_t)We);'
 'vector<int> uu=uniq;if(uu.size()>lim){nth_element(uu.begin(),uu.begin()+lim,uu.end(),[&](int a,int b){return pm[a]>pm[b];});uu.resize(lim);}'
 'for(int id:uu){if(!seen[props[id].parent]){seen[props[id].parent]=1;dp++;}}ST[0]++;ST[1]+=uu.size();ST[2]+=dp;double m0s=0;for(int id:uu)m0s+=n-cur[props[id].parent].minRank;ST[3]+=m0s/uu.size();}\n'
 'nxt.clear();\nif(fbSelA)')
rep('fprintf(stderr,"FBT %.4f\\n",fbSecUsed);','fprintf(stderr,"FBT %.4f children %.0f distinctParents/children %.3f avg copy len %.0f of n=%d\\n",fbSecUsed,ST[1]/ST[0],ST[2]/ST[1],ST[3]/ST[0],0);')
open(sys.argv[2],'w').write(s)

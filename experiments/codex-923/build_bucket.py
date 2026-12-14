from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'claude-v8/orc/fbm.cpp').read_text()
s=s.replace('const int PASSES=(int)envd("FPASS",2);','const int PASSES=(int)envd("FPASS",2);const int GROUP=(int)envd("FGROUP",1),FCAP=(int)envd("FCAP",50);')
a='''  const int want=min((int)ch.size(),PRE*W);
  if((int)ch.size()>want)nth_element(ch.begin(),ch.begin()+want,ch.end(),[](const Ch&a,const Ch&b){return a.sc>b.sc;});'''
b='''  int want;vector<int> quotas(MAXF+2,0),usedQuota(MAXF+2,0);
  if(GROUP>0){
   vector<vector<Ch>> buckets(MAXF+2);
   for(const Ch&c:ch){int f=cur[c.par].nf+(c.op==0?1:c.op==3?-1:0);if(f>FCAP)continue;buckets[(f-1)/GROUP].push_back(c);}
   int nb=0;for(auto&b:buckets)nb+=!b.empty();if(!nb)return 5;
   ch.clear();int remaining=W;
   for(int g=0;g<(int)buckets.size();g++)if(!buckets[g].empty()){
    auto&b=buckets[g];int q=remaining/nb--;remaining-=q;quotas[g]=q;int keep=min((int)b.size(),PRE*q);
    if((int)b.size()>keep)nth_element(b.begin(),b.begin()+keep,b.end(),[](const Ch&a,const Ch&b){return a.sc>b.sc;});
    ch.insert(ch.end(),b.begin(),b.begin()+keep);
   }want=ch.size();
  }else{want=min((int)ch.size(),PRE*W);if((int)ch.size()>want)nth_element(ch.begin(),ch.begin()+want,ch.end(),[](const Ch&a,const Ch&b){return a.sc>b.sc;});}'''
assert s.count(a)==1;s=s.replace(a,b)
a='const St&t=tmp[ord2[c]];const uint64_t h=t.hash;'
b='const St&t=tmp[ord2[c]];int group=GROUP>0?(t.nf-1)/GROUP:0;if(GROUP>0&&usedQuota[group]>=quotas[group])continue;const uint64_t h=t.hash;'
assert s.count(a)==1;s=s.replace(a,b)
s=s.replace('   nxt.push_back(t);}','   usedQuota[group]++;nxt.push_back(t);}')
(HERE/'bucket.cpp').write_text(s)

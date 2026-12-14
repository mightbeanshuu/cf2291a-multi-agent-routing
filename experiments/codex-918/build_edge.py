from pathlib import Path
root=Path(__file__).resolve().parent
s=(root.parent/'codex-915/beam-marginal.h').read_text().replace('static double fbMarginal=0;', 'static std::vector<float> fbEdgePenalty;\nstatic double fbMarginal=0;')
needle='w[b]=(float)(alpha*sr[sm[b]]-.002*rr[sm[b]]);'
assert s.count(needle)==1
s=s.replace(needle,'w[b]=(float)(alpha*(sr[sm[b]]-(fbEdgePenalty.empty()?0:fbEdgePenalty[(size_t)sm[a]*n+sm[b]]))-.002*rr[sm[b]]);')
(root/'beam-edge.h').write_text(s)
d=(root.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','beam-edge.h')
d=d.replace('clock_t start=clock();','''if(const char*path=getenv("DB_REF")){FILE*f=fopen(path,"r");if(!f)return 3;vector<int>ref(n);for(int&i:ref){if(fscanf(f,"%d",&i)!=1)return 4;--i;}fclose(f);double g=0;for(int k=1;k<n;k++)g+=S[(size_t)ref[k-1]*n+ref[k]];
vector<pair<double,int>>utility;for(int k=1;k<n;k++){int a=ref[k-1],b=ref[k];utility.emplace_back(100-S[(size_t)a*n+b]+.002*(Q+g)*R[(size_t)a*n+b],k);}
sort(utility.rbegin(),utility.rend());fbEdgePenalty.assign((size_t)n*n,0);int ct=max(1,int(setting("DB_FRACTION",1)*(n-1)));double weight=setting("DB_PENALTY",0);for(int i=0;i<min(ct,n-1);i++){int k=utility[i].second;fbEdgePenalty[(size_t)ref[k-1]*n+ref[k]]=weight;}}
clock_t start=clock();''')
(root/'edge.cpp').write_text(d)

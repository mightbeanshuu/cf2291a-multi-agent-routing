from pathlib import Path
root=Path(__file__).resolve().parent
s=(root.parent/'codex-915/beam-marginal.h').read_text()
s=s.replace('static double fbMarginal=0;', 'static std::vector<int> fbRef; static double fbRefMix=0;\nstatic double fbMarginal=0;')
needle='vector<int> rk(n);for(int t=0;t<n;t++)rk[sm[t]]=t;'
s=s.replace(needle,'''const bool reordered=fbRefMix>0&&(int)fbRef.size()==n;
if(reordered){vector<double> priority(n);for(int t=0;t<n;t++)priority[sm[t]]=(1-fbRefMix)*t;for(int t=0;t<n;t++)priority[fbRef[t]]+=fbRefMix*t;stable_sort(sm.begin(),sm.end(),[&](int a,int b){return priority[a]<priority[b];});}
'''+needle)
s=s.replace('s.dcrit<0||Csm>I.B','s.dcrit<0||(!reordered&&Csm>I.B)')
s=s.replace('if(reg<=room)', 'if(reordered||reg<=room)')
(root/'beam-rank.h').write_text(s)
d=(root.parent/'codex-915/beam.cpp').read_text().replace('beam-marginal.h','beam-rank.h')
d=d.replace('clock_t start=clock();', '''if(const char*path=getenv("DB_REF")){FILE*f=fopen(path,"r");if(!f)return 3;for(int i=0;i<n;i++){int x;if(fscanf(f,"%d",&x)!=1)return 4;fbRef.push_back(x-1);}fclose(f);}fbRefMix=setting("DB_MIX",0);
clock_t start=clock();''')
(root/'rank.cpp').write_text(d)

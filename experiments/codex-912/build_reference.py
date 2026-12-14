from pathlib import Path
root=Path(__file__).resolve().parent
s=(root/'beam.cpp').read_text()
marker='clock_t start=clock();auto p=fastBeam('
insert='''vector<double> refIn(n,0),refReg(n,0);double rp=setting("REF_PI",0),rc=setting("REF_PC",0);
if(getenv("DB_REF")){FILE*f=fopen(getenv("DB_REF"),"r");if(!f)return 3;vector<int>ref(n);for(int&i:ref){if(fscanf(f,"%d",&i)!=1)return 4;--i;}fclose(f);vector<char>done(n,0);
 for(int k=0;k<n;k++){int v=ref[k];if(k)refIn[v]=rp*(S[(size_t)ref[k-1]*n+v]/max(1.,Q+.9*100*(n-1))-.002*R[(size_t)ref[k-1]*n+v]);
 long long so=0,sp=0;for(int u=0;u<n;u++)if(!done[u]&&u!=v&&((__int128)o[u]*pi[v]<(__int128)o[v]*pi[u])){so+=o[u];sp+=pi[u];}
 refReg[v]=rc*(double)(o[v]*sp-pi[v]*so);done[v]=1;}}
'''
assert s.count(marker)==1;s=s.replace(marker,insert+marker)
s=s.replace('[](){return false;});', '[](){return false;},nullptr,0,0,1,refIn.data(),refReg.data());')
(root/'beam-reference.cpp').write_text(s)

from pathlib import Path
root=Path(__file__).resolve().parent
s=(root.parents[1]/'claude-v8/cs.cpp').read_text()
s=s.replace('auto wOf=[&](int a,int b)->double{return W[(size_t)a*n+b];};','''const double gls=envd("GLS_WEIGHT",.05)*scale,glsCost=envd("GLS_COST",0);const long long stall=(long long)envd("GLS_STALL",8192);long long lastAcc=0,lastPen=0,penUpdates=0;
 vector<int> penalties((size_t)n*n,0);
 auto wOf=[&](int a,int b)->double{return W[(size_t)a*n+b]-gls*penalties[(size_t)a*n+b];};''')
s=s.replace('it++;\n  int Lb=', '''if(gls>0&&it-lastPen>=stall){
   if(acc==lastAcc){double utility=-1;int chosen=-1;
    for(int k=0;k<n-1;k++){int a=p[k],b=p[k+1];size_t e=(size_t)a*n+b;
     double regret=0;if(glsCost>0){int ra=rk[a],rb=rk[b];for(int x=0;x<n;x++)if(rk[x]>min(ra,rb)&&rk[x]<max(ra,rb))regret+=min(fabs(o[a]*pin[x]-pin[a]*o[x]),fabs(o[b]*pin[x]-pin[b]*o[x]));regret+=max(0.,o[a]*pin[b]-o[b]*pin[a]);}
     double u=((100.-S[e])/D+.002*R[e]+glsCost*regret/B)/(1.+penalties[e]);
     if(u>utility){utility=u;chosen=(int)e;}}
    if(chosen>=0){penalties[chosen]++;penUpdates++;}
   }lastAcc=acc;lastPen=it;
  }
  it++;
  int Lb=''')
s=s.replace('double f=el/limit;T=T0*pow(T1/T0,f);','double f=el/limit;T=getenv("GLS_WEIGHT")?0:T0*pow(T1/T0,f);')
s=s.replace('it,acc,scale,(int)startValid,bestObj,(int)haveBest);','it,acc,scale,(int)startValid,bestObj,(int)haveBest); fprintf(stderr,"GLS penalties %lld\\n",penUpdates);')
(root/'gls.cpp').write_text(s)

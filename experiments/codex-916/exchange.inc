   // Four-boundary exchange A M B -> B M A, with independent block lengths.
   // Search several promising partners and lengths before testing acceptance.
   if(found&&!spFam&&n>=6&&dbPeriod>0&&rb(dbPeriod)==0){
    int anchor=rb(n-1),startA=anchor+1;
    const auto& partners=nb2[p[anchor]];
    int aa=-1,bb=-1,cc=-1,dd=-1;Eval chosen=cur;
    double bestDelta=-1e100,alpha=1./max(1e-100,Q+cur.g);
    int begin=rb(max(1,int(partners.size())));
    for(int z=0;z<min(dbTop,int(partners.size()));z++){
     int startB=positions[partners[(begin+z)%partners.size()]];
     int a=min(startA,startB),c=max(startA,startB);
     if(c-a<2)continue;
     for(int la=1;la<=min(dbLength,c-a-1);la++){
      int b=a+la;ll oa=prefixO[b]-prefixO[a],pa=prefixP[b]-prefixP[a];
      ll om=prefixO[c]-prefixO[b],pm=prefixP[c]-prefixP[b];
      for(int lb=1;lb<=min(dbLength,n-c);lb++){
       int d=c+lb;ll ob=prefixO[d]-prefixO[c],pb=prefixP[d]-prefixP[c];
       Eval next=cur;next.c+=(ob-oa)*pm+(pa-pb)*om+ob*pa-oa*pb;
       if(next.c>Bsoft)continue;
       int pre=at(a-1),af=at(a),al=at(b-1),mf=at(b),ml=at(c-1),bf=at(c),bl=at(d-1),post=at(d);
       next.g+=s(pre,bf)+s(bl,mf)+s(ml,af)+s(al,post)-s(pre,af)-s(al,mf)-s(ml,bf)-s(bl,post);
       next.e+=rr(pre,bf)+rr(bl,mf)+rr(ml,af)+rr(al,post)-rr(pre,af)-rr(al,mf)-rr(ml,bf)-rr(bl,post);
       dbTrials++;
       double delta=alpha*(next.g-cur.g)-.002*(next.e-cur.e)-LAMC*double(next.c-cur.c)/B;
       if(delta>bestDelta){bestDelta=delta;aa=a;bb=b;cc=c;dd=d;chosen=next;}
      }
     }
    }
    if(aa<0)continue;
    double delta=obj(chosen,false)-obj(cur,false);
    if(!(delta>=0||(temp>0&&unif()<exp(delta/temp))))continue;
    int la=bb-aa,lm=cc-bb,lb=dd-cc;bool ok=true;
    for(int k=aa;k<bb;k++){int u=p[k],dest=k+lm+lb;if(dest<l[u]||dest>r[u]){ok=false;break;}}
    if(ok)for(int k=bb;k<cc;k++){int u=p[k],dest=k+lb-la;if(dest<l[u]||dest>r[u]){ok=false;break;}}
    if(ok)for(int k=cc;k<dd;k++){int u=p[k],dest=k-la-lm;if(dest<l[u]||dest>r[u]){ok=false;break;}}
    if(ok&&m){
     for(int k=aa;k<bb&&ok;k++)for(int v:out[p[k]])if(positions[v]>=bb&&positions[v]<dd){ok=false;break;}
     for(int k=cc;k<dd&&ok;k++)for(int v:in[p[k]])if(positions[v]>=aa&&positions[v]<cc){ok=false;break;}
    }
    if(!ok)continue;
    rotate(p.begin()+aa,p.begin()+cc,p.begin()+dd);
    rotate(p.begin()+aa+lb,p.begin()+aa+lb+la,p.begin()+dd);
    cur=chosen;refresh(aa,dd-1);accepted++;legal++;dbAccepted++;
#ifdef LOCAL_CHECK
    {Eval actual=eval(p);if(actual.c!=cur.c||abs(actual.g-cur.g)>1e-6||abs(actual.e-cur.e)>1e-6){cerr<<"separated exchange delta mismatch\n";abort();}
     for(int u=0;u<n;u++){if(positions[u]<l[u]||positions[u]>r[u])abort();for(int v:out[u])if(positions[u]>=positions[v])abort();}}
#endif
    double before=score(bestE);remember();if(score(bestE)>before+1e-12)dbBest++;
    continue;
   }

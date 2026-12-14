"""Track true-score improvements before cost-biased beam pruning and merging."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
s=(ROOT/'solver-v8-reference.cpp').read_text()
def change(old,new):
    global s
    assert s.count(old)==1,old
    s=s.replace(old,new)
change('for(int parent=0;parent<int(beam.size());parent++){', '''// The exploration merit weights token cost more heavily than the scorer.
     // Inspect every feasible proposal before pruning, including merged states.
     Eval trueE=bestE;Proposal trueProposal{};bool trueImproved=false;
     for(int parent=0;parent<int(beam.size());parent++){''')
change('double merit=alpha*z.g-LAMR*.002*z.e-LAMC*double(z.c)/B;', '''double merit=alpha*z.g-LAMR*.002*z.e-LAMC*double(z.c)/B;
        double q=Q+trueE.g;
        double penalty=.002*(z.e-trueE.e)+double(z.c-trueE.c)/B;
        double dg=z.g-trueE.g;
        // Concavity: log(1+dg/q) <= dg/q. Only compute log on survivors.
        bool canImprove=q<=0||dg/q-penalty>1e-13;
        if(canImprove&&score(z)>score(trueE)+1e-12){
         trueE=z;trueProposal={parent,j,len,z,merit,hash,key};trueImproved=true;
        }''')
change('int keep=min(width,int(proposals.size()));', '''if(trueImproved){
      const auto& chosen=trueProposal;const auto& origin=beam[chosen.parent].order;
      p.assign(origin.begin(),origin.begin()+n);int j=chosen.j,len=chosen.len;
      if(j>k)rotate(p.begin()+k,p.begin()+j,p.begin()+j+len);
      if(j<k)rotate(p.begin()+j-len+1,p.begin()+j+1,p.begin()+k+1);
      cur=trueE;
#ifdef LOCAL_CHECK
      Eval z=eval(p);if(z.c!=cur.c||abs(z.g-cur.g)>1e-6||abs(z.e-cur.e)>1e-6)abort();
      vector<int> ps(n);for(int t=0;t<n;t++)ps[p[t]]=t;
      for(int u=0;u<n;u++){if(ps[u]<l[u]||ps[u]>r[u])abort();for(int v:out[u])if(ps[u]>=ps[v])abort();}
#endif
      accepted++;beamGains++;remember();
     }
     int keep=min(width,int(proposals.size()));''')
(ROOT/'solver-v9-frontier.cpp').write_text(s)
print('Built solver-v9-frontier.cpp')

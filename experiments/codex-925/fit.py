from pathlib import Path
import json,numpy as np
H=Path(__file__).resolve().parent;D=H.parents[1]/'results/c925-distill'
names=['pm','prefix_value','neg_cost','incoming','outgoing','marginal_sum','marginal_square','marginal_cube','marginal_abs','marginal_negative','urgency']
def load(split):
 groups=[]
 for f in sorted(D.glob(split+'-*.jsonl')):
  rr=[json.loads(x) for x in f.read_text().splitlines()]
  for rd,d in sorted(set((x['round'],x['depth']) for x in rr)):
   r=[x for x in rr if (x['round'],x['depth'])==(rd,d)];X=np.array([x['features'] for x in r]);y=np.array([x['label'] for x in r]);groups.append((f.stem,d,X,y))
 return groups
tr,ho=load('train'),load('hold');print('groups',len(tr),len(ho))
def corr(a,b):return float(np.corrcoef(a,b)[0,1]) if a.std()>1e-14 and b.std()>1e-14 else 0.
reports=[]
for features in [[0],[0,1,2,3,4],[0,1,2,3,4,5,6,7,10],[0,3,4,5,6,7],[0,5,6,7]]:
 XX=[];YY=[]
 for _,_,x,y in tr:
  X=x[:,features];XX.append(X-X.mean(0));YY.append(y-y.mean())
 X=np.vstack(XX);y=np.concatenate(YY);sd=X.std(0)+1e-15;Z=X/sd
 w=np.linalg.solve(Z.T@Z+len(y)*.05*np.eye(len(features)),Z.T@y)/sd
 out=dict(features=[names[i] for i in features],coefficients=w.tolist(),train_groups=len(tr),hold_groups=len(ho),metrics={})
 for split,G in [('train',tr),('hold',ho)]:
  c0=[];c1=[];g=[];top=[]
  for _,_,x,y in G:
   p=x[:,features]@w;c0.append(corr(x[:,0],y));c1.append(corr(p,y));g.append(float(y[np.argmax(p)]-y[np.argmax(x[:,0])]))
   top.append(float(y[np.argsort(p)[-len(y)//2:]].mean()-y[np.argsort(x[:,0])[-len(y)//2:]].mean()))
  out['metrics'][split]=dict(correlation_before=np.mean(c0),correlation_after=np.mean(c1),mean_top_gain=np.mean(g),mean_keep_half_gain=np.mean(top))
 print(json.dumps(out),flush=True);reports.append(out)
(D/'fit.json').write_text(json.dumps(reports,indent=2))

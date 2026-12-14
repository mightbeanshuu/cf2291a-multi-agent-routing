from pathlib import Path
import json,numpy as np
H=Path(__file__).resolve().parent;D=H.parents[1]/'results/c925-completions'
names=['pm','prefix_value','neg_cost','incoming','outgoing','marginal_sum','marginal_square','marginal_cube','marginal_abs','marginal_negative','urgency']
rr=json.loads((D/'report.json').read_text())
def groups(split,fam,band):
 rows=[x for x in rr if x['split']==split and (fam=='all' or x['case'].startswith(fam+'/'))]
 out=[]
 for case,d in sorted(set((x['case'],x['depth']) for x in rows)):
  if band!='all' and (d>=225)!=(band=='late'):continue
  a=[x for x in rows if (x['case'],x['depth'])==(case,d)]
  if len(a)==8:out.append((case,d,np.array([x['features'] for x in a]),np.array([x['label'] for x in a])))
 return out
corr=lambda a,b:float(np.corrcoef(a,b)[0,1]) if min(a.std(),b.std())>1e-14 else 0.
reports=[]
for family in ['all','sp11','lps12']:
 for band in ['all','early','late']:
  tr,ho=groups('train',family,band),groups('hold',family,band)
  if not tr:continue
  for feat in [[0,1,2,3,4],[0,1,2,3,4,5,6,7,10],[0,2]]:
   X=np.vstack([x[:,feat]-x[:,feat].mean(0) for _,_,x,y in tr]);y=np.concatenate([y-y.mean() for _,_,x,y in tr]);sd=X.std(0)+1e-15;Z=X/sd
   w=np.linalg.solve(Z.T@Z+len(y)*.05*np.eye(len(feat)),Z.T@y)/sd
   res=dict(family=family,band=band,features=[names[i] for i in feat],coefficients=w.tolist(),metrics={})
   for split,G in [('train',tr),('hold',ho)]:
    before=[];after=[];top=[];half=[]
    for _,_,x,y in G:
     pred=x[:,feat]@w;before.append(corr(x[:,0],y));after.append(corr(pred,y));top.append(float(y[np.argmax(pred)]-y[np.argmax(x[:,0])]))
     half.append(float(y[np.argsort(pred)[-4:]].mean()-y[np.argsort(x[:,0])[-4:]].mean()))
    res['metrics'][split]=dict(groups=len(G),correlation_before=float(np.mean(before)) if before else None,correlation_after=float(np.mean(after)) if after else None,top_gain=float(np.mean(top)) if top else None,keep_half_gain=float(np.mean(half)) if half else None)
   reports.append(res)
(D/'fit.json').write_text(json.dumps(reports,indent=2))
for x in reports:
 if len(x['features'])==5:print(json.dumps(x),flush=True)

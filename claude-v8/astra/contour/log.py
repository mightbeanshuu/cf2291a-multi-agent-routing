from pathlib import Path
import csv,statistics as st,sys,math,collections as co
C=Path('contour')
J=list(map(float,open('judge.txt').readlines()[1].split()[1:]))
def report(tag,base='sub',save=True):
 info=next(a for a in (C/'jobs.txt').read_text().splitlines() if a.startswith(tag+' ')).split()
 start,end=map(int,info[2].split('-'))
 R=co.defaultdict(dict)
 for t,b,i,r,x in csv.reader(open(C/'runs.csv')):
  if t!=tag:continue
  assert (int(i),int(r)) not in R[b]
  R[b][int(i),int(r)]=float(x)
 ids=list(range(1,26)) if info[4]=='all' else list(map(int,info[4].split(',')))
 reps=[r for r in range(end-start+1) if all((i,r) in R[b] for b in R for i in ids)]
 if not reps or base not in R:return
 M={i:st.mean(R[base][i,r] for r in reps) for i in ids}
 for b in sorted(R):
  if b==base:continue
  delta={(i,r):(R[b][i,r]-R[base][i,r])/M[i] for i in ids for r in reps}
  scores=[sum(delta[i,r]*J[i-1] for i in ids) for r in reps]
  fam=[]
  for name,g in zip(['dense','sparse','planted','cluster','path','small'],[[1,2,3,4,5,8,11,12,14,15,17,18,21,25],[10,23],[9,22],[6,19],[13],[7,16,20,24]]):
   xs=[100*x for (i,r),x in delta.items() if i in g]
   if xs:fam.append('%s %+.4f%%'%(name,st.mean(xs)))
  line='- %s %d–%d %d tests %s vs %s %+.4f SE %.4f %s'%(tag,start,start+len(reps)-1,len(ids),b,base,st.mean(scores),st.stdev(scores)/len(scores)**.5 if len(scores)>1 else float('nan'),' '.join(fam))
  print(line)
  if save and len(reps)==end-start+1 and line not in (C/'NOTES.md').read_text():
   with open(C/'NOTES.md','a') as f:print(line,file=f)
if __name__=='__main__':report(*sys.argv[1:])

from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
s=(ROOT/'experiments/codex-917/oracle.py').read_text()
s=s.replace("a=p.parse_args()", "p.add_argument('--arc-files',nargs='+');a=p.parse_args()")
s=s.replace(' if a.arc_k:\n  for i in range(z):', ''' if a.arc_files:
  for filename in a.arc_files:
   alt=[int(x)-1 for x in (ROOT/filename).read_text().split()]
   assert judge(d,text(alt))["valid"]
   for u,v in zip(alt,alt[1:]):
    if owner[u]!=owner[v]:allowed.add((owner[u],owner[v]))
  allowed.update((i,i+1) for i in range(z-1))
 if a.arc_k:
  for i in range(z):''')
s=s.replace('elif a.arc_k and (i,j) not in allowed:', 'elif (a.arc_k or a.arc_files) and (i,j) not in allowed:')
s=s.replace('begin=time.monotonic();status=solver.solve(model);', '''class Progress(cp_model.CpSolverSolutionCallback):
  def __init__(self):super().__init__();self.best_score=init['score'];self.count=0
  def on_solution_callback(self):
   self.count+=1
   seq=sorted(range(z),key=lambda i:self.value(ps[i]));route=[u for i in seq for u in blocks[i]]
   result=judge(d,text(route));assert result['valid'],result
   if result['score']>self.best_score+1e-9:
    self.best_score=result['score'];(dest/'live-best.out').write_text(text(route))
    print(dict(solution=self.count,wall=self.wall_time,score=result['score'],gain=result['score']-init['score']),flush=True)
 progress=Progress()
 print(dict(phase='solve',blocks=z,arcs=len(arcs),variables=len(model.proto.variables),seconds=a.seconds),flush=True)
 begin=time.monotonic();status=solver.solve(model,progress);''')
(HERE/'oracle_recombine.py').write_text(s)


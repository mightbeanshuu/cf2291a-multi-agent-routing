from pathlib import Path
import os,sys,json,subprocess,time,hashlib,resource,argparse
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser()
ap.add_argument('--tag',default='full-collision');ap.add_argument('--candidate',default='full-collision')
ap.add_argument('--weight',default='0.5');ap.add_argument('--clock',default='1.71');ap.add_argument('--seed',default='2291')
ap.add_argument('--candidate-clock',default=None)
ap.add_argument('--cases',nargs='+',default=['mirror7/t01','mirror7/t03','mirror7/t04','mirror7/t05','mirror7/t08','mirror7/t12','mirror7/t15','mirror7/t16','mirror7/t17','mirror7/t18','sparse5/t10','sparse5/t23'])
args=ap.parse_args();folder=ROOT/'results'/('c923-'+args.tag);folder.mkdir(exist_ok=True)
names=['full-base',args.candidate];rows=[]
(folder/'config.json').write_text(json.dumps(dict(vars(args),sources={n:hashlib.sha256((ROOT/'experiments/codex-923'/f'{n}.cpp').read_bytes()).hexdigest() for n in names}),indent=2))
for i,case in enumerate(args.cases):
    path=ROOT/'benchmarks'/f'{case}.in';tag=case.replace('/','-')
    for name in names[::(-1 if i%2 else 1)]:
        out=folder/f'{tag}-{name}.out';begin=time.perf_counter();before=resource.getrusage(resource.RUSAGE_CHILDREN)
        scale=args.candidate_clock if name==args.candidate and args.candidate_clock else args.clock
        p=subprocess.run([str(ROOT/'experiments/codex-923'/name)],input=path.read_bytes(),capture_output=True,env=dict(os.environ,ROUTE_SECONDS='4.75',ROUTE_CLOCK=scale,ROUTE_SEED=args.seed,DB_WEIGHT=args.weight),timeout=30)
        after=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=after.ru_utime+after.ru_stime-before.ru_utime-before.ru_stime
        out.write_bytes(p.stdout);out.with_suffix('.stderr').write_bytes(p.stderr);assert p.returncode==0,p.stderr
        row=dict(case=case,name=name,cpu=cpu,wall=time.perf_counter()-begin,**compare(path,out));assert row['valid'],row
        rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2));print(case,name,round(row['official_score'],6),round(cpu,3),flush=True)
pairs={c:{r['name']:r['official_score'] for r in rows if r['case']==c} for c in args.cases}
d=[p[names[1]]-p[names[0]] for p in pairs.values()]
summary=dict(gain=sum(d),wins=sum(x>1e-8 for x in d),ties=sum(abs(x)<=1e-8 for x in d),losses=sum(x< -1e-8 for x in d),valid=len(rows),max_cpu=max(r['cpu'] for r in rows),pairs=pairs)
(folder/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)

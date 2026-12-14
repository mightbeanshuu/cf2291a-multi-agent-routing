from pathlib import Path
import argparse,json,os,subprocess,sys,hashlib
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from official_check import compare
ap=argparse.ArgumentParser()
ap.add_argument('--names',nargs='+',default=['baseline','lazy'])
ap.add_argument('--tag',default='lazy')
ap.add_argument('--width',default='3000')
ap.add_argument('--band',default='96')
ap.add_argument('--repeat',type=int,default=1)
ap.add_argument('--cases',nargs='+',default=['mirror7/t01','mirror7/t03','mirror7/t05','mirror7/t15','sparse5/t10','sparse5/t23'])
args=ap.parse_args();folder=ROOT/'results'/('c921-'+args.tag);folder.mkdir(exist_ok=True)
rows=[];meta=dict(vars(args));meta['binaries']={n:hashlib.sha256((ROOT/'experiments/codex-921'/n).read_bytes()).hexdigest() for n in args.names}
(folder/'config.json').write_text(json.dumps(meta,indent=2))
for case in args.cases:
    path=ROOT/'benchmarks'/f'{case}.in'
    for rep in range(args.repeat):
        for name in args.names[::(-1 if rep%2 else 1)]:
            out=folder/f'{case.replace("/","-")}-{rep}-{name}.out'
            proc=subprocess.run([str(ROOT/'experiments/codex-921'/name)],input=path.read_bytes(),capture_output=True,
                env=dict(os.environ,DB_WIDTH=args.width,DB_BAND=args.band,DB_WEIGHT='1'),timeout=180)
            out.write_bytes(proc.stdout);out.with_suffix('.stderr').write_bytes(proc.stderr)
            assert proc.returncode==0,(case,name,proc.stderr)
            row=dict(case=case,repeat=rep,name=name,**compare(path,out),meta=json.loads(proc.stderr),output_sha256=hashlib.sha256(proc.stdout).hexdigest())
            assert row['valid'],row
            rows.append(row);(folder/'report.json').write_text(json.dumps(rows,indent=2))
            print(case,rep,name,round(row['official_score'],6),row['meta'],flush=True)
summary={}
for name in args.names[1:]:
    gain=0;speed=[];same=0;pairs=0
    for case in args.cases:
        for rep in range(args.repeat):
            a=next(r for r in rows if r['case']==case and r['repeat']==rep and r['name']==args.names[0])
            b=next(r for r in rows if r['case']==case and r['repeat']==rep and r['name']==name)
            gain+=b['official_score']-a['official_score'];speed.append(a['meta']['seconds']/b['meta']['seconds'])
            same+=a['output_sha256']==b['output_sha256'];pairs+=1
    import math
    summary[name]=dict(gain=gain,pairs=pairs,identical=same,speedup_geomean=math.exp(sum(map(math.log,speed))/len(speed)))
(folder/'summary.json').write_text(json.dumps(summary,indent=2));print(summary,flush=True)

from pathlib import Path
import subprocess,json,hashlib,sys
tag=sys.argv[1] if len(sys.argv)>1 else 'c920-fresh';seed_base=int(sys.argv[2]) if len(sys.argv)>2 else 9201200
ROOT=Path(__file__).resolve().parents[2];dest=ROOT/'benchmarks'/tag;dest.mkdir(exist_ok=True);manifest=[]
for test in [1,3,5,8,10,12,15,18,23,25]:
 src=ROOT/'benchmarks/mirror8'/f't{test:02}.in'
 if not src.exists():src=ROOT/'benchmarks/mirror7'/f't{test:02}.in'
 out=dest/f't{test:02}.in';seed=seed_base+test
 params=['.25' if test==8 else '1','.02' if test in [10,23] else '.10','.09' if test in [10,23] else '.50','.5' if test in [10,23] else '10']
 subprocess.run(['/opt/homebrew/bin/python3',str(ROOT/'claude-v8/gen_sr.py'),str(src),str(out),str(seed),*params],check=True)
 manifest.append(dict(source=str(src.relative_to(ROOT)),output=str(out.relative_to(ROOT)),seed=seed,parameters=params,sha256=hashlib.sha256(out.read_bytes()).hexdigest()))
(dest/'manifest.json').write_text(json.dumps(manifest,indent=2))

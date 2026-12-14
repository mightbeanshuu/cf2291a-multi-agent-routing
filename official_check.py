"""Run the unmodified official scorer and compare independent judge results."""
import json,subprocess,tempfile
from pathlib import Path
from local_judge import judge,read_instance
ROOT=Path(__file__).resolve().parent

def official(instance,output):
    proc=subprocess.run([str(ROOT/'bin/local_scorer'),str(instance),str(output)],capture_output=True,text=True,timeout=10)
    if proc.returncode not in (0,1):raise RuntimeError(proc.stderr or proc.stdout)
    fields=dict(line.split(': ',1) for line in proc.stdout.splitlines() if ': ' in line)
    return dict(valid=fields.get('valid')=='yes',score=float(fields['points']),raw=proc.stdout)

def compare(instance,output):
    expected=official(instance,output);actual=judge(read_instance(instance),Path(output).read_text())
    match=expected['valid']==actual['valid'] and abs(expected['score']-actual['score'])<1e-8
    if not match:raise AssertionError(dict(instance=str(instance),output=str(output),official=expected,independent=actual))
    return dict(valid=expected['valid'],official_score=expected['score'],score_difference=abs(expected['score']-actual['score']))

if __name__=='__main__':
    rows=[]
    for folder in ('full-v3','full-v2'):
        for out in sorted((ROOT/'results'/folder).glob('*.out')):
            inp=ROOT/(out.stem+'.in') if out.stem.startswith('sample-') else ROOT/'benchmarks'/(out.stem+'.in')
            rows.append(dict(case=out.stem,run=folder,**compare(inp,out)))
    with tempfile.TemporaryDirectory(dir=ROOT/'results') as td:
        out=Path(td)/'invalid.out'
        for text in ('2 1 3 3','2 1 3','2 1 3 4 5','+2 1 3 4','2.0 1 3 4','00000000002 1 3 4','2\u00a01 3 4','2 3 1 4','1 2 4 3','0002\t1\r\n3 4'):
            out.write_text(text);rows.append(dict(case=repr(text),run='lexical-and-constraints',**compare(ROOT/'sample-1.in',out)))
        out.write_text('1 2 3');rows.append(dict(case='over-budget',**compare(ROOT/'sample-2.in',out)))
    (ROOT/'results/official-crosscheck.json').write_text(json.dumps(rows,indent=2))
    print(json.dumps(dict(agreements=len(rows),max_score_difference=max(r['score_difference'] for r in rows))))

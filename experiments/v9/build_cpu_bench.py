"""Test-only builds: isolate CPU budget from unrelated background workloads.

Never submit these sources. Production source and its wall guard are unchanged.
"""
import hashlib,json,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
names=['solver-v8-reference','solver-v9-legal','solver-v9-groups2']
rows=[]
for name in names:
    path=ROOT/(name+'.cpp');raw=path.read_text()
    assert raw.count('wallCap=limit*1.4')==1
    transformed=raw.replace('wallCap=limit*1.4','wallCap=limit*20.')
    dest=ROOT/(name+'-cpu.cpp');dest.write_text('// TEST ONLY: extended wall guard for matched CPU budget.\n'+transformed)
    subprocess.run(['clang++','-std=c++17','-O3',str(dest),'-o',str(ROOT/'bin'/(name+'-cpu'))],check=True)
    rows.append(dict(production_source=path.name,sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
                     test_source=dest.name,test_sha256=hashlib.sha256(dest.read_bytes()).hexdigest()))
(ROOT/'experiments/v9/cpu-build-map.json').write_text(json.dumps(rows,indent=2)+'\n')

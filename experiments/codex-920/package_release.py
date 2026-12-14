"""Package only after exact-source validation, matched comparison and CPU audit."""
import json,hashlib,shutil
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
source=ROOT/'solver-c920b.cpp';body=source.read_bytes();sha=hashlib.sha256(body).hexdigest()
assert sha=='9d695701a3e9f88ce4a479f0c86f73b861b90ec89ba4fa72188d65cdddd7325c'
checks=json.loads((ROOT/'results/c920b-checks/verification.json').read_text())
comparison=json.loads((ROOT/'results/c920b-final/summary.json').read_text())
runtime=json.loads((ROOT/'results/solver-c920b-runtime/summary.json').read_text())
adjacency=json.loads((ROOT/'results/c920b-checks/adjacency-oracle.json').read_text());assert adjacency['passed']==36
assert checks['passed']==154 and comparison['valid']==comparison['runs'] and runtime['valid']==runtime['cases']
assert runtime['source_sha256']==sha and runtime['max_cpu']<5 and len(body)<=65535
assert checks['binaries']['VERIFY_EXE']['sha256']==runtime['binary_sha256']
release=ROOT/'releases/v14-c920';release.mkdir(exist_ok=True)
(release/'submission.cpp').write_bytes(body)
manifest=dict(name='v14-c920',target=920,official_score=None,source_sha256=sha,bytes=len(body),baseline=dict(version='v13f',official_score=904.986,submission_id=401671503,latest_diagnostic_score=905.117),checks=checks,paired_comparison=comparison,runtime=runtime,reports=['results/c920b-checks/verification.json','results/c920b-final/report.json','results/solver-c920b-runtime/report.json'],changes=['Precedence-feasible adjacency in lookahead','Four rounds of shared successor competition prices','Retain original first ordinary beam as portfolio member','Remove disabled old constructor and diagnostic memory allocation'])
manifest['adjacency_oracle']=adjacency;manifest['reports'].append('results/c920b-checks/adjacency-oracle.json')
(release/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
gain=comparison['gain']
readme=f'''# v14-c920 candidate

This is new source built from the 904.986-point v13f solver, not the old v12b
root file. 920 is the requested target; this source has no official score.

The beam now excludes precedence-impossible adjacent links. Its second ordinary
search uses iterative successor-competition prices; the first ordinary search
retains the prior ranking. Sparse cases use the prices directly. The 4.75-second
CPU allowance, budget fallback and exact final scoring remain.

Fresh paired result: {comparison['wins']} wins, {comparison['ties']} ties,
{comparison['losses']} losses in {comparison['runs']//2} pairs; aggregate
local difference {gain:+.6f}. This is a modest local result, not evidence of an
official 920 score. All {comparison['runs']} outputs passed both judges.

154 correctness checks passed, including 24 exhaustive small cases and ten
sanitizer cases. The C++ adjacency filter also matched exhaustive topological
orders on 36 independent DAGs. All {runtime['cases']} default-deadline sample, exact-budget,
budget-stress and numeric cases passed. Maximum measured child CPU time:
{runtime['max_cpu']:.6f} seconds; maximum local wall time:
{runtime['max_wall']:.6f} seconds. The timer retains the existing 1.4x wall guard.

Source: {len(body)} bytes. SHA-256: `{sha}`.
Complete evidence is linked by manifest.json. No contest submission was made.
'''
(release/'README.md').write_text(readme)
(ROOT/'solver.cpp').write_bytes(body);shutil.copyfile(ROOT/'bin/solver-c920b',ROOT/'bin/solver')
p=ROOT/'PROGRESS.md';old=p.read_text();header=f'''# Current checkpoint — v14-c920 prepared from the 905-point generation

New submission source: `releases/v14-c920/submission.cpp`; `solver.cpp` matches.
Official baseline: v13f **904.986**, with later diagnostic builds up to **905.117**.
**No 920 result is established.** Candidate SHA-256: `{sha}`.

Fresh comparison: {comparison['wins']} wins / {comparison['ties']} ties / {comparison['losses']} losses, local aggregate {gain:+.6f}; all {comparison['runs']} outputs valid. All 154 correctness checks and {runtime['cases']} default-deadline budget/numeric/sample cases passed. Maximum measured audit CPU {runtime['max_cpu']:.6f}s. This gain is small and does not establish an official improvement. Exact artifacts and caveats: `releases/v14-c920/manifest.json` and `README.md`; research: `experiments/codex-920/`.

---

''';p.write_text(header+old)
versions=ROOT/'VERSIONS.json';v=json.loads(versions.read_text());v=[x for x in v if x.get('name')!='v14-c920']
if not any(x.get('name')=='v13f' for x in v):v.append(dict(name='v13f',source='releases/v13f/submission.cpp',sha256=hashlib.sha256((ROOT/'releases/v13f/submission.cpp').read_bytes()).hexdigest(),status='official result recorded in local protocol',submission_id=401671503,displayed_score=904.986,protocol='results/official-v13f/protocol.txt'))
v.append(dict(name='v14-c920',source='releases/v14-c920/submission.cpp',sha256=sha,status='validated experimental candidate; official score unknown',displayed_score=None,manifest='releases/v14-c920/manifest.json'));versions.write_text(json.dumps(v,indent=2)+'\n')
print(json.dumps(manifest,indent=2))

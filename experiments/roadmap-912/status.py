"""Read verified score evidence; never infer an official score from local benchmarks."""
from pathlib import Path
import hashlib,json
ROOT=Path(__file__).resolve().parents[2]
evidence=ROOT/'results/T16-audit/official-submission.json'
record=json.loads(evidence.read_text())[0]
source=ROOT/'releases/T16-verified/submission.cpp'
assert hashlib.sha256(source.read_bytes()).hexdigest()=='129a9dd0868580eab4155af2ddb2034fda7e3b029e25052c3089381fac67c2b3'
assert record['id']==402094755 and record['passedTestCount']==25
assert record['timeConsumedMillis']<=5000
result={'baseline_official_score':record['points'],'submission_id':record['id'],'official_max_ms':record['timeConsumedMillis'],'passed_tests':record['passedTestCount'],'target':912,'gap':round(912-record['points'],3),'target_verified':record['points']>=912,'source':str(source.relative_to(ROOT)),'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'evidence':str(evidence.relative_to(ROOT))}
(ROOT/'experiments/roadmap-912/status.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result,indent=2))

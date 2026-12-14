"""Create an experimental successor from the immutable verified v12b."""
from pathlib import Path
import hashlib,json
ROOT=Path(__file__).resolve().parents[2]
baseline=ROOT/'releases/v12b-verified/submission.cpp'
s=baseline.read_text()
assert hashlib.sha256(baseline.read_bytes()).hexdigest()=='fdc2312d6a30a096748b6c08cc57632ced2892749b7bd4735a6a4d3f4d402195'
s='// Experimental coordinated four-link exchanges, based on verified v12b.\nstatic long long dbTrials=0,dbAccepted=0,dbBest=0;\n'+s
marker='  while(true){\n   if((trials++&511)==0)'
assert s.count(marker)==1
s=s.replace(marker,'''  const int dbPeriod=getenv("ROUTE_DB_PERIOD")?max(0,atoi(getenv("ROUTE_DB_PERIOD"))):32;
  const int dbLength=getenv("ROUTE_DB_LENGTH")?clamp(atoi(getenv("ROUTE_DB_LENGTH")),1,12):4;
  const int dbTop=getenv("ROUTE_DB_TOP")?clamp(atoi(getenv("ROUTE_DB_TOP")),1,16):4;
'''+marker)
marker='   if(RVQ&&n>=4&&int(rb(uint32_t(RVP)))<RVQ){'
assert s.count(marker)==1
s=s.replace(marker,(ROOT/'experiments/codex-916/exchange.inc').read_text()+marker)
marker=r'<<",\"or_trials\":"<<orTrials'
assert s.count(marker)==1
s=s.replace(marker,r'<<",\"db_trials\":"<<dbTrials<<",\"db_accepted\":"<<dbAccepted<<",\"db_best\":"<<dbBest'+marker)
(ROOT/'solver-c916-exchange.cpp').write_text(s)
(ROOT/'solver-c916-reference.cpp').write_bytes(baseline.read_bytes())
print('Created solver-c916-exchange.cpp')

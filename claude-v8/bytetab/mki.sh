#!/bin/bash
# mki.sh NAME : instruction-count phase profile build bin/NAME_in (PROF fields = G instructions per phase)
S=/private/tmp/claude-501/s/849706899537/scratchpad; N=$1
python3 - $S/bt_${N}_p.cpp $S/bt_${N}_i.cpp <<'PY'
import sys
s=open(sys.argv[1]).read()
a='static inline double pNow(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}'
assert s.count(a)==1
s=s.replace(a,'static inline double pNow(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return r.ri_instructions/1e9;}')
open(sys.argv[2],'w').write(s)
PY
g++ -O2 -std=c++20 -w -DFIXW=6000 $S/bt_${N}_i.cpp -o bin/${N}_in

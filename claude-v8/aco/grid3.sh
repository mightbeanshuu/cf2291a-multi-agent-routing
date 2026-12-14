#!/bin/bash
cd "$(dirname "$0")"
python3 run.py ab_k4p2t4 ACO_K=4 ACO_P=2 ACO_T=4
python3 run.py ab_k4p5t2wi1 ACO_K=4 ACO_P=5 ACO_T=2 ACO_WI=1
python3 run.py c_k4p5t2f6pf2 ACO_K=4 ACO_P=5 ACO_T=2 ACO_FIN=.6 ACO_PF=2

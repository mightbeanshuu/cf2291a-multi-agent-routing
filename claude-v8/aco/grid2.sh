#!/bin/bash
cd "$(dirname "$0")"
python3 run.py ab_k3p5t2 ACO_K=3 ACO_P=5 ACO_T=2
python3 run.py ab_k4p10t3 ACO_K=4 ACO_P=10 ACO_T=3
python3 run.py ab_k4p5t2wi0 ACO_K=4 ACO_P=5 ACO_T=2 ACO_WI=0
python3 run.py ab_k8p5t2 ACO_K=8 ACO_P=5 ACO_T=2
python3 run.py ab_k2p5t2 ACO_K=2 ACO_P=5 ACO_T=2
python3 run.py ab_k4p5t1r5 ACO_K=4 ACO_P=5 ACO_T=1 ACO_RHO=.5

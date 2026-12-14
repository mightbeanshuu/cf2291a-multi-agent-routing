#!/bin/bash
cd "$(dirname "$0")"
python3 run.py a_k4p5 ACO_K=4 ACO_P=5
python3 run.py a_k4p15 ACO_K=4 ACO_P=15
python3 run.py k4_plain ACO_K=4
python3 run.py b_k4t2 ACO_K=4 ACO_T=2
python3 run.py ab_k4p5t2 ACO_K=4 ACO_P=5 ACO_T=2
python3 run.py c_k4p5t2f4 ACO_K=4 ACO_P=5 ACO_T=2 ACO_FIN=.4
python3 run.py a_k6p5 ACO_K=6 ACO_P=5
python3 run.py a_k2p5 ACO_K=2 ACO_P=5

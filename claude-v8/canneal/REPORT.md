# canneal: compressed annealing polisher (13 Dec 2026, agent of session b9223c85) — DEAD
Source: Ohlmann & Thomas 2007 (lit/REPORT.md idea #2). canneal.cpp: Or-opt len 1-3 (guided top-8 + local shifts <=12), exact deltas (links, cost via
prefix sums, window + precedence-violation counts), budget hard, best feasible kept; start = champion k1clk seed 1 clock 2.55 on all 16 lp16 instances.
- Exact enumeration (mode=eject): of 0.2-0.6M Or-opt moves, only 1-30 improve even with windows/precedence IGNORED; for every improving infeasible move,
  0 improving feasible repairs on 16/16. => constraints are not what traps the champion (step-1 "89-100 % rejected by constraints" was resampling of those few moves).
- 20 s per instance: A (T 5->.3, lambda 1->200) mean +0.0031 % max +0.029 %; B (lambda ->5000, 10 restarts) +0.0035 %; C (warm T 40) +0.0031 %;
  D (cost weight 2.5x->1x) +0.0032 %. Plain 0.2 s feasible Or-opt descent gives the same (c06b +0.029 %, t15b +0.021 %; 14/16 exactly 0).
- Verdict: champion is (almost) a full-range Or-opt optimum even without constraints; relaxing feasibility adds nothing. Headroom needs structural moves.
Files: canneal/ LOG.md, res_*.txt, out/, run.sh, one.sh, mkchamp.sh, champ/.

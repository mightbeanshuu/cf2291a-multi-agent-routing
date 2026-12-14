# aco — Beam-ACO kill test (12 Dec 2026)

## Setup
- mkaco.py: frag/k1clk.cpp (c5 + ROUTE_CLOCK = champion) -> a1.cpp with env knobs; packaged with speed/r4/build_sc.py,
  `c++ -O2 -std=c++17 -w` -> bin/a1 (same pipeline as k1clk).
  * ACO_K rounds of the main beam (champion = 2 rounds: rd0 plain, rd1 auction/HG; rounds>=2 keep the rd1 config, steering on).
  * ACO_P pheromone link bonus: Wt[u][v] += P*alpha*tau(u,v) (P in S-points; also feeds the H-lookahead lists); final pick uses true values.
  * ACO_T Gumbel noise T*alpha on every candidate value before top-W/dedupe = sampling without replacement ~ exp(value/T).
  * tau: after each round tau*=(1-rho); += rho*WI on iteration-best links, += rho*(1-WI) on global-best links (MMAS-like, tau in [0,1]).
  * ACO_FIN: last round gets FIN of the beam budget, noise off, pheromone weight ACO_PF (variant c).
- run.py: paired runs vs frag/bin/k1clk, ROUTE_CLOCK 2.55, seeds 1,2, 2 procs; set = mirror7 t01 t14 t03 t17 t18 t10 +
  holdouts retune d01_1 m08_1 h19_1, fam g06_1 s10_1 c06_1. % = 100*(B/A-1) per pair.

## Results
### Grid 1 (24 pairs each; ctrl = a1 with ACO off vs k1clk = noise floor)
```
ctrl        ACO_K=0                  +0.035 se .035 (t18, m08_1 always identical: final answer comes from post-beam stage)
k4_plain    K4 (no pher, no noise)   -0.174 se .051   <- cost of splitting the budget into 4 narrower beams
a_k4p5      K4 P5                    -0.102 se .039   (pheromone recovers +0.07 of the split loss)
a_k4p15     K4 P15                   -0.102 se .054   (m7 -0.26, ho +0.05)
b_k4t2      K4 T2                    -0.075 se .050   (noise recovers +0.10)
ab_k4p5t2   K4 P5 T2                 -0.016 se .051   best combo, still <= 0
c_k4p5t2f4  K4 P5 T2 FIN.4           -0.093 se .044
a_k6p5      K6 P5                    -0.128 se .047
a_k2p5      K2 P5 (pher in rd1 only) -0.000 se .060
```
### Grid 2
```
ab_k3p5t2     K3 P5 T2           -0.132 se .056
ab_k4p10t3    K4 P10 T3          -0.118 se .068
ab_k4p5t2wi0  K4 P5 T2 WI0 (gb)  -0.013 se .057 (ho +0.047, m7 -0.074)
ab_k8p5t2     K8 P5 T2           -0.210 se .056
ab_k2p5t2     K2 P5 T2           -0.074 se .039
ab_k4p5t1r5   K4 P5 T1 rho.5     -0.084 se .055
```
Fixed-time curve (P5 T2, same total budget): K2 -0.07, K3 -0.13, K4 -0.02, K8 -0.21 -> no K helps; more iterations at fixed time hurt.

### Per-iteration curves (curve.py, seed 1; % of each round's beam vs round 0 / running best)
- Clock 2.55, K8 P5 T2: best improves in rounds 1-2 then FREEZES: later rounds reproduce the global best exactly (t14, t03, d01 identical
  from r2 on; t01 from r4; t17 +.557 at r1, +.561 at r7). Pheromone (rho .3, P5) locks the narrow beam onto the incumbent's links.
- Plain K8 (no pheromone/noise) rounds are more diverse (independent-ish beams, +-0.2..0.5 % spread), best keeps creeping up by luck.
- Clock 0.64 (4x time): same picture - ACO rounds lock in after r2-r3 (t01 +.072 flat from r1, d01 0.000 flat); plain K8 reaches higher bests on 4/6.
- Throughput: pheromone + Gumbel cost ~20-25 % width (w1273 vs w1640 on t01, w381 vs w489 on t10).
=> No learning beyond iteration 2-3; the pheromone acts as intensification toward the incumbent, which the wide deterministic beam already is.
### Grid 3 (last tries against lock-in)
```
ab_k4p2t4       K4 P2 T4 (weak pher, strong noise)   -0.114 se .054
ab_k4p5t2wi1    K4 P5 T2 WI1 (iteration-best only)   -0.081 se .065
c_k4p5t2f6pf2   K4 P5 T2 FIN.6 PF2 (variant c)       -0.027 se .046
```

## VERDICT: DEAD. 17 configurations, none positive beyond noise (best -0.013 +- .057; bar was >= +0.15 with se < half).
- Splitting the beam budget costs ~0.17 % (k4_plain); pheromone (+0.07) and Gumbel sampling (+0.10) claw most of that back
  together (-0.016) but never exceed the single wide deterministic beam.
- Pheromone learning saturates after 2-3 iterations (rounds re-produce the incumbent exactly), at both the judge budget and 4x budget.
- No release built (no variant passed). Outputs deleted; kept: mkaco.py, a1.cpp, bin/a1(+.sub.cpp), run.py, curve.py, res/, summary.txt.

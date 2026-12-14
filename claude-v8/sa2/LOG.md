# sa2 — fresh single-solution LS vs the v14K1 champion (12 Dec 2026)
Protocol: limit 4.75, elapsed x ROUTE_CLOCK=2.55 (=1.86 s CPU), tests mirror7 t01 t14 (dense) t03 t17 (windowed) t18 (prec) t10 (sparse), seeds 1 2.
Champion = ../frag/bin/k1clk (champ.sh -> champ.txt). run.py = paired runner (res.txt), outputs deleted after scoring.

## Champion reference (champ.txt)
t01 48.7945 48.7798 | t14 46.5290 46.5335 | t03 35.6927 35.6094 | t17 33.5255 33.6308 | t18 30.5772 30.5772 | t10 38.0203 37.7392

## 0. Baseline + polish check
lsxb (lsx.h, CM 1.3, PE .15, from EDF greedy) vs champion: t01 -0.98 t14 -1.14 t03 -1.66 t17 -0.87 t18 -1.63 t10 -3.12 (mean -1.57 %, 0/6 within .3).
POLISH (coordinator check): lsx started from the champion's own order (LS_INIT), +1.86 s CPU extra, T 2->.3: +0.000 %; T 4->.5: +0.001 %. DEAD (< +0.1 %).

## 1. Parallel tempering (pt.h = lsx heat-bath/guided/macro moves in K replicas, neighbour exchanges), seed 1
NOTE: zsh does not word-split `set -- $cfg`; early PT smoke + first lns probe used wrong args (T=0 / lns defaults). All later runs via bash scripts (go.sh).
pt4 (K4 T 3..8 fixed): mean -3.62 % (t10 -7.6). pt6 (K6 2.5..9): -3.41 %. ptc4 (K4 8..20 cooled x.35): -2.29 %. Single anneal lsxb -1.57 %.
Reason: at T<=8 heat-bath acceptance is ~0.4 %; replicas starting from greedy never equilibrate in 1/K of the budget; exchanges die above T~8
(energy gap between neighbours). PT DEAD.

## 2. Ruin & recreate (rr.h, SISR-style: strings around a seed and its top-K W partners; greedy exact-gap reinsertion with blinks; SA accept)
Window handling needed two rules (suffix r-slack, prefix l-deficit vs remaining insertions) -> 0 window rejections (was ~50 %, all l-side).
~350k ruin/recreate iterations per run (10 agents each). t01/t03 seed 1 (champ 48.79/35.65):
 T 4->.3 47.18/33.79 | T 10->1 47.42/34.34 | T 2->.1 47.12/33.79 | C5 L4 47.34/33.76 | C20 L10 47.17/33.87 | T 20->2 47.62/34.32 | T 40->3 C6 L5 47.66/34.31
Best -2.3 % / -3.6 % vs champion, worse than lsx (-1.0/-1.7). Standalone R&R DEAD.
Anatomy t01 seed 1: champion S/link 92.23 R/link .096 regret/B .0227; lsx 91.70 / .110 / .0214. The LS gap is LINKS (W/link 84.85 vs 83.27,
two thirds of it risk), not cost: the LS pays less regret and still has worse paths.

## 3. Full-scan guided or-3opt (lsr.h move F, LX_PF): pick u, v in u's top-8 W successors (Smith band 120); Gibbs (Gumbel heat-bath) over the
free cut point of every rotation that creates u->v (move block starting at v to after u with any end Rb, or block ending at u to before v,
or the split point of [b,a+1) when v precedes u); exact O(1) cost/link per candidate.
t01/t03 seed 1: base 48.34/35.11; PF .2 (scan 60) 48.13/34.96; PF .5 48.10/34.89; PF .2 scan 12 span 60 48.48/35.03.
Full 6x2 (lsrF = PF .2 FL 12 FD 60): t01 -0.66 t14 -1.22 t03 -1.64 t17 -1.09 t18 -1.82 t10 -2.25 (mean -1.45 %, 0/6) vs lsxb -1.57 %: noise.

## 4. Clock fairness: lsxb with ROUTE_CLOCK 1.41 (in-cache judge/local ratio from judgespeed K1; LS working set ~4 MB): mean -1.32 % (0/6).

## 5. Window-beam LNS from an LS order (diagnostic, ../lns, uncalibrated): t01 48.31 -> M64 1 pass 48.50, M128 1 pass 48.70, M128 W1000 4 passes
stride 32 48.66 (champ 48.79); t03 35.12 -> 35.29 / 35.45 / 35.56 (champ 35.65). => ~3/4 of the LS gap sits inside 64-128-position windows
(banded ATSP sub-problems the beam solves better than or-opt SA); LNS fixed point still ~-0.25 % below the champion.

## 6. Link locks (lsr.h LX_LOCK file + LX_LF fraction; locked links never cut; heat-bath segments snapped to chain ends)
Oracle melt (start = champion order, lock a random fraction of ITS links, normal T 15->6 schedule, return FINAL state):
 LF 0: -0.84 % mean (t01 -1.04 t14 -1.39 t03 -.47 t17 -1.23 t18 -.59 t10 -.33); LF .3: -0.30 %; LF .6: -0.01 %; LF .8: 0.
Link overlap: champion seed1 vs seed2 60 % (t01) / 73 % (t03); LS vs champion 38-43 %; LS vs LS ~35 %. Links common to 2 LS runs: 65 % are
champion links (LS-only links 31 %).
Backbone LS (drv3.cpp -> bin/bb): two LS runs (35 %/35 % of budget), lock their common links (85-134), third LS from the better one:
 t01/t03 48.30/35.03 (T 15->6), 48.36/34.87 (T 8->3), 48.25/34.91 (25/25 %); plain lsxb 48.34/35.11. DEAD.

## 7. Anatomy, seed 1 (champion vs lsrF): S/link, R/link, regret/B
t01 92.23 .096 .0227 | 91.60 .108 .0221     t14 91.78 .092 .0220 | 91.10 .100 .0239
t03 89.09 .096 .0156 | 87.81 .110 .0138     t17 90.81 .095 .0118 | 90.48 .103 .0135
t18 84.90 .138 .0089 | 84.17 .156 .0081     t10 88.24 .182 .0546 | 85.55 .194 .0452
LS loses on links everywhere (S -0.3..-2.7 per link AND R +.008..+.018 per link = 1-2 S-pts at lambda 77-122); its regret is equal or LOWER
on 4/6 tests. The gap is path quality (ATSP part), not cost.

## Verdict (kill rule): no from-scratch design within 0.3 % of the champion on any of the 6 tests (best mean -1.45 %). STOPPED. No release.

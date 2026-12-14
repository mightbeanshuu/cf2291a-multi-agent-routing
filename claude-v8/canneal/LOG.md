# canneal — compressed annealing (Ohlmann & Thomas 2007) polisher kill test (13 Dec 2026)

## Setup
- canneal.cpp: own SA on Or-opt segment moves (len 1-3), guided (top-8 succ/pred lists by w at start QG) 50 % + local
  (shift by 1..D=12) 50 %. Exact delta: 3 link changes (dG, dE), cost dC = pinA*OJ - pinJ*OA via prefix sums,
  window delta O(|A|+|J|), precedence delta = #edges A->J minus J->A (edge-count metric). Score in S units:
  d = QG*(log(QG+dG)-log QG - dC/B - 0.002 dE). Budget always HARD. Best FEASIBLE order kept; CPU time via clock().
- champ/: champion orders (k1clk, ROUTE_SEED=1, ROUTE_CLOCK=2.55), made by mkchamp.sh. lp16 seed-1 scores in champ/*.score.

## Step 1 diagnostic (mode=hard, fixed T, 4 s CPU, 4 instances, from champion seed 1)
Counts are PROPOSALS (guided moves resample the same few moves, so distinct moves are far fewer).
inst  T | props  | d>-T proposals | of those rejected for window/prec | feasible accepted | gain
t01a 1 | 14.3M | 563  | 100.0 % | 0   | 0
t01a 3 | 12.4M | 541  |  89.5 % | 115 | 0
t03a 1 | 11.3M | 5732 |  99.8 % | 26  | 0
t03a 3 |  9.6M | 5420 |  97.3 % | 291 | 0
s10a 1 | 11.4M | 282  | 100.0 % | 0   | 0
s10a 3 |  9.6M | 239  |  97.5 % | 12  | 0
c06a 1 | 11.4M | 6024 |  95.2 % | 340 | 0
c06a 3 |  9.6M | 6768 |  89.5 % | 1142| +0.0025 %
Delta histogram (t01a): almost all proposals are -100..-1000 S units; (-2,0] bucket EMPTY on t01a/s10a; feasible
improving proposals ~0. The share of near-improving proposals blocked by window/prec is 89-100 % (>> 5 %), i.e. the
diagnostic does NOT predict the idea is weak: the champion sits on a ridge where the only uphill Or-opt moves violate
1 prec edge or a few window units (e.g. t01a: move agent at pos 80 forward 40 = +10.3 S but breaks 1 edge).
Also: a feasible SA at T=1-3 is frozen (0-1142 accepts in 10M proposals): every feasible move costs > 2-10 S units.

## Step 2: compressed annealing, 20 s CPU/instance, all lp16, from champion seed 1 @2.55
### A_spec (literal brief: T 5->0.3, lambda 1->200 geometric, kp=3, 1 cycle, last 10 % feasible descent)
mean +0.0031 %, max +0.0291 % (c06b), +0.0209 % (t15b), 14/16 exactly 0. 40-55M proposals/instance, only 36-6308 accepts.
Problem seen: move deltas are mostly -100..-1000 S units (QG 38k-60k, one agent shifted = tens of S in cost), so T<=5 is a
penalised DESCENT; state ends infeasible on several instances (lambda 200 < cheapest repair) and gets 0 best updates.
### B (scale fix: lambda 1->5000, 10 restart cycles of ~1.8 s from best feasible, T 5->0.3)
mean +0.0035 %, max +0.0291 % (c06b); others: t15b +0.0209, s23b +0.0037, t17a +0.0019; 12/16 exactly 0. -> DEAD by criterion.

## Exact depth-2 check (mode=eject; deterministic, <1 s/instance): enumerate ALL Or-opt moves (len 1-3, every target)
from the champion; for each improving one that violates windows/prec, enumerate every repair Or-opt move of a segment
containing a violating agent (any target) and keep feasible pairs.
inst | Or-opt moves | improving (ignoring win/prec) | of which infeasible | repair pairs | feasible pairs | improving pairs
c06a 603458 27 27 191161 1182 0 | c06b 603458 17 15 79238 1276 0 | s10a 603458 1 1 16116 14 0 | s10b 603458 4 4 26862 453 0
s23a 603458 3 3 31785 36 0 | s23b 603458 3 3 43873 32 0 | t01a 224408 1 1 3272 290 0 | t01b 224408 1 1 3272 0 0
t03a 576848 30 30 367231 434 0 | t03b 576848 12 12 124304 210 0 | t14a 294848 2 2 5628 261 0 | t14b 294848 1 1 3752 126 0
t15a 538058 4 4 27896 144 0 | t15b 538058 4 2 7608 156 0 | t17a 407378 9 9 82367 154 0 | t17b 407378 11 11 123915 172 0
=> Even with windows+prec IGNORED the champion is (near) Or-opt-optimal: 1-30 improving moves out of 0.2-0.6M. The
   constraints are not what traps it. 0/16 instances have an improving infeasible-move + repair pair.
   (c06b and t15b do have 2 FEASIBLE improving Or-opt moves = the +0.029 % / +0.021 % that A/B found: the champion is not
   a strict full-range Or-opt optimum there, but the gain is tiny.)
   The step-1 "89-100 % blocked" share was inflated: guided sampling re-proposes the same 1-30 moves millions of times.

### C_warm (T 40->0.5, lambda 1->5000, 10 cycles): mean +0.0031 %, max +0.0291 % (c06b), t15b +0.0209, rest 0.
### D_costw (step 3: cost weight 2.5x->1x with T 5->0.3, constraints effectively hard lambda=1e5, 10 cycles):
mean +0.0032 %, max +0.0291 % (c06b), t15b +0.0209, t17a +0.0019, rest 0.
### Control: plain feasible first-improvement Or-opt descent, 0.2 s CPU: c06b +0.0291 %, t15b +0.0209 % -> the SAME
numbers. Every gain any annealing variant found is a plain Or-opt descent gain; annealing/infeasibility added nothing.

## VERDICT: DEAD (kill criterion: mean <= +0.05 % and no instance >= +0.15 %; best variant mean +0.0035 %, max +0.029 %).
No lp9 hold-out / realistic-budget run (only done if it survived). CPU used ~22 min total
(4 configs x 16 x 20 s = 1280 s + diagnostics/eject/champions ~70 s), 4 processes max.
Minor side note: c06b/t15b champions are not full-range Or-opt optima (2 feasible improving moves each, +0.02-0.03 %);
a 0.2 s full-range Or-opt pass after the champion is worth at most ~+0.003 % mean on lp16 -- noise level.

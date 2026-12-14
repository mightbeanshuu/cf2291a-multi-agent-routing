# EAX memetic GA kill test (claude-v8/eax)

Files: eax.cpp (solver), ref.sh (champion k1clk reference runner), inst/*nw.in (copies of the test instances with all windows set to [1,n]).

## 20:50 setup
- FINDING: the "dense unconstrained" tests are NOT unconstrained: M=0 but 20-23% of agents have windows (t01 63/275, width ~3-60).
- v0 GA (P=50 noisy-beam seeds W40 K16 sd5, 1-AB children, merge smallest-first, gap +-40 around composite Smith rank, Nagata replacement):
  t01 (windowed) 47.01 at clock 2.55: seeds 46.72, 85% of children invalid (window violations), even 86% of 3-node AB-cycles.
  Per pair only ~7 AB-cycles: f(u)=prevB(nextA(u)) behaves like a random permutation on the differing nodes -> ln(n) cycles, one giant.
- To test the engine separately from windows: inst/*nw.in. t01nw: GA 48.52 at 2.55 (seeds ~47.2), converged (distinct edges/n 8.7 -> 1.85) by gen 200.

## 21:10 references (k1clk, ROUTE_CLOCK 2.55, seeds 1/2) -> ref.txt
t01 48.78/48.75, t14 46.47/46.56, t02 43.94/43.96, t15 44.22/44.23, d01_1 48.60/48.62, d14_1 46.97/46.95
window-free copies: t01nw 49.18/49.27, t14nw 46.92/46.92, t02nw 44.32/44.30, t15nw 44.54/44.58, d01_1nw 48.87/48.91, d14_1nw ?/47.18

## 21:15 engine test on t01nw (no windows)
- own seeds (my beam W40 K16, sd5): GA 48.52 at clock 2.55 (champion 49.18, -1.3%); converged (edges/n 1.85, repl 0) by gen ~200.
- P=150 at 4x time: 48.81. P=300 at 16x time (30 s real): 48.99, plateau from gen ~400 (t=2.3 scaled of 4.75), repl 0/300 for 800 more gens,
  diversity NOT collapsed (2.49 distinct successors per node). Trace: out/trace_long.txt.
- Coverage: 246/276 champion edges already present in the initial population union; GA final uses 259/276 edges of that union.
  GA final vs champion: cost .604B vs .611B (GA cheaper), G 24959 vs 25383, E 28.5 vs 24.2 -> loses on links.
- Or-opt LS on seeds: seeds +0.2 but final not better (48.21, noise); LS on best children: 0 moves.
- Segment E-sets (contiguous pieces of the giant f-cycles closed by one new edge u1->nextA(ut)): more children, fewer gens, 48.38 (worse).
- Child loss decomposition (mean over valid children, linearised): AB link gain ~0, merge link -0.0003, COST -0.002..-0.007 early.
## 21:30 strong seeds (claude-v8/fb.h lookahead beam W32 D64 on S+N(0,sd)) -> the GA never beats its best seed
- fb.h W32 D64 HT.5 alone: 48.90 in 9 ms (my beam's K16 band was the seed weakness: W1000 K16 47.6).
- GA with fb seeds sd 3/6/10: 48.8952/48.8952/48.9258 (best seed = noiseless seed0 48.8952).
- With these seeds children lose -2.5..-3.3 % on average, almost all COST (-0.025..-0.032 linear), links -0.0015.
  By subtours: 0 subt: better 1.7%, cost -0.011; 1: -0.0136 (23 agents in subtour); 2: -0.022 (58); 3: -0.029 (74); 4+: -0.046 (124).
  Even AB-cycles of 2-3 nodes move long segments: f(u)=w=prevB(nextA(u)) is up to ~30 positions away in A.
- Span filter (only E-sets within 15/30 positions of A, plus segments): still 48.8952.

NOTE 21:55: the zsh test loops `env $cfg` only applied the FIRST variable of multi-variable configs (zsh does not word-split).
Affected and re-run under bash (cfg.sh): LSCH, SEG+NCH, SPAN tests. Batch numbers below were always run with bash (batch.sh/run.sh).

## 21:40 KILL TEST at judge budget (ROUTE_CLOCK 2.55, seeds 1/2; res_own.txt, res_fb.txt, res_fbseed0.txt)
| inst | champion k1clk | GA own seeds | GA fb.h seeds sd6 | fb.h seed0 alone |
|---|---|---|---|---|
| t01 | 48.78/48.75 | 47.01/47.00 | 48.35/48.35 | 48.35 |
| t14 | 46.47/46.56 | 44.32/44.37 | 45.79/45.79 | 45.79 |
| t02 | 43.94/43.96 | 42.12/42.33 | 43.36/43.36 | 43.36 |
| t15 | 44.22/44.23 | 41.66/41.63 | 43.42/43.43 | 43.42 |
| d01_1 | 48.60/48.62 | 47.13/46.90 | 48.00/48.00 | 47.94 |
| d14_1 | 46.97/46.95 | 45.12/44.98 | 46.54/46.54 | 46.54 |
| mean | 46.505 | 44.547 (-4.2%) | 45.909 (-1.28%) | |
| t01nw | 49.18/49.27 | 48.52/48.49 | 48.90/48.90 | 48.90 |
| t14nw | 46.92/46.92 | 45.96/45.86 | 46.45/46.45 | 46.42 |
| t02nw | 44.32/44.30 | 43.33/43.31 | 43.98/43.96 | 43.96 |
| t15nw | 44.54/44.58 | 42.96/42.77 | 44.09/44.10 | 44.07 |
| d01_1nw | 48.87/48.91 | 47.97/48.04 | 48.26/48.27 | 48.26 |
| d14_1nw | -/47.18 | 46.16/46.11 | 46.75/46.78 | 46.74 |
- 2x time (clock 1.275, P=80; res_own2x/res_fb2x): t01 own 47.07/46.99, fb 48.35/48.35; t14 own 44.49/44.59, fb 45.79/45.79. Far below 48.95/46.70.
- Corrected re-tests on t01nw @1x: LS seeds+children 48.52; SEG8 NCH30 48.23; SEG6+SPAN30 48.33; fb seeds + SEG/SPAN 48.91; fb + BLOCK3 48.91;
  Or-opt on EVERY child (LSALL=2): own 47.71 (16 gens only), fb 48.90; fb P100 @4x 48.91.

## Best-so-far vs time (t01nw, log-spaced, x = multiples of the judge budget; traces out/tr_*.txt, out/trace_long.txt)
| t | own P50 @1x | own P300 @16x | fb sd8 P150 @4x |
|---|---|---|---|
| 0.35 | 47.18 | - | - |
| 0.5 | 47.83 | - | - |
| 0.7 | 48.31 | - | - |
| 1 | 48.52 | - | - |
| 1.4 | | - | 48.895 |
| 2 | | 47.23 | 48.895 |
| 2.8 | | 47.88 | 48.911 |
| 4 | | 48.41 | 48.911 |
| 5.6 | | 48.95 | |
| 8 | | 48.99 | |
| 16 | | 48.99 (flat since ~6x) | |
Champion @1x: 49.18/49.27.

## VERDICT: KILL. Where it stalls
1. AB-cycles per pair stay at 4.5-7.7 for the whole run, whatever the diversity: f(u)=prevB(nextA(u)) is a fixed permutation
   that behaves like a random one on the differing nodes -> ~ln(#diff) cycles, one giant. Directed EAX has no choice in
   cycle formation, so there is no supply of small local E-sets (segments of the giant cycle closed by one new edge do not help).
2. Children lose on COST, not links: AB link gain ~0, merge link -0.0003..-0.0015, cost -0.011 (0 subtours) .. -0.046 (4+ subtours)
   per child (linearised, x100 = % score). Even 2-3-node AB-cycles move a segment up to ~30 positions (Smith inversions).
3. Improving-child fraction: own seeds 20% -> 0.3% in 250 gens; fb seeds 4% -> 0 by gen 25-75; replacement then stops (repl 0/P).
4. Diversity is NOT the stall cause: own P300 stalls with 2.49 distinct successors/node; fb seeds 4.8; windowed 8.6-9.8.
5. Subtours/child ~3 (2-node cycles always 1; >50-node cycles 5.5), avg subtour 23-124 agents; inserted as blocks -> big regret.
6. Windows (20-23% of agents even on the "dense" tests): 85% of children invalid (2-node 21%, 3-node 88%, >=4 nodes 97-100%).
7. With strong seeds the GA adds +0.00..+0.07% over its noiseless best seed (same as the earlier 6-cycle crossover probe).
Not tried: sparse t10/t23 (gate was a dense pass).

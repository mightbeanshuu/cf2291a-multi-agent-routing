# Independent review of the beam solver (agent review2) — report received 11 Dec ~20:50, saved by the main session
Base: claude-v8/v14k.cpp at its 19:59 state. Harnesses: bench.py (time-based, pooled), wtable.py (fixed width per round, R2_W), r2.cpp (dev copy with R2_* knobs).
Noise: identical configs differ by 0.08 on the tune sum within a run; 970.4-971.7 between sessions; fixed-width cells +-0.15 on the 26-test sum.

## Checked and correct
Regret accounting (exact, no overflow), computeD/Hall slack, windows+precedence (EDF respects precedence; dcrit>=0 always completable), dedupe (64-bit key),
incremental lookahead (identical to full recomputation at fixed width on a01/a05/t09/a18), linearisation (2nd-order error), budget-wall trigger (0 of 59 instances),
correlated-family split (FINSEC default right).

## Confirmed defects
B1 Candidate scan starves: `cons=cnt<D1||...` with `if(cnt>=D2&&found>0)break;` and D1==D2: nothing beyond D1 is ever found; cnt counts non-placeable agents too.
   Adversarial instances (inst/cons_*.in, gen_cons.py): v14k beam dies (-1/-1) or gives 1 child/state (32.5); with found<8: beam 38.1-38.8 (beam sum on 3 inst 32.5 -> 115.8).
   Official-like tests unaffected (nochild=0; children/state 5.7 on a12/a25 ... 118 on t10). Cost of KMIN=8: ~10 % round time on a12/a25.
B2 `if(timeUp())return {};` throws the whole round away: release-like mode lost 1 of 52 rounds in a normal tune run (a15 -0.26 %); controller mode 3 of ~1770.
B3 Round 1 costs 1.145x per state (1.07-1.24) but is sized from round-0 speed (planned at 0.97 of its slot); 6 of 26 tune tests ran past 4.30 s in release-like mode.
B6 One slow calibration sample cancels the beam (`if(Wm<=FBCAL&&rd==0)break;`): seen in 2 of 260 runs (a11 47.69 vs 47.9); emulated 10x stall: 18 of 30 runs without a wide
   round, tune 971.42 -> 967.64; with the fix 971.10.
B4 Polish stages accept with the annealer objective (LAMC=3): no effect (they accept nothing either way).  B5 Wasted time: sparse nearest-neighbour constructions run to 0.95 s
   (best 34.05 vs beam 37.4); path family beam fixed at 3.0 s; stages after the beam add only +0.061 on 971.3.

## Changes that help
C1 Path/clustered family (#6/#19): use the round-1 lookahead config from the start (auction + HG .6 + HM 4 + band 96), 4.2 s beam budget.
   Fixed width, 10 instances (clu1 x4, geo7 x4, mirror7 t06, t19): W=1500 386.41 -> 388.63 (+0.58 %, 10/10 up); W=3000 387.72 -> 389.38 (+0.43 %, 7/10).
   Time-based: 388.12 -> 389.19 (config) -> 389.58 (+4.2 s, constructions cut); standalone builds clu1+geo7 308.02 -> 309.18 and 308.17 -> 308.86; mirror7 t06+t19 80.43 -> 80.63.
C2 Sparse iid: cut constructions to 0.14 s (beam 3.3 -> 4.2 s): width slope +0.56 %/doubling => ~+0.19 % expected; time-based +0.42, +0.67, +0.15, -0.48 on ~297 (weak).
C3 Ordinary tests: in-side auction (prices on predecessors, round 2 only): fixed width +0.036 % (6/6 cells), time-based noise; hurts sparse and path -> gate to ordFam. +1.4 kB source.

## Flat or negative on ordinary tests
Width x config (26 tune tests): W 300/750/1500/3000/6000: cfg0 965.24/967.80/968.67/969.71/970.55, cfg1 966.68/967.91/969.67/970.80/971.28, per-instance max 967.08/968.85/969.91/971.03/971.59.
Single cfg1 round at 2W vs two rounds at W: 970.80 vs 969.91 (W=1500), 971.28 vs 971.03 (W=3000); time-based single cfg1 round 971.19 vs 971.02 (flat). R0F .25 flat and makes B6 likelier.
Five two-round portfolios (cfg1 twice, lookahead weight .4/.6, band 64/128, refresh 4): all within +-0.4 of current. Depth-dependent lookahead weight (+-.3): flat/negative.
Counting only placeable agents towards D: negative. "Every knob of the ordinary-family formulation is flat within 0.03 %."

## Recommended patch (mk_rec.py applies it -> v14k_rec.cpp = edits 1-5,7; v14k_rec6.cpp = + edit 6)
1 `#define FBKMIN 8`; `cons=cnt<D1||found<FBKMIN||(grow&&`; `if(cnt>=D2&&found>=FBKMIN)break;`
2 `static double fbKill=1e9;` `bool sprint=false;` `if(timeUp()){if(!fbClock||fbClock()>fbKill)return {};sprint=true;We=min(We,64);}`; `if(!sprint&&ctl&&k>=8`; after fbHard: `fbKill=limit-.06;`
3 `Wp*.85)` -> `Wp*(rd>0&&!spIid?.74:.85))`
4 path family: beam budget `min<double>(FBSECSP0,limit-elapsed()-.4)` for all non-ordinary; `fbAuction=ordFam?0.0:1.0;if(!ordFam&&!spIid){fbHG=FBHG10;fbHM=4;fbHB=FBHB10;}`
5 `#define NNW_FRAC .2` -> `.03`
6 optional in-side auction (`fbInAu=ordFam?.7:0`)
7 `if(Wm<=FBCAL&&rd==0&&!fbCtl)break;`; `max(200.0,Wp*1.4)` -> `max(200.0,Wp*3)`
For a v14i-based release (no controller): edits 1, 3, 4, 5 apply as written; 2 and 7 need v14k's We/controller.

## Standalone builds vs claude-v8/v14k (interleaved)
tune(26) 2 reps: 971.237 / rec 971.210 / rec6 971.459; 1 rep: 971.674 / 971.628 / 971.616.  mirror7(25) 2 reps: 917.583 / 917.571 / 918.022; 1 rep: 917.692 / 918.048 / 917.876.
sparse5(8) 2 reps: 297.378 / 297.510 / 297.559; 1 rep: 297.336 / 296.713 / 297.008.  path clu1+geo7(8) 2 reps: 308.020 / 309.178 / 308.883; 1 rep 308.167 / 308.862 / 308.919.
cons(3) beam sum: 32.50 / 115.77 / 115.78.  0 invalid outputs; solver clock never above 4.74 s.
Expected official effect: +0.2..0.3 from #6/#19, <= +0.1 sparse, +0.1..0.3 in-auction (uncertain); the rest is insurance against losing a round or the whole beam (matters for the 100 final tests).
Files: mk_rec.py, v14k_rec.cpp, v14k_rec6.cpp, r2.cpp, bench.py, wtable.py, gen_cons.py, inst/cons_*.in, results/*.jsonl.

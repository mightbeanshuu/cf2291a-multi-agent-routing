# asa: new search method vs champion (agent session 15 Dec)
Goal: beat review/champ at equal time (1.85 s local) on the 10 faithful copies (dense x4, #13 x2, sparse x2, clustered x2).
Runner: asa/ab.py (paired, copies x ROUTE_SECONDS values, NJ=2), log asa/results.txt.

## 0. Orientation (measured here)
- Champion routing: clustered (S[a][b]~S[b][a] corr > .3) -> hbLS annealer only; sparse -> sparse beam; #13 -> corr path; rest ordinary beam.
- Forced hbLS annealer instead of beam (cx3 RV_HB=1), 1.85 s: sparse -1.21 %, dense g15 -1.55 %, h13 -7.0 % -> SA far below beam outside clustered.
- Headroom of the champion itself with more time (1.85 / 4.7 / 10 s): gs10a 34.687/34.856/34.892, gs23a 33.678/34.071/33.987,
  gc06a 38.659/38.657/38.858, gc19a 39.296/39.377/39.465. Sparse run-to-run sd ~0.2 % at fixed 1.85 s.
- Smith regret of moving one agent d ranks (S-units, dense g15): d 10: 0.3, 20: 1.4, 50: 8.7, 100: 36 (sparse about half).
  => cost is a soft quadratic band; problem ~ banded ATSP.
- Sparse 1.85 s vs 10 s answers share only 243/449 links and differ everywhere after position ~96 (no localized difference -> window LNS unlikely to bridge).

## 1. Clustered SA (hbLS) experiments (copy asa.cpp = champ + env knobs in hbLS)
- hbLS score vs time (gc06a/gc19a, 4 seeds): 0.9 s 38.56/39.21, 1.85 s 38.61/39.21, 3.7 s 38.77/39.30, 7.4 s 38.74/39.32, 30 s 39.00, 60 s 39.00 (gc06a).
  => clustered SA plateau is +0.8 % above the 1.85 s level, but each doubling of time is only ~+0.1-0.2 %.
- Temperatures (T0,T1) 15/3, 10/3, 25/4, 15/1.5: -0.11..-0.58 % (4 gc copies x 3 times). Move-mix PG .15/.5, PM .5, DM 60, K 4 (8 clustered copies x 2): all within +-0.1 % (noise). hbLS is tuned.
- Start from the beam answer (ROUTE_NOLS beam, then hbLS): T0 15 = same as cold; T0 6/3 stuck at the beam level (-0.7 %). Start does not matter.
- NEW MOVE heat-bath 2-opt reversal (O(1) per candidate end: incremental internal cost both orders, window feasibility by running max(l+k)/min(r+k), precedence break), verified exact.
  Clustered S is symmetric-correlated (.67), so reversal was the natural missing move. A_RV .05/.1/.2, DR 80/160 on 8 copies: -0.01..+0.02 %; seeded 4 gc copies x 6 seeds: -0.065 % (se .066). DEAD.

## 2. Direction (mirrored instance) experiments
- Mirror transform (rev.py): reversed order is the same problem with O'=pin, pin'=O, S'=S^T, R'=R^T, edges reversed, windows mirrored, L0'/B' chosen so feasibility is identical and objective equal to ~1e-7.
- Champion on the mirror at 1.85 s, 10 main copies: ALL -0.048 % (se .07); per copy consistent signs: g15_.05 +0.2, g15_.08 -0.4, gt03a +0.17, gt17a -0.27, h13 +0.035 (5/6).
  17 more dense copies (lpd10 x10, dfit .12/.03, ga09/ga22): rev-fwd -0.24..+0.55 %, mean +0.064 %; lpd10 mean +0.16 %.
- Cause = END EFFECT: per-decile mean link value (S-.002(Q+G)R) is 5-10 units lower in the last decile the beam builds (t03b fwd 67.4 vs mean 75.8; rev's last-built decile = position 0 side also weak). Each direction puts its weak end on a different side.
- Predicting the better direction: 0.3 s probe agrees with the 1.85 s sign on ~9/17 copies (useless). Best-of(fwd 0.92 s, rev 0.92 s) vs fwd 1.85 s on 23 dense/#13 copies: -0.049 % (se .039). DEAD.
- Splice test (rev answer suffix kept from 0.5n/0.7n, prefix re-solved forward by the champion as a sub-instance with exact Q/G carry): = rev level (t17b +0.09, others -0.0..-0.1 vs rev). The weak end just moves to the junction; the end effect is intrinsic (fewer partners at a boundary), not fixable by meeting in the middle.

## 3. Boundary effect is intrinsic
- Per-decile link value: sparse champion answer last decile 60.9/58.3 vs mean 67; clustered SA (hbLS, no build order!) answers have weak FIRST and LAST deciles (61.4/63.9 and 63.2/64.2 vs ~70 in the middle).
  => fewer partners at both sequence ends; the beam adds a "built-last" penalty on top; meeting in the middle (splice) just moves it. Not exploitable.

## 4. Clustered SA move-selection
- Insertion start chosen as the worst-linked of BI random positions (A_BI): 4 gc copies x 5 seeds: BI 2 +0.046 % (se .07), BI 3 +0.074 % (se .07). Noise level.
- Prior fast annealer sa/sa.cpp (60 M moves in 1.8 s) on clustered: 38.33/38.99 at best T0 vs hbLS 38.6/39.2 -> heat bath wins.
- Constraint relaxation check: hbLS time gain 1.85 -> 7.4 s is +0.34 % with edges, +0.2 % without edges, +0.47 % without edges and windows -> constraints do not slow mixing; relaxation+repair not promising.

## 5. Sparse beam experiments (12 sparse copies: lp16 s10a/s23a, ms7e x4, sp2 gs x4, auc gs10b/gs23b; 3 time values each)
- Weak-link child filter (skip children with link < A_WT S-units unless among first 4 unplaced ranks): no width increase (beam time is in the candidate scan, fbFull/fbUpd, not in emission).
- Phase timers (asa_prof.cpp), sparse 1.45 s of beam: auction+fbFull 16 %, generation 54 %, selection 9 %, child build+fbUpd 21 %.
- Front-loaded width (A_FL x width for first A_FK*n levels, controller paused): 4 copies FL2/FK.3 +0.31 % looked good, 12 copies: FL2/.3 -0.24 %, FL.6/.15 -0.10 %, FL1.5/.5 -0.28 %, FL3/.2 -0.31 % (4 copies). DEAD.
- Cheaper calibration (A_CAL beam width 300 -> 120/60) and shorter tail (A_TAIL .2 -> .1/.05 s before limit), i.e. ~+25 % main-beam time:
  CAL120: +0.157 / -0.049 %; CAL60 +0.059 %; TAIL.1 +0.116 %; CAL120+TAIL.1: +0.157 / +0.140 / -0.093 % (3 replicates x 36 runs, mean +0.068 %, ~2 se) -> sparse run noise (sd ~0.3 %/run) dominates.

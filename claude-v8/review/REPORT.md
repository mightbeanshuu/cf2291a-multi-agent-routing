# Strict code review of rank2/champ_fmt.cpp (14 Dec 2026)
Files: review/champ.cpp (= champ_fmt), champ_dbg.cpp (phase timers, ROUTE_DBG=1), cx.cpp (env-gated patches), ab.py (paired A/B, insts x ROUTE_SECONDS), band.py, results.txt.

## Code-reading notes (in progress)
- Phase timing at 1.85 s (champ_dbg): setup ~0.02-0.12 s; calibration beam W=300 ends ~0.08-0.26 s; main beam ends ~1.47-1.58 s (fbSoft = .96 of remain, fbEnd = limit-.2); SA phase gets 0 s on all beam families (breaks at limit-min(3.2, .8*limit)); polish beam to limit-.12, DP window to limit-.035, insertion LS to limit. Tail = ~0.25 s = 13.5 % of the local budget (on the judge with limit 4.75 the same absolute margins are ~7 %).
- Tail improves the beam answer on some copies: a09_2 +0.035 %, a22_1 +0.027 %, t03b +0.018 %, t10_e1 +0.02 %, t14a +0.004 %, others 0.
- Dead states (computeD) = 0, no timeUp sprint/kill, no empty beam on 11 copies checked.
- Main beam runs with fbLam = 1.3 (cost weight 1.3/B), final in-beam selection uses linearised val - cost/B (NOT the exact log objective).
- Post-beam DP window and insertion LS accept by obj() with LAMC = 3 (ordinary) / 2 (sparse-new, path), i.e. a cost weight 2-3x the true one; only best-by-true-score is recorded, so this can only lose polish gains.
- Smith-rank skip of the final answers (band.py: #unplaced agents with lower Smith rank when each agent is placed): ordinary max 68-105 vs D2=128; sparse t10_e1 max 191, t23_e1 199 vs D2=200 (already scanned by rank2: 200 optimal).

## r1 (26 copies x 1.83/1.85/1.87, paired vs champ)
- A/A (cx no env vs champ): ALL +0.019 % se .019 -> noise floor. lpc8/c06a (hbLS path, untouched by any patch) moves +-0.5 % on its own.
- Exact log objective for the in-beam final selection (RV_EXACTSEL): ALL +0.022 % se .025 (= A/A). OK, no gap (linearisation error is ~1e-7).
- LAMC=1 for post-beam DP window + insertion LS (RV_LAM1): ALL +0.026 % se .019 (= A/A); ms7e +0.18 % se .08 (6 pairs) -> retest on sparse.

## r2 (25 copies x 3 budgets, paired vs cx2 = champ + env knobs off)
- Float key precision (RV_HBOFF: subtract cur[0]'s lookahead Hb so the float key is ~0.01 instead of ~0.6; ULP 6e-8 vs per-unit-S link 1.7e-5): ALL -0.004 % se .019. OK, float keys are adequate.
- Main-beam cost weight fbLam 1.3 -> 1.15: -0.017 % se .022; -> 1.45: -0.012 % se .016. OK (1.3 is flat-optimal).
- Tail shrink (FBSEC margins x0.5, fbSoft .96 -> .985: beam gets ~+0.12 s of 1.85): ALL -0.011 % se .025. OK: extra beam time worth nothing measurable; tail polish occasionally gains (+0.02-0.035 % on a09/a22/t03b) and the two cancel.
- Rebuild assignment steer (gARC) at the calibrated G instead of 0.92*100(n-1) (RV_ASG): -0.001 % se .018. OK.

## r3 family routing (forced paths, paired vs cx3 = default routing)
- Sparse copies (t10_e1, t23_e1, s10a, s23a): forced ordinary -0.45 % se .14; forced pathFam -0.41 % se .17; LAMC=1 polish -0.20 % se .12 (so r1's +0.18 % on ms7e was noise).
- Ordinary (t01a t15a t03a a01 a09_2 a22_1): forced sparse -0.085 % se .04; forced pathFam -0.034 % se .03; forced hbLS annealer -1.01 %.
- Corr (mirror9 t13, m13e t13s1a/s2a): corr path off -1.02 %; hbLS -4.5 %.
- Clustered (lpc8 c06a c19a c36a c39a): beam instead of hbLS -0.10 % se .12 (tie).
- Family census over all benchmark copies (cx3f, RV_FAM=1): official mirrors route as intended (#6/#19 hbLS, #10/#23 sparse, #13 corr with gStar in range, rest ordinary). Note: corrFam with gStar outside [15,90](n-1) skips the beam entirely (SA only) - happens only on synthetic rvar/risk-conflict copies, not on any official mirror.
=> routing OK.

## Item 4 scan (champ_dbg, 27 copies at 1.85 s): dead=0 on every main beam, no timeUp sprint, no kill, no empty beam, all outputs valid.

## r4 width cap (FBWMAX 12000 -> 20000) on small-n copies (n 275-390: t01a/b, a01, t14a/b, faith x10)
- +0.037 % se .014 (26/45 wins), faith +0.041 % se .018. Below the +0.05 % bar. Cap binds only where n is small (beam finishes ~0.1 s early on t01a/a01). Peak RSS 111-132 MB (vs 86-92 MB). On the judge (3.2-3.5x slower per state than local vs the 2.57x budget scaling) the cap binds even less, so the real gain is smaller. Matches rank2's WMAX 24000 +0.028 %. Not a gap.

## Code-level checks with no defect found
- Objective: Wt = S/(Q+Gest) - .002 R (R term exact, not scaled); Gest = calibration G (ordinary), damped fixed point (corr); cost = Smith-order Csm (L0 and pout*O included) + exact exchange regrets o[t]*aP - pin[t]*aO; prune reg <= B - cost exact (Csm is the optimal completion cost).
- Overflow: max cost ~1.3e14, regrets <= 2.5e11, all in long long; packed proposal id parent<<9|t fits (W*2^9 < 2^32); DP/sums int <= 1.1e6.
- Windows: hIC/hOC adjacency window test and asgnBuild window test derive correctly from l<=p<=r, l'<=p+1<=r'; precedence tightening via topo order; EDF mask/FM release mask consistent between the bit-scan and mask fbGen paths (band count = #unplaced with lower Smith rank in both).
- First/last position: first agent uses a zero link row; lookahead over-counts one in/out link uniformly per level (rank-neutral).
- Post-beam moves (polish beam, DP window, insertion, SA) check windows and precedence correctly; output validity re-checked (valid=true everywhere).
- Hash table: load <= 37 % even when selMul pushes W2e above 2W; 64-bit (set,last) key.

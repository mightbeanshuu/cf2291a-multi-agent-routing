# basin/ — do better solutions exist on faithful dense copies? (15 Dec 2026)

Setup: champion = claude-v8/clu6/t17 (T17 release build). Instances in inst/ (symlinks): allf f01 f02 f04 f05 f08 f11 f12 f14 f18 f21 f25,
mirror9 t01 t03 t15 (as mt01 mt03 mt15). Champion outputs in champ/ (ROUTE_SECONDS 1.85 and 30; 6 runs in parallel, so the
1.85 numbers are a bit pessimistic). Evaluator in lns.cpp verified against bin/local_scorer (47.89326114 = 47.8932611292 on f01).

## Champion levels (points)
- f01 @1.85 s: 47.7397322612
- f01 @30 s: 47.8932611292
- f02 @1.85 s: 43.2748361730
- f02 @30 s: 43.3374534105
- f04 @1.85 s: 32.6472613379
- f04 @30 s: 32.6031167033
- f05 @1.85 s: 30.9399483748
- f05 @30 s: 30.9874265209
- f08 @1.85 s: 40.6329666061
- f08 @30 s: 40.6373203602
- f11 @1.85 s: 47.0820718586
- f11 @30 s: 47.1373127974
- f12 @1.85 s: 31.3598119717
- f12 @30 s: 31.4171963978
- f14 @1.85 s: 45.5759022604
- f14 @30 s: 45.5735170677
- f18 @1.85 s: 31.2947468392
- f18 @30 s: 31.3184793155
- f21 @1.85 s: 41.0706209019
- f21 @30 s: 41.0746747433
- f25 @1.85 s: 31.0194691164
- f25 @30 s: 31.1282337346
- mt01 @1.85 s: 48.8098316796
- mt01 @30 s: 48.8503817855
- mt03 @1.85 s: 35.6763779131
- mt03 @30 s: 35.7502604776
- mt15 @1.85 s: 44.0217540853
- mt15 @30 s: 44.1094726452

## 1. Ruin-and-recreate LNS (lns.cpp)
Ruins: random k, contiguous block, related-by-link (top S[a][x]+S[x][a]), block+random, far-from-Smith-rank; k 5..60.
Recreate: greedy (random / Smith / narrow-window order) or regret-2, exact partial objective, exact window/precedence
feasibility tracking, optional blink noise. Optional or-opt descent after recreate (segments 1-4, +-60 positions, exact deltas).
- f01, from the 30 s champion, 60 s, plain greedy recreate: 179k iterations, 0 improvements. Mean recreate delta
  -0.0018 (random) .. -0.0072 (block) in f = log-points; best non-improving delta exactly 0 (re-creates the same order).
- f01, from the 1.85 s champion (47.740): LNS 60 s greedy accept -> 47.752; LNS+descent with SA (T 3e-4 -> 1e-6) -> 47.819.
  Still below the 30 s beam (47.893): LNS is a weaker optimiser than more beam time.
- Champion orders are or-opt local optima (descent from the 30 s answer: 0 moves; from 1.85 s: 1 move).
- A from-scratch EDF start + or-opt descent reaches only 43.11 on f11 (champion 47.08): the local tools are far below the beam.

## 2. Beam restarts with perturbed inputs (champion t17, ROUTE_SECONDS 30, evaluated on the TRUE instance)
Variants per instance: plain with ROUTE_SEED 7; B x0.96 / x1.04 (cost weight +-4 %); R x0.85 / x1.15; S + U[-2,2] (2 seeds);
S + U[-5,5]. 64 runs, 5 in parallel on a loaded machine (load 10+), so the times are noisy.
| inst | champ 1.85 | champ 30 | best of 8 perturbed | gain vs best champ | worst |
|---|---|---|---|---|---|
| f01 | 47.7397 | 47.8933 | 47.8974 (plain, seed 7) | +0.009 % | 47.7470 |
| f02 | 43.2748 | 43.3375 | 43.3795 (S+-2) | +0.097 % | 43.0962 |
| f11 | 47.0821 | 47.1373 | 47.0821 | -0.117 % | 47.0105 |
| f14 | 45.5759 | 45.5735 | 45.6214 (S+-2) | +0.100 % | 45.4580 |
| f21 | 41.0706 | 41.0747 | 41.0747 | 0 | 40.9632 |
| mt01 | 48.8098 | 48.8504 | 48.8504 | 0 | 48.6211 |
| mt03 | 35.6764 | 35.7503 | 35.7438 | -0.018 % | 35.6004 |
| mt15 | 44.0218 | 44.1095 | 44.1015 | -0.018 % | 43.9124 |
Best-of-8 beam restarts add 0 .. +0.10 %, nowhere near +0.55 %. Mild noise (S+-2) is as good as anything; S+-5 is always worst.
Structure (f02, cmp.py): equal-value answers share only 125-211 of 349 links with each other (36-60 %): the landscape has
many near-equal optima ("glassy"). The two better f02 answers have LOWER regret (cost/B .7016/.7006 vs .7039; regret over
unconstrained Smith .0213/.0204 vs .0236) with slightly lower S per link (90.25/90.14 vs 90.52) and the same R per link.

## 3. Multi-parent partition crossover (recomb.py)
Exact DP over states (k, prefix SET, last agent) built from all parents; parents may switch wherever their prefix sets
coincide (then cost, windows and precedence are exactly preserved); linearised objective, relinearised 3x.
- f02, 10 parents (2 champion + 8 perturbed, 43.10-43.38): child = best parent (43.37953). Pairs share 1-135 common
  prefix-set cut points, but no recombination beats the best parent. Partition crossover does not help.

## 4. Longer beam without the 4.5 s / width-12000 caps (big.cpp = clu6/v_unshort.cpp with FBSEC cap 4.5 -> BIGSEC and
FBWMAX0 12000 -> BIGW; width is calibrated to time as in the release). NOTE: ROUTE_SECONDS=30 on the release does NOT run
a longer beam (beam capped at 4.5 s and width 12000; the rest goes to local search), so "champ 30" is a 4.5 s beam.

Clean serial champion runs (no other load from me; champ/clean.txt): ROUTE_SECONDS 1.85 / judge emulation (4.75 s, CLOCK 2.55):
f01 47.8425 / 47.8739, f02 43.2452 / 43.3346, f14 45.4700 / 45.5778, mt15 44.0419 / 44.0960, f11 47.0821 / 47.1498,
f21 41.0747 / 41.0710, mt01 48.8481 / 48.8504, mt03 35.7265 / 35.7333.

Uncapped beam (BIGSEC = beam seconds, width calibrated to time, ~0.9 GB RSS):
| inst | judge-emu | beam 20 s | beam 80 s | best vs judge-emu |
|---|---|---|---|---|
| f01 | 47.8739 | 47.9682 | 47.9257 | +0.197 % |
| f02 | 43.3346 | 43.4358 | 43.4592 | +0.288 % |
| f14 | 45.5778 | 45.6251 | - | +0.104 % |
| mt15 | 44.0960 | 44.0766 | - | (30 s release 44.1095: +0.03 %) |
More beam time DOES find better orders (+0.1 .. +0.3 % over the judge-emulated run, +0.26 .. +0.49 % over clean 1.85 s),
but not monotonically (f01: 80 s < 20 s) -> the gain is part search depth, part luck in a glassy landscape.

Structure of the better orders (cmp.py, delta f split into log(Q+G) / cost / risk vs the judge-emulated order):
- f01 S20: +0.00197 = G -0.00348, cost -0.00224, risk +0.00769 (R/link .1114 vs .1255; S/link 90.70 vs 91.19)
- f02 S80: +0.00287 = G +0.00242, cost -0.00315, risk +0.00360 (S/link 90.20 vs 89.86, R/link .0922 vs .0974, more regret)
- f14 S20: +0.00104 = G -0.00122, cost +0.00361, risk -0.00136 (LESS regret .0197 vs .0233)
No common direction: the better answers are not "more Smith-like" or "more link-greedy"; they share only 113-151 of
274-349 links with the champion (40-45 %), with the same deviation profile (mean |pos - Smith rank| 16-20, p90 33-46).
They are different, slightly better combinatorial choices of the same kind, i.e. deeper search of the same space.

Convergence: on f01, f11, f21, mt01, mt03 the 20 s and 60 s (mt03: 60 s and 180 s) beams return the IDENTICAL order;
f02 80 s 43.4592 vs 180 s 43.4567. The beam family converges to a fixed point ~20-60 s of local CPU (~10-30x the judge run).
Perturbed long beams (S+-1/2 noise, B x0.98/1.02, R x0.95/1.05, 20-30 s) move the fixed point by -0.2..+0.15 %:
f14 best 45.6818 (S+-2), mt15 44.1853 (R x1.05), f01/f02/mt03 no better than the plain long beam.
LNS+descent (120 s, SA) on the long-beam answers f01 S20 and f02 S80: 0 improvements (they are LNS-optimal too).
Partition crossover over ALL answers (21-22 parents on f01/f14): child = best parent again.

## 5. Best found vs champion, all 14 copies (table.py, every order re-scored by bin/local_scorer)
| inst | n | judge-emu | clean 1.85 | best found | source | vs judge-emu | vs 1.85 |
|---|---|---|---|---|---|---|---|
| f01 | 275 | 47.8739 | 47.8425 | 47.9682 | bigout/f01_S20.out | +0.197 % | +0.263 % |
| f02 | 350 | 43.3346 | 43.2452 | 43.4592 | bigout/f02_S80.out | +0.287 % | +0.495 % |
| f04 | 300 | 32.6515 | 32.6473 | 32.7211 | bigout/f04_S60.out | +0.213 % | +0.226 % |
| f05 | 390 | 30.9633 | 30.9399 | 31.0650 | bigout/f05_S60.out | +0.329 % | +0.404 % |
| f08 | 270 | 40.6373 | 40.6330 | 40.6493 | bigout/f08_S20.out | +0.030 % | +0.040 % |
| f11 | 200 | 47.1498 | 47.0821 | 47.1587 | bigout/f11_S20.out | +0.019 % | +0.163 % |
| f12 | 390 | 31.4405 | 31.3598 | 31.5822 | bigout/f12_S60.out | +0.451 % | +0.709 % |
| f14 | 315 | 45.5778 | 45.4700 | 45.6818 | bigout/f14_S2_12_S20.out | +0.228 % | +0.466 % |
| f18 | 445 | 31.3534 | 31.2947 | 31.5032 | bigout/f18_S60.out | +0.478 % | +0.666 % |
| f21 | 290 | 41.0710 | 41.0747 | 41.0867 | bigout/f21_S60.out | +0.038 % | +0.029 % |
| f25 | 420 | 31.1972 | 31.0195 | 31.3709 | bigout/f25_R1.05_0_S60.out | +0.557 % | +1.133 % |
| mt01 | 275 | 48.8504 | 48.8481 | 48.8504 | champ/mt01_30.out | +0.000 % | +0.005 % |
| mt03 | 440 | 35.7333 | 35.7265 | 35.8597 | bigout/mt03_S60.out | +0.354 % | +0.373 % |
| mt15 | 425 | 44.0960 | 44.0419 | 44.1853 | bigout/mt15_R1.05_0_S30.out | +0.203 % | +0.326 % |
mean gain vs judge-emu +0.242 %, vs clean 1.85 +0.378 %

(f25 improved to 31.3709 by a 60 s beam on R x1.05 after the decomposition below was computed from the 31.3545 order.)

Where the gain comes from (delta f = log(Q+G) - C/B - .002E, best found minus judge-emulated champion):
| inst | dlog(Q+G) | d(-C/B) | d(-.002E) | total | E judge -> best |
|---|---|---|---|---|---|
| f01 | -0.00348 | -0.00224 | +0.00769 | +0.00197 | 34.4 -> 30.5 |
| f02 | +0.00242 | -0.00315 | +0.00360 | +0.00287 | 34.0 -> 32.2 |
| f04 | +0.00122 | +0.00026 | +0.00065 | +0.00213 | 39.0 -> 38.6 |
| f05 | -0.00436 | -0.00036 | +0.00800 | +0.00328 | 49.9 -> 45.9 |
| f08 | +0.00034 | -0.00013 | +0.00008 | +0.00030 | 14.3 -> 14.3 |
| f11 | -0.00319 | -0.00171 | +0.00509 | +0.00019 | 34.2 -> 31.6 |
| f12 | -0.00028 | -0.00014 | +0.00492 | +0.00450 | 41.5 -> 39.1 |
| f14 | -0.00249 | +0.00176 | +0.00301 | +0.00228 | 34.6 -> 33.1 |
| f18 | +0.00283 | -0.00123 | +0.00317 | +0.00477 | 47.6 -> 46.0 |
| f21 | +0.00144 | +0.00026 | -0.00131 | +0.00038 | 14.3 -> 15.0 |
| f25 | +0.00275 | -0.00000 | +0.00228 | +0.00503 | 42.4 -> 41.3 |
| mt01 | 0 | 0 | 0 | 0 | 30.0 -> 30.0 |
| mt03 | +0.00526 | +0.00006 | -0.00178 | +0.00353 | 40.3 -> 41.2 |
| mt15 | +0.00180 | -0.00262 | +0.00284 | +0.00202 | 30.5 -> 29.0 |
| sum | +0.00425 | -0.00926 | +0.03825 | +0.03324 | |

Risk weighting is NOT the lever: release beams (4.5 s) on R x1.15 / x0.85 copies are mixed (-0.14 .. +0.08 %) vs plain.
The lower risk of the better orders comes from search depth (more low-R, high-S links found at equal cost), not weights.

## Conclusion
(a) is TRUE in a weak form and FALSE in the strong form:
- Better orders exist on 12 of 14 faithful dense copies. Best found vs the judge-emulated champion (4.75 s, CLOCK 2.55):
  mean +0.24 % (max +0.56 % f25); vs a clean ROUTE_SECONDS=1.85 run: mean +0.38 % (f25 +1.13 %, f12 +0.71 %, f18 +0.67 %).
- Every one of them came from the SAME beam family given 10-40x more compute (uncapped width, 20-80 s), sometimes on
  slightly perturbed inputs. Nothing outside the family (ruin-and-recreate LNS, SA, or-opt descent, partition crossover
  over 10-22 parents, objective reweighting) beat the champion or the long-beam orders even once.
- So there is no separate "basin": the beam converges (identical orders at 20/60/180 s) to a fixed point that the judge-time
  run does not reach on large-n copies. The headroom is search depth inside the beam's own space.
Where the headroom is (vs judge-emu): n >= 390 (f05 f12 f18 f25 mt03 mt15) mean +0.40 %; tight budget (cost/B > .96:
f04 f05 f12 f18 f25) mean +0.41 %; n 275-350 with wide windows (f01 f02 f04 f14) +0.23 %; narrow-window or small copies
(f08 f21 avg window 82-95, f11 n 200, mt01) +0.00-0.04 % (already at the fixed point).
Structure of the better orders: same Smith deviation profile (mean |pos - Smith rank| 16-24, p90 33-55), same regret
(tight copies: same cost/B to 4 digits, budget-bound), only 40-50 % of links shared with the champion. Summed over
14 copies the gain splits into risk +0.038, log(Q+G) +0.004, cost -0.009 (f units): the deeper search mostly finds
lower-R links (E down 1.5-4 per instance) at about the same S and regret.
What a stronger 5 s solver must do: reach our converged-beam level within the judge budget, i.e. a beam 10-30x more
efficient per unit of time (or an equivalent search), with the payoff concentrated on n >= 390 and tight-budget tests.
On these copies that is worth ~+0.24 % per dense test vs judge-emu (~+0.38 % vs 1.85 s), i.e. roughly 40-70 % of the
leader's 0.55 %; the rest (if real) must come from other families (sparse #10/#23, clustered, #13, #9/#22) or from
hidden-test features our copies lack.

Files: lns.cpp (LNS + or-opt descent, evaluator), recomb.py (partition crossover), big.cpp (uncapped beam build of
clu6/v_unshort.cpp), runbig.sh / runbigp.sh / runpert.sh, perturb.py, cmp.py (structure), table.py; outputs in champ/,
pert/, bigout/, out/. Time used: ~1 h.

# conv_sp: converge the sparse family (#10/#23) at judge time — 17 Dec 2026 (agent run, saved by main session)

Goal: reach 8x-compute quality (+0.7 %) at equal time on the 12 sparse copies; target +0.3 %.
**Result: nothing wins.** Every arm is within noise or negative; no m7g patch. Dense check not run (no candidate).
Harness conv_sp/ab.py (copy of spx/ab.py), base = sp11/k1t.cpp, clang -O2, paired seeds, ROUTE_SECONDS=4.75 ROUTE_CLOCK=2.55, NJ=3, equal time.
Load 7-10 on 8 cores during later runs (other agent) -> all arms narrower (t10 W 4674 -> ~1890); pairing keeps comparisons fair, noise higher.
Raw lines: results.txt.

## Verdicts (mean % vs base, se over copies)
1. Second opinion on the rank band W..3W (key = val + ht*(H_child + ov(t) + sum inloss(y,t)); corrections to the last-aware credit):
   in-credit sum->max -0.007 (.091); remove in-credit -0.26 (.12); in x1.5 -0.008; in x2 -0.17 (.07); extra max credit -0.06;
   out-credit x0.5/x0/x1.5 -0.05/-0.17/-0.15. Flat optimum. DEAD.
2. Gumbel noise on the key at the cut, tau 5e-5/1.5e-4/4e-4: -0.12/-0.03/-0.22. DEAD.
3. Depth-scheduled lookahead weight ht*(1+a(k/n-.5)), a +0.6/-0.6/+1.2: -0.01/+0.02/-0.27. DEAD.
4. Reclaim non-beam time (sparse timeline: preprocess 4.6 %, assignment 1.8 %, W300 calibration 6.5 %, main beam 74 %, post-beam LS 13 % that gains nothing):
   calib W100 -0.007 (.082); beam end 4.45 reserve .25 -0.025 (.057); skip assignment on sparse -0.26 (.079) (steering matters);
   all three + beam end 4.6 -0.18 (.072) (hard stop too close -> width-64 sprint tail); GASR 0/.25/1.0 +0.05/+0.05/-0.07. DEAD.
5. Sparse regret-aware lists SPHG .6/SPHM 4: +0.05 (.089, 6 reps). Does not confirm old lps12 +0.155 %.
6. Back-loaded width profiles WPA .6/.4/(.7,WPP .6): +0.03/-0.03/+0.04 (se ~.07). DEAD.
7. Ghost re-beam in post-beam dead time (gn.cpp): +0.04 (.05); beam end 3.7 + noise +0.10 (.07); no noise +0.14 (.09) then -0.09 (.08) on 6-rep rerun. DEAD.
8. Reverse-instance beam as ghost source (rv.cpp; o/pin swapped, S/R transposed, windows mirrored, exact cost offset), 25 % of time:
   -0.084 (.047, 2/12); its own control (time spent, ghost unused) -0.142 -> ghost worth ~+0.06, does not pay. DEAD.

## Facts
- Child survival is flat across parents (bottom-decile parents ~0.45 surviving children, top decile ~3): the next link dominates the parent key.
- The 8x gain on t10 is almost all RISK (E 82.4 -> 77.6, ~+0.96 %), G slightly lower; on gs10a it is G (+285, risk +2.5).
  Sparse Q is tiny (236): a strong link ~2.3e-3, uniform R 0-2e-3 per link.
- 1x and 8x answers are separate optima: 45 % shared links, shared segments ~2 links, mean position shift ~40 -> local repair / ghosts can't bridge.
- +20 % beam time is within noise of zero (consistent with ~+0.36 %/doubling).
- Judge-loss reading may be biased: deep4 sparse mask / dfin were called judge losses vs the BANK (best of ~200 draws, ~+1 sd over one-shot).
  vs official medians (#10 36.909, #23 35.937): sS1 #10 36.920 (equal), #23 35.743 (-1 sd) -> inconclusive, not a confirmed loss.

## Files (conv_sp/)
ab.py, results.txt, base.cpp, cv.cpp/cv2.cpp (CVA/CVB/COA), gm.cpp (GMT), ht.cpp (HTA/HTC), tr.cpp/tr2.cpp (CALW/SECSP/RESS/NOASG),
surv.cpp (SURV=1), dbg.cpp (DBG=1), gn.cpp (GNF/GNN/GNR/GNE), rv.cpp (REVF/REVNOG).

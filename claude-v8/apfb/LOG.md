# apfb — AP steering with chain-implied inversion feedback (ChatGPT consult11 idea 2) kill test
Source: mk.py builds src.cpp from compact/c5.cpp (= v14K1 beam) + ROUTE_CLOCK scale + feedback in asgnBuild (env knobs, default off = c5).
Packaging: speed/r4/build_sc.py src.cpp bin/fb.cpp v14Fx -> bin/fb.cpp.pre.cpp compiled -O2 as bin/fb (same binary for A and B; B only sets env).
Feedback: after the root Hungarian, walk every AP chain from each agent up to APL=8 links (stop at the dummy / cycle close);
for each non-adjacent pair (u..w) with d=(O_u pin_w - O_w pin_u)/B > 0 add eta*d/k to every link of the k-link sub-path.
Rounds r=1..APFB: step eta*damp^(r-1), penalties only increase (dual feasibility kept), per-link cap APCAP S-pts;
links whose matched edge is no longer tight are unmatched and re-augmented from the old duals (warm start). gARC = reduced costs on penalised C.
Runs: pair.py (A base, B feedback, concurrent, ROUTE_CLOCK=2.55, limit 4.75), fam.py per family.

## First diagnostics (single runs, ROUTE_APDIAG)
- Hungarian n=275..390 takes 0.01-0.02 s clocked; 6 warm rounds add ~0.015-0.02 s clocked. Cost is not an issue.
- t01: AP has 8 subtours; 971 implied inverted pairs within 8-link windows, NONE > 5 S-pts; total 613 S-pts (mean 0.63).
  After 6 rounds (eta 1): 909 pairs, 469 S-pts; 131/274 links changed; base beam keeps 147/274 (54 %) of AP links, feedback beam keeps 126/274 (46 %) of its AP links.
- t05: 1138 pairs, 0 > 5 S-pts, 376 S-pts -> after 6 rounds 1109 / 392 S-pts (no reduction); 100/389 links changed; retention 131/389 base vs 114/389 feedback.

## Paired run 1: APFB=6, eta 1, damp .6, cap 50 S-pts (res/m7_e1.txt, res/h_e1.txt), seeds 1,2, ROUTE_CLOCK=2.55
mirror7 (19 non-clustered tests, 38 pairs): dense +0.024 % (se .020), windowed +0.003 % (.030), precedence -0.004 % (.009), sparse +0.479 % (.575; t10 +1.0 % both seeds, t23 -0.1 %), ALL +0.058 % (se .057), wins 16 / losses 18.
holdout (62 inst, 124 pairs): dense -0.026 % (se .019), windowed -0.001 % (.024), precedence +0.000 % (.021), sparse -0.036 % (.094), ALL -0.015 % (se .026), wins 48 / losses 61.
=> mirror t10 gain does not carry to the 8 s10 siblings (another single-instance basin, cf. v14a1 #10). Null.

## Diagnostics (res/diag_e1.txt; per instance, root AP of base vs after 6 feedback rounds)
Implied inverted non-adjacent pairs in 8-link AP chain windows: 515-1567 per instance, but cheap: max single d 0.6-7.5 S-pts (mostly 1.3-3.8),
pairs > 5 S-pts: 0 everywhere except t11 (8 -> 2) and t16 (9 -> 6); pairs > 1 S-pt: 0-271 (feedback cuts them 0-45 %); total 77-770 S-pts per instance.
The kappa displacement surrogate in the AP cost already keeps AP links Smith-local, so the premise (chains imply expensive inversions) does not hold.
Feedback changes 38-201 of the n AP links (more on dense, fewest on m=10n precedence t12/t25/m12).
AP-link retention in final orders: base 21-54 % (t12 33 %, t25 36 %, t01 54 %, t10 46 %); feedback AP links 18-47 %, lower than base on most instances
(t01 54->46 %, d01 53->41 %, s10 51->44 %, s23 48->41 %, t16 43->32 %); higher only on t04/t17/t21/t25/m12 (+1-2 %). The feedback AP agrees LESS with what the beam builds.

## Paired run 2: stronger feedback eta 3, cap 100 S-pts (res/h_e3.txt, res/m7_e3.txt)
holdout: dense -0.053 % (se .022), windowed -0.016 % (.023), precedence +0.000 % (.029), sparse -0.083 % (.073), ALL -0.038 % (se .022), wins 50 / losses 69.
mirror7: dense -0.071 % (.049), windowed -0.062 % (.060), precedence -0.040 % (.019), sparse -0.308 % (.093; the t10 "gain" of run 1 reverses), ALL -0.085 % (se .030), wins 11 / losses 25.
=> monotone: more feedback = worse. 

## VERDICT: DEAD. Holdout eta 1 -0.015 % (se .026), eta 3 -0.038 % (se .022); bar +0.1 % not approached. No release built.
Reason: the root AP (with the kappa displacement surrogate) already has no expensive chain-implied Smith inversions (max 7.5 S-pts, >5 S-pts only on t11/t16);
the feedback just reshuffles ~30-45 % of AP links among near-equal options, which the beam then follows less (retention drops), giving noise or a small loss.

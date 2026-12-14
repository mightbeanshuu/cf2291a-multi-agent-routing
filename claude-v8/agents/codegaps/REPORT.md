# Code gaps: statement vs v8g (codegaps agent, 10 Dec 2026)
Line numbers = claude-v8/v8g.cpp (+2 in releases/v8g-8.0/submission.cpp). No correctness bug found.

## Top 5
1. **Last-positive-submission rule**: only the LAST submission with score > 0 is system-tested on 100 final tests. All probes/diags scored > 0 → champion must be resubmitted LAST; verify in My Submissions.
2. **sparseGain gate likely fires on official #6/#19 too** (106-108; true on m06/m19 mirrors, meanS 22.7 vs rowmax ~90) → LAMC_SP=8 + window-NN on 4 official tests, unvalidated. v8g 886.348 < v8f-4.0 886.744.
3. **Only EDF construction runs on official tests** (71). NN (85-86) and assignment (161-162) starts gated on no-windows. EDF start over budget on 6/10 mirrors (t03 1.032B, t22 1.063B); a "Smith order + feasibility" greedy gives 0.90–0.98B, within 0.3% of the unconstrained bound.
4. **Window-blind move sampling** (272/277); with M>0 O(1) legality is off (232) → O(|i−j|) scans (280-281, 288) on 8/25 official tests. Exact fast check possible for any M: TL/TR + latest-pred / earliest-succ positions.
5. **Correctness clean**: windows/precedence/budget exact (tightening 66-68 implied); no overflow (max block-swap product 1.25e14); parsing, N=1, U=0, O=0, Cost==B handled. Only theoretical invalid path: never-found-budget fallback (468). True-score descent on v8g outputs gains ≈0 (+0.013% m06).

Statement: live page (10 Dec) = saved copy (8 Dec). The "recently changed" banner is client-side (localStorage diff), not a server change.

## A. Correctness
- A1 windows/precedence exact everywhere: EDF (70-74), insertion + TL/TR fast path (232-234, 277-282), swap (287-288), block exchange (256-258), beam (340-357), window DP (409-432), relocation descent (443-456). Run a LOCAL_CHECK build of v8g as insurance.
- A2 budget: exact long long; Cost==B accepted (scorer line 77).
- A3 overflow (n=500, O=5e4, prices 1e4, L0=2e5): total cost ≤1.25e14; insertion 2.5e11; block swap ob*pa 1.25e14; beam 1e12; tie-break 5e8; exact DP skips over-B states; int sums ≤1.1e6; B parsed via double exact (<2^53). All safe.
- A4 small inputs: N=1 DFS; U=0 at 78; obj uses log(max(1e-100,·)); N≤10 exact DFS; N 11–22 exact min-cost DP (~52 MB at 22).
- A5 parsing correct (d*=.1 ~1 ulp).
- A6 line 468 prints minP (over budget) if nothing feasible ever seen; n>22 not guaranteed but always valid in practice.
- A7 time: limit 4.45 CPU / 6.23 wall; Windows GetProcessTimes; official runs 3.5–4.2 s reported → ~0.8 s margin. Judge starvation hits wall cap (v7 #10 lost 9%) — points, not validity.

## B. Optimization gaps
- B1 gating on official (all windowed): NN never; assignment never; window-NN only sparseGain; fastLegal 17/25 (off on #5,8,12,18,21,25); exact DP/DFS never; beam all.
- B2 start cost/B (EDF / Smith-feasible greedy / LB): t01 .652/.635/.606; t03 1.032/.902/.870; t04 1.033/.980/.980; t05 1.028/.980/.980; t09 1.046/.955/.952; t12 .997/.980/.980; t17 1.016/.980/.980; t20 .995/.980/.980; t22 1.063/.955/.952; m06 .755/.728/.714. (Mirror windows planted around Smith-like order; official may differ.)
- B3 objective: obj uses LAMC by design, best by true score. Finishers use LAMC (cost ≈0). Window DP builds with weight 1 (414-422) but accepts with LAMC (432) — inconsistent. Pre-feasibility search is pure cost.
- B4 time: for found & n>22 SA stops at ~1.95 s (240,246) (~1.06 s on sparse after 0.89 s NN); beam ~2.4 s (322), which saturates per FINDINGS. Epoch restart every 0.8 s. Window-NN ignores precedence until the end (132-154). 1.4× wall cap.
- B5 nothing in statement ignored; 4 fresh-seed siblings per prelim test → family-specific gates risk over-fit.

## C. Prioritized fixes
1. Champion = last positive submission (process; critical).
2. Drop LAMC_SP (LAMC0 3.5–4 everywhere) or validate on m06/m19.
3. Window+precedence-aware sampling: j ∈ [max(l[a], maxPredPos+1), min(r[a], minSuccPos−1)]; TL/TR for any M; enable fast path with M>0. +0.1–0.5% on 71%-windowed and M>0 tests; medium risk, needs LOCAL_CHECK.
4. Smith-feasible greedy extra start (≤8 tries/position, pred filter, EDF fallback) — +0.1–0.3% tight tests (unproven); also covers A6.
5. Shift time beam→SA (finish reserve 1.2–1.5 s) or one anneal without resets — A/B ≥2 seeds.
6. CPU limit 4.45→4.6 (~+0.3 pts; one TLE ≈ −30 pts).
7. True-objective finishers + consistent window DP (~0).
8. Window-NN: skip candidates with unfinished preds (small).
9. LOCAL_CHECK v8g on mirrors + edge cases (n=1,2,11,22,23; all O=0; Cost==B).

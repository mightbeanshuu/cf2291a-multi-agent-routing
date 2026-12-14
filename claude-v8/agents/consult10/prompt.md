Round 10 — results of your round-9 suggestions (all measured: paired local runs on mirrors of the official families + official submissions). Everything below FAILED. Please do not re-suggest these; I need genuinely different directions.

MEASURED FAILURES:
1. Forced-inversion precharge (cost-horizon cliff): we confirmed the beam DID charge forced inversions (DAG transitive closure + window-forced pairs r_x < l_y) at placement time. Fix = precharge them in the base cost and subtract from per-placement regret. Result: +0.018 % mean over 24 paired runs (precedence + windowed families), most tests bit-identical. DEAD.
2. Sliding-window beam LNS on top of the final beam (window M = 32/64/96/128/200 positions, width 2k-20k, exact boundary links, exact cost offset, windows + precedence): +0.00-0.11 %. DEAD.
3. Reverse / bidirectional beam (reversed instance: O<->pin swap, S/R transposed, DAG and windows flipped): official 907.03 vs 907.09 baseline. DEAD.
4. Wider/diverse beam: width is limited by per-state lookahead memory; sparse-expansion at equal time -0.95 pts; per-last-node cap = noise; beam states are already 97-98 % distinct sets; Zobrist (set,last) dedup already in place.
5. Lookahead masking: DAG-transitive and window-infeasible adjacencies are already masked; edge-gap cost term already in the lookahead.
6. Pure potential shaping with Hungarian duals (w_ab += k(u_a + v_b), k = .25/.5/1): official 905.9-907.1 (baseline 907.1). DEAD.
7. Gemini round-8 local search (adjacent block swap / block exchange / reversal / single-node moves with exact deltas), as a 1 s polisher: +0.002 %; standalone from a short beam start: -1.1 % (mirror), -2.9 % (sparse). DEAD.
8. Budget shadow price: Cost/B never binds on any test. Small n (n=25) is already solved exactly by the beam.
9. Compiler: #pragma O3 + target(avx2) = compile error on judge; more compute only gives +0.1-0.15 % anyway.
10. Official knob variants of the champion (lookahead weights, steering mask, candidate K, caps): 906.3-907.3, all within noise (judge SD ~0.4).

WHAT WORKS: only the clustered-symmetric family (#6, #19) improved: skipping the beam there and running a heat-bath segment-insertion annealer (T 15->6, scan +-120) gave +0.6 % on those 2 tests. Champion now 907.86 (3-run mean 907.61). Leaders 913-914.6.

Per-test official points (champion): 1:47.96 2:43.72 3:35.10 4:32.91 5:29.98 6:38.15 7:32.12 8:39.79 9:29.31 10:36.76 11:46.72 12:27.51 13:25.29 14:46.76 15:44.28 16:36.13 17:33.19 18:30.07 19:40.21 20:29.28 21:41.24 22:29.81 23:35.97 24:47.79 25:27.84.

QUESTION: Since the beam beats every local search except on symmetric-S tests, and local search WINS on symmetric-S tests: what structural property of the symmetric/clustered instances makes LS win there, and is there a transform that gives the other families that property (e.g. symmetrizing S for a relaxed problem, solving a TSP-like relaxation on S+S^T then orienting, or a different neighbourhood that is exact for asymmetric S)? Also: what would a top competitor most likely do that is NOT a prefix beam and NOT generic LS — e.g. Or-opt with exact cost via prefix sums plus 3-opt "segment insertion with reversal" done in Smith-rank space, a TSP solver (LKH-style) on a cost-augmented asymmetric matrix, or something else? Give your top 3 with the exact algorithm (pseudocode with the exact delta formulas for the Smith inversion cost under a segment move), and the cheapest local experiment to kill each.

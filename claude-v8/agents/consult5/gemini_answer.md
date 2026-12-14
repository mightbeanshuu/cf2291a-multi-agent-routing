# Gemini round 5 answer — 11 Dec ~21:35 (transcribed; formulas garbled by page-text extraction are restated in words)
Prompt: claude-v8/agents/consult5/prompt.md  (NOTE: the prompt wrongly described the sparse tests as "planted path + decoys"; correction sent afterwards)

## Verdict
- P(gain >= +2 points): 60 % "if you pivot off the beam into a dedicated sparse/clustered solver + candidate-guided single-solution search"; 10 % if we keep tuning the beam.
- P(gain >= +5 points): 20 %. (It adds "an expert needed ~260 iterations to push SA from 893 to 911" — source not given, unverified.)
- "Stop all prefix-beam tuning immediately." One strict 4-6 h timebox on the three actions with <1 h kill gates; if action 1 does not gain +2.5 % on local sparse/clustered
  replicas and action 2 does not pass 900 locally on dense, stop and lock in the lowest-variance build.
- Room after subtracting the 0.5 % looseness of the calibrated bound: sparse +3.0, clustered +3.4, windowed +2.2, dense +1.6 = ~10 pts vs the leaders' +8.3;
  more than half sits on the 4 sparse/clustered tests.

## Q1 hypotheses for the 912-914 plateau (its probabilities; not exclusive)
1. Candidate-list (2-edge-guided) SA with soft window/DAG penalties and per-instance temperature scaling — 65 %. Blind 3-opt creates 3 elite edges with prob ~1e-6, so a
   blind SA freezes before the useful temperature; guiding 1-2 cuts by regret-adjusted out/in candidate lists raises low-T acceptance 100-1000x, in 3-5 MB.
   Kill test: on the 200-line SA log accepted moves per temperature decade; swap only the proposer to 2-edge-guided AB->BA + candidate 1-insert + soft penalties;
   must lift dense from ~893-level to >= 903-level and beat the beam on sparse; kill if dense stays < 898-level.
2. Variable-depth sequential k-opt (ATSP-LKH) / cyclic ejection chains in ILS — 45 %. Kill test: candidate-guided sequential 3/4/5-opt + 3/4-way cyclic node ejection on beam
   orders; need +0.2 % dense/windowed or +1 % sparse; kill if zero moves.
3. Dedicated sparse/clustered handling or replica mismatch — 40 %.
4. Ruin-and-recreate over intact chains with exact fragment DP (cut 8-10 bad edges, Held-Karp over <= 10 fragments, exact super-node cost O(F_m) P(F_q)) — 25 %.
   Kill test: 500 iterations of 9-fragment exact DP (4 worst + 5 random edges in a 150-rank span) on beam orders; need +0.5 % clustered/sparse or +0.15 % dense.

## Q2 non-beam, non-SA formulation for dense
"There is no exact/LP/flow relaxation that wins in 5 s." Only candidate: ATSP Lin-Kernighan adapted to the bilinear regret inside ILS: single permutation, prefix sums,
out_cand[u][24] sorted by w(u,v) - meet_regret; sequential alternating k-opt, k in [3,6], breadth 2-3, |pos gap| <= 80, cumulative edge gain > 0; the m broken edges cut the
order into m+1 intact fragments = super-nodes (O_r, P_r from prefix sums), exact cost delta in O(m^2), exact window check by per-fragment min/max slack; don't-look bits;
double-bridge kicks. Remaining dense headroom "likely +0.5..0.8 %". Caveat: cost is non-additive across edge steps, so edge-gain pruning can miss moves.

## Q3 sparse algorithm
1. Strong graph: all valid pairs with S >= 50, no rank cutoff; lists sorted by a*S - 0.002 R - 0.5*meet_regret.
2. Init: LAP on (n+1)x(n+1) with a dummy node, cost -w + gamma*meet_regret on strong edges, 1e6 otherwise -> one open path + cycles; merge components by the best
   all-strong 2-edge exchange; fallback: break the smallest cycle and insert the chain by aggregate Smith ratio. gamma in {.25,.55,.9,1.35}.
3. Sparse-graph-guided SA, 4 restarts x 1.1 s: T from 0.6 sigma to 0.002 sigma, regret multiplier ramped 0.5 -> 1 in the first 25 %, soft penalties ramped.
   Moves: 25 % start at a weak link, 55 % random u with w from good_out[u], 20 % strong-edge 3-way node rotation. AB->BA block exchange forcing edge (u,w) AND a second
   strong edge (second cut picked from good_in/good_out hits inside the range; 20 % random cut for ergodicity). O(1) delta: 3 matrix reads + 4 prefix sums.
   Final 50 ms: exhaustive sweep over all (u, w in good_out[u], second cut) + 3-way node cycles.
   Same code on clustered tests (|good_out| ~ 40).

## Q4 replica check — "Yes, specifically on clustered and sparse" (local +0.4-0.6 % vs official +0.13/-0.015 "proves a structural discrepancy")
Scalars to measure: (1) mean(R | S>=80) - mean(R | S<50) on sparse/clustered; (2) mean |rank(a)-rank(b)| / n over strong pairs and reciprocity P(S[b][a]>=50 | S[a][b]>=50);
(3) P90/P10 of o*pin on dense/windowed (heavy tails -> light agents jump > 128 ranks); (4) sd of row means of strong S and corr(S[a][b], S[b][a]) on dense.
(Already measured earlier: (1) R independent of S on sparse; reciprocity/transitivity on clustered = probe10; (3) probes 37-40; S symmetry ~0 on dense = probe10.)

## Top 3
1. Build and route the Q3 sparse/clustered solver: +1.5..3.5 pts; gate: +2.0 % over the 4.7 s beam on local sparse/clustered replicas within 1.5 h.
2. Q1 #1 kill test (2-edge-guided AB->BA + candidate 1-insert + 3-way node cycles + soft penalties on the 200-line SA): +0.5..3.0 pts, high variance; gate: dense >= 900-level in 1 h.
3. Q4 probes: +0.3..1.5 pts (information).
## Stop
All beam parameter tuning; all post-optimisation of beam outputs with blind moves or window/subset DP; the 7 solved or near-solved tests (< 0.4 points left there).

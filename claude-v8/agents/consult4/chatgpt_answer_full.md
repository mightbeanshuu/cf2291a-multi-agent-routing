# ChatGPT (GPT-6.2) round 4 — full answer, transcribed 11 Dec 20:27 from the conversation (formulas rewritten in plain text)
Note: it was given regret/B "0.005-0.012" for dense tests; the true value on a15 is 0.0215, so its "search radius too small" reasoning is partly based on a wrong number.

## A. What plateau solvers probably do differently (its ranking)
1 remaining-value heuristic misprices ordering flexibility (very high) · 2 construction too conservative about spending regret (high) ·
3 truncated candidate lists distort ranking (high) · 4 windowed tests need constraint-aware future adjacency estimates (medium-high) ·
5 sparse tests need a different construction (medium-high) · 6 first-128-unplaced restriction (medium, high on sparse) ·
7 wrong tangent multiplier / risk scaling (low) · 8 insufficient width or post-optimisation (very low).

A1. Objective check: F = log(Q+G) - C/B - 0.002E exactly; only approximation is the tangent at H0 = Q+G_est (5 % error in H0 = 5 % mis-weighting of synergy).
    Diagnostic: grid of regret multipliers 0.25..1.5 at reduced width, record G, E, regret/B, exact score, displacement, jump; look at the SHAPE of the frontier
    (if lowering the multiplier barely changes displacement, candidate generation/lookahead is the restriction, not the multiplier).
A2. Main suspect — heuristic values edges without the cost of realising them. Adjacency-implied regret: for Smith ranks a<b every x with a<x<b must go before a
    (inversion w(a,x)) or after b (inversion w(x,b)), so J(a,b) = sum_{a<x<b} min(w(a,x), w(x,b)); for a backward edge add w(b,a).
    O(n^3) precompute (~30M terms at n=450). Build lookahead lists with V'(a,b) = V(a,b) - theta*J(a,b)/B, theta in {0.125, 0.25, 0.5}; accumulated objective unchanged.
    Cannot be summed to a rigorous bound (double counting, part already paid by the prefix); optionally count only currently unplaced intermediates.
    Cheap test: sample 100 beam states at depth n/4, n/2, 3n/4, complete each with a moderate beam, compare correlation of g+H vs the cost-aware estimate with the completed score.
A3. 12-entry lists vs D=128: P(all 12 gone) = f^12 under independence (50 % placed .024 %, 80 % 6.9 %, 90 % 28 %); worse near the frontier.
    Measure Delta(s) = H_full(s) - H_12(s) over states of one layer; its VARIATION vs the beam cut-off spread is what matters. Fix: full sorted lists, on-demand extension
    with monotone pointers (2 n^2 uint16 = 810 KB), lazily for children that might survive.
A4. Is the first-128 restriction binding: jump index j_t = number of lower-rank agents still unplaced when p_t is chosen (Fenwick). p99 < 40: not binding; 80-120: investigate.
    Extra experiment: add the best 8-16 feasible successors of the last agent outside the window.
A5. Risk: gamma = 0.002*H0 ~ 116; W = S - 116 R; mean risk -0.01 = +0.85 % score. Audit that immediate gain, candidate-list ordering and prices all use the same multiplier.

## B. Optimal Smith-rank search radius (mean-field)
Edge loss X = 100 - S + gamma R; P(X<=x) = p x^2/(100 gamma); E[min of k] = A/sqrt(k), A = 5 sqrt(pi gamma / p) (p=.5, gamma=116: A=135; k=64 -> 16.9, k=128 -> 11.9).
Our measured 16.4 = "effective k" 68. Uniform-buffer model of regret: R(k) ~ 1/2 sum_{i<j} w(i,j) (1-1/k)^(j-i); with linear inversion cost and T = (C_rev - C_smith)/B:
R(k)/B ~ 3 T (k/n)^2, loss L(k) = (n-1) A /(H0 sqrt k) + 3 T k^2/n^2, optimum k* = [A (n-1) n^2 / (12 H0 T)]^(2/5) = 42 for n=425, H0=58000, T=1.3 -> regret .038.
But our beam's 16.4 already beats the model's 20.8 at k=42, so do not simply raise regret. Practical exchange rate: +0.001 regret/B must buy -0.137 mean edge loss
(+0.010 -> -1.37). Gap to the plateau = 1.17 loss points per edge at equal regret (16.4 -> 15.2); band-64 assignment relaxation is 15.6, band-128 11.7.

## C. Sparse family: change the construction (cost-aware path-fragment contraction, NOT assignment+patching)
State: set of directed fragments {first,last,len,sumO,sumPin,internal G/E/regret, feasible start interval [L,R], member bitset}. Merge A+B adds one adjacency last(A)->first(B).
Internal regret of the merge = sum over a in A, b in B with rank a > rank b of w(b,a). Window: L_AB = max(L_A, L_B - |A|), R_AB = min(R_A, R_B - |A|); reject precedence
conflicts and quotient-DAG cycles. Merge value M(A,B) = V[last(A)][first(B)] - (R_internal + lambda*R_external)/B where R_external = change of the unavoidable
cross-fragment regret min(R(A,X),R(X,A)) against other fragments X. Priority = M + mu*(urgency_out(A) + urgency_in(B)), urgency = best - second best merge.
Stop early (average fragment length 2-4), then run the existing beam over fragments as super-agents (o = sum O, pin = sum pin, links from last/first, per-state placed-agent
count for window checks). Test: baseline vs 15 % pairs vs 35 % pairs vs variable length <= 4, 3-5 merge priorities; check that contracted edges are NOT ones the beam already picks.

## A6. Windowed tests: compatible predecessor-successor pairs (its single bet)
For agent v the best predecessor may only be compatible with v at position 100 and the best successor at 120; independent best-in + best-out counts both.
H_v = max over positions t in [l_v, r_v], t > depth of (I(v,t) + O(v,t))/2, with I/O restricted to candidates whose windows allow t-1 / t+1.
Implementation with the 12-entry lists: for each v, all (u,w) pairs of in-/out-candidates with u != w and
lo = max(l_v, l_u+1, l_w-1) <= hi = min(r_v, r_u+1, r_w-1): store {u, w, hi, (V[u][v]+V[v][w])/2}, sort by value (<=144 per agent), keep a pointer to the best pair with
both unused and hi > depth; update through reverse dependency lists; fall back to an expanded search when exhausted. Exclude precedence-contradicting triples; treat path ends separately.
Cheap test first: Delta H = H_independent - H_pairs over the states of one layer vs the beam cut-off spread. Expected best on 46 %-windowed tests with dense precedence.

## Plateau arithmetic
906.6 -> 914.4 is 0.00857 in log score. Illustrative allocation: dense +0.3 % (0.83 pts), windowed +1.0 % (3.0), sparse +2.0 % (3.0), other +0.5 % (0.9).

## D. One bet worth +0.5 %
Replace the independent best-in/best-out lookahead by the joint predecessor-successor heuristic with positional compatibility and adjacency-implied regret; keep beam, objective,
dedupe and width. First measure whether it predicts completed-prefix scores better. "I have not benchmarked this ... its maintenance cost could outweigh the ranking improvement."

## Status of these ideas on our side (11 Dec 20:30)
A1 frontier: done earlier (LAM 0.7-1.2 flat). A3: MEASURED DEAD (lists exhausted for 0.1-0.5 % of proposals). A4: MEASURED DEAD (jump index p99 66-85, far cheap candidates ~0).
A5: same multiplier everywhere (checked). A2: our list values already carry a one-sided crossing penalty (fbHG 0.6); the exact J(a,b) variant is being tested now.
A6 and C: not yet implemented -> next.

# Sequencing with adjacency rewards and weighted completion cost: structure theorems

Working draft, 13 Dec 2026. Statements are exact; proofs are complete. Status of each result (verified, tested, gain) is at the end.

## Setting
Jobs i = 1..n with processing amount O_i >= 0 and weight p_i >= 1 (input price), rewards S_ij in [0,100] and risks R_ij in [0,1] for
j immediately after i, position windows [l_i, r_i], and a precedence DAG. For a permutation pi:
- T_k = L0 + sum_{h<k} O_{pi_h},
- Cost = sum_k p_{pi_k} T_k + const,
- G = sum_k S_{pi_k pi_{k+1}},
- E = sum_k R_{pi_k pi_{k+1}}.

Maximise F(pi) = log(Q+G) - Cost/B - 0.002 E. Write v_i = (O_i, p_i) and rho_i = O_i / p_i (Smith key), and let sigma be Smith's order (rho ascending).

## Theorem 1 (inversion-area identity)
Cost(pi) - Cost(sigma) = sum over pairs {i,j} inverted by pi relative to sigma of |v_i x v_j|, where v_i x v_j = O_i p_j - O_j p_i.

*Proof.*
1. Cost(pi) = L0 sum p + sum_{i before j in pi} O_i p_j.
2. Exchanging the relative order of i and j changes that sum by O_j p_i - O_i p_j.
3. Summing over the pairs whose order differs from sigma gives the claim.
4. Each term is >= 0 because sigma puts the smaller rho first. QED

Geometric reading (2-D Gantt chart, after Eastman–Even–Isaacs and Goemans–Williamson): the order traces a lattice path of the vectors v_i. Cost is the area on one side of the path, and the excess over Smith is the area between the path and the convex (slope-sorted) path.

## Theorem 2 (threshold / cut-width decomposition)
For every threshold rho, let
- H(rho) = {i : rho_i > rho} and L(rho) = {i : rho_i < rho},
- X_pi(rho) = sum of p_h p_l over h in H(rho), l in L(rho) with h placed before l.

Then Cost(pi) - Cost(sigma) = integral of X_pi(rho) d rho over the real line.

*Proof.*
1. For an inverted pair (h after l in Smith order, but h placed first): |v_h x v_l| = p_h p_l (rho_h - rho_l) = p_h p_l times the length of {rho : rho_l < rho < rho_h}.
2. Exchange sum and integral; apply Theorem 1. QED

Consequences:
- **(a) Per-cut separability.** The cost excess is the sum, over cuts of the key axis, of a pin-weighted crossing number of a binary sequence (which side of the cut each placed job lies on).
- **(b) Quadratic displacement law.** Moving one job x across a block of jobs with keys spread over an interval of length D costs p_x times (pin mass of the block) times O(D). With roughly uniform key density this makes the excess quadratic in the Smith-rank displacement, because both the mass and D grow linearly. So optimal orders live in a band around sigma, with band width set by link value against the quadratic penalty.
- **(c) Exact prefix lower bound.** For a placed prefix set P, every pair (h in P, l not in P) with rho_h > rho_l is already inverted in every completion. Its contribution is a lower bound on the final excess and is exactly additive along the prefix. (This is the "regret" our beam charges; Theorem 2 shows it is the exact cut-wise accounting and not merely a bound.)

## Lemma 3 (prefix-set sufficiency)
For a feasible prefix with placed set P and last job a, the set of feasible completions and the value of each completion depend only on (P, a).
- The token count is fixed at L0 + O(P).
- Positions k+1..n are fixed.
- Every precedence edge between P and its complement points out of P.
- The only link crossing the boundary is a -> next.

Hence V*(P, a) is well defined, and dynamic programming over (P, a) is exact. (Standard; stated for completeness.)

## Theorem 4 (exact splice)
Let A and B be feasible orders whose prefixes of length k have the same set P. Then A[1..k] followed by B[k+1..n] is feasible. Its Cost, G and E equal A's on positions <= k plus B's on positions > k, except for the single link A_k -> B_{k+1}.

*Proof.* Lemma 3 with a = A_k. The budget follows from additivity of Cost. QED

The best splice of K orders is computed exactly by an O(nK^2) DP over (position, source order).

## Theorem 5 (corridor crossover)
Let A^1..A^K be feasible. Let I_k and U_k be the intersection and union of their length-k prefix sets. Every order whose length-k prefix set lies in the interval [I_k, U_k] for all k, and which respects windows and precedence per placement, is feasible. The best such order is found exactly by DP over (P, a) restricted to that corridor (Lemma 3). The corridor contains all parents and all splices.

*Proof.* Lemma 3, plus the fact that each placement is checked against windows and precedence. QED

## Empirical Proposition 6 (rigidity of near-optimal orders)
On 16 instances with precedence edges, 8 independent near-optimal orders each (claude-v8/splice):
- Genuine cut points (equal prefix sets with differing segments in between) occur only 1–11 times per instance across 28 pairs.
- Between runs, 6 (dense) to 20 (sparse) jobs stay displaced across a typical depth.
- The exact corridor optimum between two parents (t01a, up to 1.16M states per layer) equals the better parent exactly.

Interpretation: good orders are separated basins. Recombination and local repair cannot move between them; only the constructive search's ranking of prefixes decides which basin is reached. This motivates Theorem 7.

## Theorem 7 (layer-shared residual assignment: sandwich bound) — new
Fix a beam layer. Each state s has a last job a_s and an unplaced set R_s. Its residual relaxation is the min-cost assignment AP*(s) with:
- rows {a_s} ∪ R_s,
- columns R_s ∪ {dummy},
- arc costs c_ij = -(linearised link value) on an allowed arc set A, plus c_{i,dummy} = 0.

Let U be the union of R_s over the layer. Let (u, v, mu) be an optimal primal–dual pair of the shared assignment with rows U and columns U ∪ {dummy}, so that c_ij - u_i - v_j >= 0 on A. For state s:
- set u_last := min over j in R_s ∪ {dummy} with (a_s, j) in A of (c_{a_s j} - v_j),
- define DualSum(s) := sum_{i in R_s} u_i + u_last + sum_{j in R_s} v_j + v_dummy,
- call a row of s *broken* if its mu-partner is not a column of s (the row a_s is always broken), and a column *broken* if its mu-partner is not a row of s or it is unmatched,
- let M_s be the min reduced-cost perfect matching between broken rows and broken columns using arcs of A (+infinity if none exists).

Then **DualSum(s) <= AP*(s) <= DualSum(s) + M_s.**

*Proof.*
1. **Lower bound.** The dual constraints of the state's problem are a subset of the shared problem's, except the row a_s, which is satisfied by the choice of u_last. So (u restricted to R_s, u_last, v restricted to R_s ∪ {dummy}) is dual feasible, and weak LP duality gives DualSum(s) <= AP*(s).
2. **Upper bound, step 1.** Unbroken rows keep their mu-partners. By definition those partners are unbroken columns of s, and they are distinct. The numbers of broken rows and broken columns are equal, since rows(s) and cols(s) have equal size and the unbroken pairs match one-to-one. Completing with the optimal broken matching gives a feasible assignment of s.
3. **Upper bound, step 2.** For any feasible assignment tau of s, sum_i c_{i tau(i)} = DualSum(s) + sum_i (c_{i tau(i)} - u_i - v_{tau(i)}). The reduced cost of each kept mu-arc is 0, by complementary slackness of the shared optimum. So the cost of the constructed assignment is DualSum(s) + M_s. QED

Remarks.
- **Cost per state.** O(|U \ R_s| + deg(a_s) + m_s^3), where m_s is the number of broken rows. That is the number of jobs the state has placed that some other state still holds, typically under 20. This is instead of a fresh O(|R_s| · paths) repair per state. The shared assignment is warm-started across layers: deleting rows and columns keeps the duals feasible, so only freed rows need augmenting.
- **Tightness.** M_s = 0 iff the shared optimum restricted to s is already optimal for s. The gap shrinks as the layer's states converge, which is exactly where ranking errors are costly.
- **Why assignment value is the right ranking signal.** For iid link values, the optimal ATSP path over m jobs exceeds the AP by O((ln m)^2 / m) w.h.p. (Frieze & Sorkin, SIAM J. Comput. 2007). That is uniform across the states of one layer (all have |R_s| = m), so within a layer the AP ranks completions consistently up to o(1). Measured: exact residual AP vs realised tail value r = .95-.99; the champion's greedy two-sided top-3 lookahead r = .61 (claude-v8/why/LOG.md).

## Status
| result | verification | gain |
|---|---|---|
| Thm 1, 2 | exact rational check on 300 random instances (theory/check_identity.py) | accounting / insight |
| Thm 4, 5 | implemented (splice/splice.cpp, corr.cpp) | 0 on lp16: Prop. 6 |
| Thm 7 | bound verified on ~4000 states, 0 violations (lsra/chk.py) | none: within-layer r .83-.88 < needed; loses to champion re-solve at equal CPU (lsra/REPORT.md) |

## Lemma 8 (twin exchange) — new
Let X and Y be contiguous segments with X before Y and block M strictly between them, each with aggregates O_. = sum of O and P_. = sum of p.
Exchanging them (X M Y -> Y M X) changes Cost by exactly
  Delta = O_M (P_X - P_Y) - P_M (O_X - O_Y) + (O_Y P_X - O_X P_Y).

*Proof.* Pairs inside X, Y or M, and pairs with jobs outside X ∪ M ∪ Y, keep their relative order (an outside job sees the same set before it). For the remaining pairs:
- (X, M): before, X precedes M, contributing O_X P_M; after, M precedes X, contributing O_M P_X.
- (Y, M): before O_M P_Y, after O_Y P_M.
- (X, Y): before O_X P_Y, after O_Y P_X.

Summing the differences gives Delta. QED (Verified exactly on 2000 random swaps: theory/check_twin.py.)

Corollary: with rho_M = O_M / P_M, the distance-dependent part is P_M [rho_M (P_X - P_Y) - (O_X - O_Y)]. It is zero iff v_X - v_Y is parallel to v_M. So for any target relocation there are cost-neutral long-range exchanges; the condition is one-dimensional, not two-dimensional. This is used for "guided twin exchange" moves (claude-v8/twin/) that relocate a job next to its partner without paying the quadratic displacement cost of Theorem 2(b).

## Corollary 9 (k-segment reorder cost)
Cut a path into consecutive segments A_1..A_k and reconnect them in a new order tau, keeping each segment's internal order. Then
Delta Cost = sum over pairs (a, b) with a before b originally and b before a after the reorder of (O_{A_b} P_{A_a} - O_{A_a} P_{A_b}).
*Proof.* Theorem 1 applied to composite jobs: pairs inside one segment keep their order, and pairs across two segments swap exactly when the segments do. QED
So any orientation-preserving k-opt move (an LK chain for ATSP without reversals) has an exact cost delta computable in O(k^2) from segment aggregates. It is used by the LK-ILS experiment in claude-v8/lk/.

## Theorem 10 (inversion-charged assignment bound) — new, 13 Dec
Let sigma be the Smith order and cr(a,b) = |O_a p_b - O_b p_a|. For any feasible order pi and any lambda > 0 (tangent point G0, lambda = 1/(Q+G0)):
  log(Q+G) - C/B - .002E  <=  log(Q+G0) - lambda G0 - C_sigma/B + AP*( w' ),
  w'(i->j) = lambda S_ij - .002 R_ij - (1/2)[sigma(j)<sigma(i)] cr(i,j)/B - (1/4) sum_{k strictly between i,j in sigma} min(cr(k,i), cr(k,j))/B,
with arcs forbidden if the windows cannot be adjacent or j reaches i in the precedence closure, and with a dummy node for path ends. AP* is the max-weight assignment.
*Proof.* log is concave, so it lies below its tangent at G0. By Theorem 1, C - C_sigma = sum of cr over inverted pairs. For an adjacent pair (i,j) of pi:
(a) if sigma(j) < sigma(i), the pair is inverted;
(b) every k strictly between them in sigma is inverted with i or with j, because it cannot sit between two adjacent jobs.
Charge accounting: a non-adjacent pair {k,x} can be charged by the <= 2 arcs at x and the <= 2 arcs at k (weight 1/4 each, total <= 1). An adjacent inverted pair gets its direct charge (1/2) plus at most 2 charges from the other arcs at i and j (1/4 each), total <= 1. So the charges sum to at most C - C_sigma. The arcs of pi plus the dummy form a cyclic permutation, which is a feasible assignment. QED
**Numbers (claude-v8/ub/, mirror9, champion seed 1):**
- Bound tightening on the sum: plain AP + Smith gives x1.133, plus direct charge + windows/precedence x1.092, plus the between charge x1.067 (990.7 vs 928.3).
- On t07, t20 and t24 the champion is identical across 3 seeds and at 10x time, so it is very likely optimal. The bound still sits x1.081 / x1.054 / x1.040 above it there, so the bound's own slack is at least 4 %. Dense tests sit at x1.03-1.06, i.e. at that slack level.
- Excess above the slack is concentrated in sparse t10/t23 (x1.15/x1.13), clustered t06/t19 (x1.10), and saturated/precedence t12/t25/t18 (where more compute gives 0, so that excess is slack).

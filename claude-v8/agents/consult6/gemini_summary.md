# Gemini (Neon High) round 6 — summary (gemini.google.com chat "Round 6...", 12 Dec)
Diagnosis: "Sidney-midpoint blind spot" (strong edge a->b with a late-ratio, b early-ratio: cheapest pair placement is at composite ratio between them; a
left-to-right beam places b alone early and loses a->b) + "asymmetric directed-cycle barrier" (need variable-depth directed k-opt, k=5..12).
Ranked (exp. gain; P(>+3); P(it is the leaders' idea)):
1. Iterated exact Balas-Simonetti / fixed-window DP (+3.5-5.5; 60 %; 30-35 %), chain-compressed variant (contract S>=92 pairs). Kill: 15 passes from v14 + 1 from Smith.
2. Cost-aware sequential directed k-opt / ejection chains, LKH-style (+3-5; 55 %; 25-30 %): candidate lists by w - gamma*PairRegret or AP alpha-nearness,
   DFS depth 3-10, exact O(d) cost of a segment permutation via segment sums O(A), P(A). Kill: depth<=8 sweep from v14, <10 improving moves -> dead.
3. Multi-segment / scattered-hole exact bitmask DP LNS, k=15-20 (+2.5-4.5; 50 %; 20-25 %): "last" only needed for adjacent holes -> 2^18 states for 18 scattered holes;
   destroy 3 windows of 5 at pos(a), Sidney midpoint m, pos(b) for an unused strong edge a->b. Kill: 500 targeted iterations from v14.
4. EAX / AB-cycle recombination of 20-60 diverse strong orders (+2-3.5; 40 %). Kill: 8 diverse v14 solutions, 500 crossovers, child must beat best parent by .25 %.
5. Lagrangian position-indexed layered DAG (2-cycle-free Viterbi, multipliers per agent), backward table V[k][i] as global lookahead / primal decoder (+1.5-3).
6. Bottom-up Sidney chain contraction construction by regret priority, exact midpoint cost, then ALNS in merge space (+1.5-3, sparse/clustered only).
7. Exact branch-and-bound / A* on 22-35-node subproblems (AP + Smith bounds).

Section 2 (reformulations): A) beta=.002(Q+G*), gamma=(Q+G*)/B exact (already in v14). B) first-order position potentials c_pos(i,k)=pin_i*Tbar_k+O_i*Wbar_k
around a reference order (+ small 2nd-order residual) -> ATSP with unary position costs -> alternating independent-set Hungarian (fix odd positions, 250x250 LAP,
trust region alpha(O_v-O_ref)^2), and Thompson-Orlin cyclic-transfer positive-cycle search (improvement graph u->v = gain of putting u in v's slot, SPFA, k=3..20,
verify exactly). C) PairRegret(a->b) in O(1) via Smith prefix sums (cost of pulling a,b to their composite-ratio index) -> w~ = w - gamma*PairRegret for AP/LKH lists.
Section 3: sparse = start from w~-assignment cycle cover, break worst edge per cycle, Sidney-sort, polish; forced-link (degree-1 strong) pre-contraction; widen Smith
band 2.5x on sparse. Clustered = cluster extraction (components/Louvain on top-6 graph), per-cluster exact DP allowing 1-3 sub-chains, place at composite ratio;
cluster-targeted multi-segment DP.
Section 4 crazy (CMSA): 10-15 diverse fast solutions (forward beam, BACKWARD suffix beam, AP cover, Sidney contraction), union graph (out-degree ~3-5), contract
>=80 % consensus edges, sparse reachable-state BS-DP k=16-20 restricted to union edges. Kill: 5 v14 runs + 1 reversed beam, sparse DP must beat best input by .4 %.

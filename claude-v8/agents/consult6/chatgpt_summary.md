# ChatGPT (GPT-6.2) round 6 — summary (full chat: chatgpt.com conversation "Generate Round 6 Ideas", 12 Dec)
Verdict: representation problem; need moves that change 20-80 decisions together. P(reach 909.4/911/913.3/914.6) = 75/55/35/23 %.
Ranked (P success, cond. gain):
1. Alternating position assignment (32 %, +4-12): freeze odd (or any independent set of) positions, assign agents to free positions by Hungarian; with both
   neighbours fixed the link term is linear: A_it = S[p_{t-1}][i] + S[i][p_{t+1}] - beta R; cost: exact free-vs-fixed inversion + linearised free-free, trust
   region of 15-30 ranks; exact acceptance. Kill: from v14 outputs, 50-150 nonadjacent positions, 20-50 passes; pass >= +0.3 % on 2 large instances.
2. Frontier DP over Smith-rank displacement (28 %): DP[t][mask][last] with mask = frontier of width w (adaptive by ratio density); exact merging; widths 10-14 kill test vs restricted beam.
3. Variable-depth ejection chains (30 %): eject x, x replaces y at a position, y replaces z ..., close; DFS depth 3-8, branching 4-6, top-12 replacement positions; temporary infeasibility allowed.
4. Lagrangian cycle cover + subtour penalties (20 %): penalise violated subtours / impossible structures, re-solve warm-started assignment 30-50 times.
5. Non-contiguous exact subset DP (28 %): pick 12-16 agents linked by UNREALISED top-3/6 links (BFS), positions fixed, DP[mask][last] reassigns which agent goes where; compare vs random subsets.
6. Multilevel contraction with reversible supernodes (20 %): groups of 3-6 with several internal configurations (entry/exit), coarse ordering, uncoarsen.
7. Crazy: fractional permutation (doubly stochastic X), log objective with C(X) exact at vertices, Sinkhorn/Frank-Wolfe, anneal entropy, round by assignment (10 %).
Other: use exact marginal exchange rates lambda=(Q+G)/B, beta=.002(Q+G) (e.g. beta~78 on sparse: S 98 R .8 worse than S 85 R .1) — CHECK our candidate lists use S - beta R.
Clustered: measure boundary vs internal vs regret loss; boundary-conditioned cluster DP H_c[u][v][k]; allow clusters split into 2-3 visits.

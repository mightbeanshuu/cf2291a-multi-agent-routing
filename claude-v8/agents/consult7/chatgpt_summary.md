# ChatGPT (GPT-6.2) round 7 summary (12 Dec ~06:45 UTC)
Thesis: bottleneck = premature pruning of structurally promising prefixes; RC steering changes ranking of INCOMPLETE prefixes (for complete solutions sum W = sum u + sum v - sum r, constant offset), capturing competition for successors/predecessors.
Ranked ideas (speculative gains):
1. Residual assignment future-value heuristic (+0.8-2.5): h(P) = sum_{i in X=U+{last}} min_{j in Y=U+{dummy}} r_ij (+ column reduction pass); top-24 sorted RC successor lists per agent; compute only for shortlisted 2K children; F_new = F_old - eta*h, eta .25/.5/1. ALSO 1.5: charge exact committed cross-inversion at placement: dC = O_x*sum_{j<x,j in U} pin_j - pin_x*sum_{j<x, j in U} O_j (skip if already done).
2. Set-bucketed diversity beam (+1-3.5): Zobrist set hash, Ks sets x Ke endpoints (128x4), or soft penalty gamma*log(1+n_set), elite quota 25/50/25; keep Pareto (G vs C/B+.002E) for same (set,last). FIRST measure unique sets per depth; if <50 of 512 -> prioritise.
3. Bidirectional beam + boundary-buffer stitching (+1-3): reverse beam (S[x][last]); forward/backward elites at split 35/50/65 %, middle buffer 16-24 filled by small beam with fixed endpoints.
4. Subtour-aware Hungarian (+0.3-1.5): Lagrangian cut multipliers mu_A on cycles lacking outgoing arc, 3-6 iterations, max 32-64 cuts; explains #6 regression (clustered cycles).
5. Position-conditioned duals (+0.5-2): local assignments on overlapping depth regions (160 agents, stride 64) with boundary dummies; mix local/global RC by depth.
Other: decaying steering schedule .5*.55^round keeping one unsteered round; cap units check (100*alpha); economic candidate generation (Smith 16-32 + top 24-48 RC links anywhere + urgent deadlines) instead of fixed 128-rank band; budget multiplier mu.
Leader memory 18-60 MB: most likely compact high-throughput frontier beam with wide width (4096-8192) storing compact traceback (16 B x 500 layers x 4096 = 31 MB), or frontier subset DP 2^18-19 x k, or big transposition table.
Plan: instrument (unique sets, cycles, throughput) -> committed inversion -> set buckets -> residual h -> economic candidates -> reverse beam -> subtour -> stitching.

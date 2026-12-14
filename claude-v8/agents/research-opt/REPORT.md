# Optimization research report (research agent, 10 Dec 2026)
General literature only; no contest-specific material consulted.

## Top 5 (gain per effort)
1. **Constraint-exact move generation** (+0.5–2% windowed, medium). Track "walls" (agents that can't shift left/right within window): slackL[p]=p−l, slackR[p]=r−p; wallR_d[i]=min{p>i: slackL[p]<d}, wallL_d[i]=max{p<i: slackR[p]<d}. Sample only legal insertions (target range known O(1)); swaps sampled inside each agent's window (swap shifts nobody else); pinned-skip rotation. Only ~6% of proposals are legal now → 5–15× effective search.
2. **Hole-filling exact DP** (+0.3–1.5%, medium). Pick k≤12–14 possibly distant positions, re-assign their agents optimally by subset DP with everyone else fixed. Exact cost: each fixed agent's start depends only on the SET placed in earlier holes. baseT[i]=L0+Σo fixed before hole i, PF[i]=Σp fixed between holes i,i+1; dp[mask∪x]=dp[mask][last]+edges−λ(p_x(baseT[c]+O(mask))+PF[c](O(mask)+o_x))/B, window check h_c∈[l_x,r_x]. Hole selection bandit: random within span D=30–200, worst-edge endpoints, overlapping windows, biggest Smith inversions, partners of x.
3. **Segment-reorder DP** (+0.3–1%, medium). Cut at the m−1 weakest edges into m≤14 chains, order chains by subset DP incl. inter-chain edges; each chain's windows → one interval of allowed start positions [max(l_x−off_x), min(r_x−off_x)]. dp[mask∪j][j]=dp[mask][last]+w(last,first_j)−λ(P_j(Tstart+O(mask))+inner_j)/B. O(2^m m²). Also local regions of 40–200 and random cuts (kick + exact repair). Tight budget: bisect λ.
4. **λ schedule / two temperatures** (+0.3–1%, low). Why λ>1 helps: ~n² cheap cost inversions get accepted while edges rearrange and then get frozen in good chains. Schedule λ(t)=1+(λ0−1)(1−t)^γ, λ0 2–4, γ 1–2, last 10–15% at λ=1; or adapt λ to keep cost-increasing accepts at 5–10%.
5. **SISR ruin & recreate + top-K partner lists** (+0.2–0.8%, medium). Remove strings near a seed and its S-partners, reinsert at best legal position with blink β≈0.01; with windows, keep removed slots as holes (=§2 small k). Partner moves "insert x right after pred-partner / before succ-partner" (helps sparse planted #10/#23).

## Shared algebra
Cost = const + Σp_i L0 + Σ_{a before b} o_a p_b (rank-1 linear ordering). Flip of pair → o_b p_a − o_a p_b. Swap x@i,y@j with middle M: ΔC = p_x(O(M)+o_y) − o_x(P(M)+p_y) + o_y P(M) − p_y O(M).
Linearised edge weight w = S/(Q+G_ref) − 0.002R over-estimates (log concave) → use in DP, re-score true f.

## Speed tricks
Cheap reject on linearised Δ before log; −ln u table (65536) instead of exp; uint8/float flat W matrix refreshed when G drifts >1%; lazy feasibility (check only would-be-accepted); range-limited prefix updates; timer every 256–1024 its; xorshift+Lemire; try LAHC.

## Tight budget (7 tests)
Adaptive penalty μ: every 10k its keep 40–60% feasible (×1.2 / ×0.85); best only if feasible; repair by min-G-loss cost descent.

## Diagnostic
Hungarian assignment on w (O(n³) ~0.1–0.2 s) → upper bound on edge value; if G within 1% of bound, gap is cost → prioritise §4.

## Lower priority
Double-bridge with similar o/p blocks; ILS; GAPX/GPX2 (re-score); LOP insert-scan; LKH ejection chains (hole DP captures most).

## Sources
Toth&Vigo 2003 granular TS https://pubsonline.informs.org/doi/10.1287/ijoc.15.4.333.24890 · Schneider et al 2017 https://www.sciencedirect.com/science/article/abs/pii/S037722171730406X · Ahuja et al VLSN 2002 https://www.sciencedirect.com/science/article/pii/S0166218X01003389 · LKH-3 https://forskning.ruc.dk/en/publications/an-extension-of-the-lin-kernighan-helsgaun-tsp-solver-for-constra/ · Balas–Simonetti https://pubsonline.informs.org/doi/10.1287/ijoc.13.1.56.9748 · Sidney/Lawler https://web.mit.edu/schulz/www/epapers/lqss.pdf · LLRS survey https://pure.tue.nl/ws/files/2396792/339776.pdf · Martin–Otto–Felten https://www.cs.ubc.ca/labs/algorithms/Courses/CPSC532D-03/Resources/MarOttFel91.pdf · Glover&Hao https://leria-info.univ-angers.fr/~jinkao.hao/papers/AOR09.pdf · SISR https://lirias.kuleuven.be/1988666 · GILS-RVND https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf · LAHC https://www.sciencedirect.com/science/article/pii/S0377221716305495 · HGS-CVRP https://www.sciencedirect.com/science/article/pii/S030505482100349X · ILS https://arxiv.org/abs/math/0102188 · Subramanian ILS https://eprints.soton.ac.uk/361687/ · GAPX https://dl.acm.org/doi/10.1145/2576768.2598245

Suggested order: §1+speed, then §4, then §2/§3 (shared subset-DP code), then §5.

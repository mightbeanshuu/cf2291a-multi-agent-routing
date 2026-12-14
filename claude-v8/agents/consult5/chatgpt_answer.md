# ChatGPT (GPT-6.2) round 5 answer — 11 Dec ~21:25 (transcribed from the page; formulas were garbled by the page-text extraction and are restated in words)
Prompt: claude-v8/agents/consult5/prompt.md

## Verdict
"Stop developing the existing beam architecture." Marginal returns are exhausted; the measurements do NOT prove the problem is nearly solved on every family
(annealer and beam both sit in strong local optima yet differ a lot, so local optimality is a poor certificate).
Its subjective probabilities for another 8-12 h of focused work: gain >= 2 points 40 %; >= 5 points 12 %; reach 911.9 7 %; reach 914.4 3 %.
"If the final evaluation were tomorrow, I would freeze the current robust build."

## Action 1 — recover the planted structure on sparse and clustered tests (expected +0.7..1.8 points, upside +4)
Sparse tests are a planted-Hamiltonian-path recovery problem with decoys and an order penalty; a prefix beam treats planted edges and decoys as independent.
- Edge log-likelihood L(a,b) = log(f_plant(S)/f_decoy(S)) - (rank(a)-rank(b))^2 / (4 sigma^2), sigma = 0.1 n; S in [80,100] planted vs [50,100] decoy -> ratio 2.5; S < 80 cannot be planted.
- Edge merit M(a,b) = S/H0 - 0.002 R + tau*L - J(a,b) (J = adjacency-implied regret; its failure in the beam lookahead does not make it useless for fragment building).
- Exclusion margin D(a,b) = M(a,b) - max(best other out-edge of a, best other in-edge of b); contract edges by decreasing margin into a directed path forest
  (no cycles, window/precedence feasibility of the merged fragment), only 10-30 % of edges, fragment length <= 4-8; several tau; then beam over fragments
  (fragment Smith ratio = sum o / sum pin; cross cost C(A,B) = O(A) P(B); windows combine), keep best by exact score.
- One-hour test first (local generator knows the plant): exact score of the planted permutation; fraction of planted edges in our beam order; precision of the top-20 % margin edges.
  Kill if the planted path scores worse than the beam and high-confidence edges do not improve the contracted construction.

## Action 2 — non-prefix construction by regret insertion (expected +0.3..1.0, upside +5; "15 % probability it beats the dense beam by 1 %")
State: partial permutation P + uninserted set U, for each uninserted agent its best and second-best insertion gap.
Insert v between adjacent a,b: link gain W(a,v)+W(v,b)-W(a,b) with W = S - 0.002 H0 R; cost term = incremental inversion regret of v against the placed agents
(one linear scan gives all gaps). Value M(v,g) = dW - (H0/B) Regret(v,g). Pick the agent maximising M1 + lambda (M1 - M2). Multi-start over seeds and lambda in {0,.5,1,2}.
Dense unconstrained tests first, plain O(n^3). Kill if the best of 20 constructions is more than 0.3 % below the beam on most dense instances.

## Action 3 — check whether the replicas mislead (direct gain 0..0.5, high information value)
Matching marginals of S, R, o, pin, strong-edge density and slack does not fix the joint distribution. Statistic: the effective-edge opportunity curve
T(theta) = mean over agents a of max_b [S - 0.002 H0 R - theta (H0/B) J(a,b)], theta in {0,.25,1,4}; one scalar: D = T(0) - T(1).
For sparse/clustered also the reciprocity ratio A2 = P(b->a strong | a->b strong) / P(b->a strong). Compare official vs >= 20 replica seeds.
(It adds that it would not rely on timing/memory encoding unless the contest allows it.)

## What the leaders do (its subjective probabilities)
better sparse/clustered structural construction 30 %; different global construction (insertion / fragment merging) 25 %; much stronger permutation search with an untested
neighbourhood 20 %; official generator structure missing from replicas 15 %; more effective low-memory beam / restricted DP 8 %; scoring discrepancy 2 %.
"I cannot identify the leaders' algorithm from runtime and memory alone." 20 accounts at the same score may share one technique.

## Stop list
beam width, lookahead weight / band tuning, candidate lists, J in lookahead, compatible-pair lookahead, tangent multipliers, annealing/temperature tuning, block exchange /
double bridge / higher-order moves, subsequence and window DP polish, recombination, visible-test parameter portfolios. Width: +0.093 % per doubling at 3000 -> 6000 = 0.84 pts;
8 points would need ~10 doublings. Remove the polish if the time helps construction or reliability.

## Final submission
Choose by fresh-seed validation (paired mean, lower decile, feasibility failures), not by the highest visible score: the three builds differ by one unstable sparse test.
Stopping rule: run the three experiments; if none gives +0.3 % on its family at comparable runtime, stop and submit the robust build.
"I do not have a fourth algorithm that I can credibly recommend."

# Follow-up after my correction (sparse tests are iid, not planted) — 11 Dec ~21:40
"Action 1 survives for clustered tests, but I would deprioritize it for iid sparse tests." Without a plant the exclusion margin only shows scarcity of alternatives.
On sparse tests ~40 strong out-edges per agent exist; the difficulty is choosing mutually compatible, low-risk, low-regret edges. With Q ~ 0 the risk price is
0.002 (Q+G) ~ 67 S-points per unit R: an edge S=95, R=.4 is worse than S=80, R=.1 -> contraction by synergy alone would be dangerous.
Revised top 3 (its subjective numbers: expected total gain / probability of gaining >= 1 point):
1. Geometry-aware contraction on clustered tests: +0.4..1.0 / 35 %. Communities from the symmetrised strong-edge graph; contract high-confidence directed paths of length 2-4
   inside communities; beam over fragments; several fragments per community.
2. Regret insertion construction on dense: +0.2..0.7 / 20 %. (TESTED right after: -7.8 % / -10.1 % vs the beam -> dead.)
3. Risk- and cost-aware fragment contraction on iid sparse: +0.1..0.5 / 15 %. M = S - 0.002(Q+G) R - theta (Q+G)/B J(a,b); exclusion margin; contract only the top 5-15 % of
   positive-margin edges as disjoint pairs; run the existing beam on the contracted instance; theta .25/.5/1.
Context it gives: raising the strong-link share from 87 % to 92 % at unchanged quality would be ~+5.7 % on a sparse test, "but contraction is not proven capable of recovering" it.

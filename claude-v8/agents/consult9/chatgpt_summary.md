# ChatGPT round 9 (12 Dec ~08:30 UTC) — where could +0.8 % come from
Gap 6.54 = 0.72 %; if it all came from one family: precedence +3.3 %, windowed +3.3 %, dense +2.4 %, sparse+precedence +2.4 %.
Ranked hypotheses:
1. The beam's ranking misprices future completion. 10x width does not fix a biased ranker. Test: ROLLOUT RERANKING. At depths n/4, n/2, 3n/4 take the top 128-256 states, complete each with greedy/narrow beam, and measure the Spearman correlation between heuristic rank and completed value. Kill if correlation is strong and reranking gives no gain.
2. Precedence-aware conditional cost: transitive closure (incl. window-implied orders r_i < l_j), ES/LS propagation, deadline congestion. DAG-width / ideal-count census; ideal DP if the counts stay small.
3. Reverse / bidirectional beam (ALREADY: bat2 backward solve ~0; v14b2a official 907.03).
4. Compact diverse beam: width 1000 with per-set quotas vs width 7000 (ALREADY: wide agent saw 97-98 % distinct sets).
5. Sparse edge-first steering: scarcity-adjusted edge value V_ij = w_ij - (2nd-best out_i + 2nd-best in_j)/2, as soft bonuses in the beam.
6. Scalarization portfolio: alpha = k/(Q+G), k in .7-1.3 (partly ALREADY: lambda probes).
7. Exact B&B for n=25 (t20) to certify the optimum (research3: t20 already exact).
8. t13: candidate lists by risk-adjusted value (W already includes -.002R).
9. Scoring audit (local_scorer is official -> fine).
TOP 3 to run: reverse beam, compact diverse beam + scalarization portfolio, certified-optimum prefix autopsy on small instances (trace where the optimal prefix gets pruned: not generated / ranked low / dedup / width).

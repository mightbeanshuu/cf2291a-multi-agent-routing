# v14-c920 candidate

This is new source built from the 904.986-point v13f solver, not the old v12b
root file. The subsequently supplied official protocol scored **905.315 displayed points**
(905.3160789328 at full precision), with all 25 tests OK and maximum 4750 ms.
The protocol is saved in `results/official-v14-c920/`. 920 was the requested target.

The beam now excludes precedence-impossible adjacent links. Its second ordinary
search uses iterative successor-competition prices; the first ordinary search
retains the prior ranking. Sparse cases use the prices directly. The 4.75-second
CPU allowance, budget fallback and exact final scoring remain.

Fresh paired result: 15 wins, 0 ties,
5 losses in 20 pairs; aggregate
local difference +0.381368. This is a modest local result, not evidence of an
official 920 score. All 40 outputs passed both judges.

154 correctness checks passed, including 24 exhaustive small cases and ten
sanitizer cases. The C++ adjacency filter also matched exhaustive topological
orders on 36 independent DAGs. All 15 default-deadline sample, exact-budget,
budget-stress and numeric cases passed. Maximum measured child CPU time:
4.721421 seconds; maximum local wall time:
4.794481 seconds. The timer retains the existing 1.4x wall guard.

Source: 61371 bytes. SHA-256: `9d695701a3e9f88ce4a479f0c86f73b861b90ec89ba4fa72188d65cdddd7325c`.
Complete evidence is linked by manifest.json. No contest submission was made.

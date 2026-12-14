# Current checkpoint — v6 ready, 9 December 2026

Submit `releases/v6/submission.cpp`, identical to `solver.cpp` and `solver-v6.cpp`. SHA-256: `637e963a8fd9b5850b32c3bd4fe1d670c49a5177ae60d75a34878ba1a5053726`. V6 has no official result yet. The strongest known official result remains v5 / submission 401453836: **869.221**, all 25 tests OK, maximum 4437 ms. Its exact source and binary remain preserved. Target: 900, not yet achieved.

## Change

V6 expands the feasible-completion beam from 32 to 256 states and reserves 2.5 seconds of the existing 4.45-second time limit for finishing after feasibility is found. Bitset precedence checks, early stopping at blocked position intervals, deduplication before ranking, and partial selection allow the wider search. Every accepted incumbent improves the actual score while respecting the hard budget. Small instances and attempts still seeking budget feasibility keep their original annealing allowance.

## Final evidence

- Existing 12-case/two-seed comparison: +4.6732252887 local points; 21 wins, 2 ties, 1 loss; all 48 outputs valid.
- Fresh eight-case/two-seed holdout: +3.0544711240 local points; 13 wins, 3 losses; all 32 outputs valid.
- Maximum candidate process wall time across these comparisons: 4.441744 seconds.
- 154 checks passed, including exhaustive small-instance optimum comparisons, ASan/UBSan, and fast/reference beam feasibility agreement.
- Three numeric edge cases, four independently certified minimum-cost budgets, and six 80-agent exact-budget stress cases plus both samples passed.
- Official and independent judges agree on every compared output. Exact tested source and binary hashes are recorded in each comparison manifest and `releases/v6/manifest.json`.

Local synthetic gains are not a prediction of hidden-test performance. The heuristic still has no universal budget-feasibility guarantee for arbitrary large constrained instances. No external submission was made.

## Files and continuation

`solver.cpp` and `bin/solver` now select v6. `releases/v5/submission.cpp` and `bin/solver-v5` preserve the 869.221 baseline. `VERSIONS.json` records official attribution and pending v6 status. `make_v6_holdout.py` reproduces fresh cases; `analyze_paired.py` produces per-case and timing summaries. Full details are in `RESULTS.md`, `results/v6-full/`, `results/v6-fresh-holdout/`, and the release manifest.

Next: compare the next user-supplied official protocol against v5 before choosing further changes. Preserve both sources and record regressions, especially cases #2, #16 and #19 where v5 previously regressed against v4. Detailed prior history is in `results/progress-through-v6-validation.md`.

The validated v6 release was successfully copied to the macOS clipboard after promotion. No Codeforces submission was made by the agent.

## 10 December: target raised to 900

The user requested preparation of a stronger v6 and explicitly said not to spend effort preserving a champion. Development continues directly with benchmark comparisons, not a champion-selection workflow. Testing a beam that relocates blocks of up to three agents, retaining their internal links. Its rolling remaining-sequence hash is checked independently under LOCAL_CHECK, and all 154 correctness checks passed. Also testing a ranking-diversification strategy after repeated beam passes stop improving. No new official score has been supplied for v6.

Pilot results: block moves +1.2566557294 versus v6 on eight cases (5 wins/3 losses); stalled-search ranking diversification +0.4955582109 (5 wins/1 tie/2 losses). All 32 pilot outputs valid. A combined block-size/ranking comparison is running before choosing a release. Two first launches of newly compiled binaries showed about 0.55–0.60 seconds of extra process overhead, while solver telemetry remained around 4.415 seconds; final timing checks must distinguish this from solver runtime and include repeated measured runs.

The six-case block-size/diversification tuning totals were: block3 279.2167506097, block2 278.5408475860, diverse3 279.1128473854, diverse2 279.1106154784. Selected plain block3, with no ranking perturbation. The frozen source is `solver-v6-revised.cpp`, byte-identical to the tested `solver-blockbeam.cpp`. Fresh holdout comparison at two seeds is running under `results/v6-revised-fresh/`. Final checks include independent recomputation of remaining-sequence hashes and explicit execution of both beam directions. No 900-point result is claimed.

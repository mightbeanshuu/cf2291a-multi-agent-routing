# Current checkpoint — v5 ready, 9 December 2026

The next submission file is **`releases/v5/submission.cpp`**, byte-identical to `solver.cpp` and `solver-v5.cpp`. SHA-256: `eddfdcecb2e8e4faecb1e524a43898001dec48bc8d4c43ef595d9a3c65a33023`. V5 is attributed to submission 401453836: 869.221 displayed points, 25/25 OK, maximum 4437 ms.

The preceding official baseline is **v4 / submission 401388184: 862.172 displayed points**, full protocol sum 862.1704481500, all 25 tests OK, maximum 4312 ms. V4 is preserved as `solver-v4.cpp`, `releases/v4/submission.cpp`, and `bin/solver-v4`. Source attribution follows the v4 clipboard release and user-supplied result. Screenshot/protocol/source are under `results/official-v4/`. Target: 890; no claim that this target has been reached.

## What changed

V5 adds a beam of 32 complete feasible permutations. It fixes a prefix or suffix one position at a time while preserving the relative order of the remaining agents. This searches combinations of small rearrangements beyond a single improving move. It uses exact cost/edge deltas, checks precedence/windows/budget, and retains only true-score improvements as the incumbent. The internal time limit remains 4.45 seconds.

## Evidence

- Controlled finishing comparison, identical saved starting routes: beam added 0.9016103668 local points; existing v4 finisher added 0.0983502336.
- Full-budget 14 cases × two seeds: v5 +1.3657696497, 16 wins / 6 ties / 6 losses, all 56 outputs valid.
- Six new cases, seed 941: v5 +0.8972397752, 5 wins / 1 tie / 0 losses, all 12 outputs valid.
- Final rebuilt source on those six cases, seed 1842: v5 +1.0733573774, 4 wins / 1 tie / 1 loss, all 12 outputs valid; maximum candidate wall time 4.430 seconds.
- Final release passed 154 checks including exact tiny-instance comparisons and sanitizers; numeric edge cases including N=22 minimum-cost DP and N=500 maximum integers; six exact-budget stress cases plus samples. All benchmark outputs were checked with both the independent judge and unchanged official scorer.

These are local synthetic results, not a predicted Codeforces score. The first full/holdout reports predate the final change that value-initializes unused array entries; the final holdout and release checks use the released hash. Source snapshots are preserved in each experiment directory. The heuristic still has no universal budget-feasibility guarantee on arbitrary large constrained inputs.

## Files and next work

`releases/v5/manifest.json` links the final validation and comparisons. `VERSIONS.json` maps all known sources and official submissions. The intermediate screenshot-only submission 401386713 at 858.349 remains unidentified.

Rejected experiments (segment DP, four-edge exchange, extra constructive starts, scattered assignment) are preserved. Beam search was chosen using controlled finishing tests and repeated full-budget comparisons. Further work should use the next official protocol to compare v5 with v4 per test, while keeping v4 as the official fallback. No Codeforces submission was sent by the agent.

Detailed experiment history: `results/progress-through-v5-experiments.md`.

V5 release source was successfully copied to the macOS clipboard at this checkpoint. No external submission was made.

## Official v5 received

Submission 401453836: displayed 869.221, full-precision total 869.2221658595; all 25 tests OK. Compared with v4: 22 improvements and 3 regressions. Remaining displayed-score gap to 890: 20.779. Exact clipboard release, screenshot and protocol saved under `results/official-v5/`. Screenshot also records 401390297 (865.650) and 401392072 (865.961); their sources are unidentified. V5 becomes the official fallback for further experiments.

## Beam expansion experiments after 869.221

The 8-case full-budget tuning pilot (seed 821) scored v5 346.2992820256, balanced beam 347.2155051217, beam-heavy 347.5837674198, wide/heavy 347.8553216404. The wide/heavy setting reserves 2.5 seconds of the existing 4.45-second limit for finishing and retains 128 states. All 32 outputs were valid. This is tuning data, not final promotion evidence.

`solver-beamfast.cpp` additionally checks crossed precedence edges with bitsets, stops scanning once an immovable crossing blocks all farther candidates, merges duplicate proposals before sorting, and selects only the best beam-width proposals. It passed 154 checks, including a diagnostic comparison of fast feasibility checks with the original crossing scan. A matched direct comparison with the unoptimized wide/heavy setting is running; v5 remains the official fallback.

## V6 candidate under final comparison

The optimized beam evaluated roughly 1.8–2.5 times as many proposals in a matched four-case comparison. Width 256 then beat width 128 on all four tuning cases, +1.1260058380 local points. V6 retains width 256 and reserves 2.5 seconds of the existing 4.45-second limit for finishing. If feasibility has not yet been found, or N <= 22, it retains the original annealing time allocation. The final candidate passed 154 checks, including exact small-instance oracles, ASan/UBSan, and agreement between fast and reference beam feasibility checks. Final full-budget two-seed comparison against official v5 is running under results/v6-full/. Eight fresh cases with disjoint generation seeds are stored under benchmarks/v6-holdout/ for subsequent validation. V5 remains the released solver until these checks finish.

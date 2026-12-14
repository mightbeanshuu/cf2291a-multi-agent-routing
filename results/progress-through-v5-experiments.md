# Current checkpoint — 9 December 2026

The next submission candidate is **v4**, `solver.cpp`, byte-identical to `solver-v4.cpp` and `releases/v4/submission.cpp`. SHA-256: `f302680b2aa3c1a7e23addff1ffa36d20e1413ef090c1ef34031e4bf08793115`. It is attributed to submission 401388184, which scored 862.172 displayed points; its copied source is preserved unchanged.

The previous official baseline is **401357004**, exact supplied source `user-submitted-3.cpp`, displayed **853.645**, full-precision protocol total **853.6489787927**, 25/25 OK, maximum 4421 ms. Its source, screenshot, protocol, and per-test deltas are preserved in `results/official-submission-3/`. Rounding each test to three decimal places before summing reproduces all three displayed submission totals. `VERSIONS.json` maps the sources and submission IDs.

## Latest decisions

- Scattered-position DP: 585.067761 versus v4 585.232302 across six cases/two seeds at two seconds. All 24 compared outputs valid; an additional 12 runs of submitted3 scored 564.178707. Not promoted.
- Short-block descent: 585.815337 versus v4 586.559123 across six cases/two seeds at 4.45 seconds. All 24 outputs valid. Candidate passed 154 correctness assertions including sanitized move recomputation. Not promoted.
- Fresh diverse distributions: v4 **372.2296238391** versus submitted3 **367.7226611123**, 6 wins, 2 ties, 0 losses. All 16 outputs valid and cross-checked by both judges. These synthetic cases cover low gain, risk/gain conflict, clusters, constrained planted routes, equal costs, zero-output agents, narrow gains, and a tight-budget planted route. These are local measurements, not predicted hidden-test scores.

## Instrumentation

- Independent judge plus unchanged official scorer on all comparisons.
- `score_bound.cpp`: assignment/tangent score upper bound plus precedence-aware pairwise cost lower bound. `verify_bound.py` passed 38 assertions against 12 exhaustive seven-agent optima and two one-agent edge cases. Build/run with `make check-bound`.
- Validation reports now record binary hashes so results can be attributed to the tested executable.
- Exact source snapshots, seeds, outputs and wall times saved in experiment result folders.

## Next optimization targets

Use the new bounds to prioritize clustered edges and mixed zero/nonzero output costs; the equal-cost test is already within 0.018 points of its bound. Keep v4 and submitted3 intact while trying targeted construction/search variants. Verify changes under both judges, check runtime, and compare multiple seeds before replacing the submission candidate. A universal budget-feasibility guarantee remains unavailable for arbitrary large constrained instances.

Earlier detailed chronology: `results/progress-through-submission-3.md`.

V4 release source was copied successfully to the macOS clipboard at this checkpoint. No submission was sent by the agent.

## New official baseline: 862.172

Submission 401388184, attributed to v4 clipboard release: full-precision total 862.1704481500, 25/25 OK, maximum 4312 ms. Compared with submission 401357004: 21 test gains, 3 regressions, 1 tie. The screenshot also records intermediate submission 401386713 at 858.349; its source is unknown. Current target is 890; remaining displayed-score gap 27.828. New experiments must preserve v4 as the official fallback.

Segment DP experiment `solver-blockdp.cpp` passed 154 checks. Two-second pilot on 14 cases, seed 137: +0.0381339046 aggregate versus v4, 5 wins/2 ties/7 losses, all 28 outputs valid. This is not persuasive enough for promotion. Next experiment `solver-four.cpp` adds nonadjacent segment exchange (four boundary edges), preserving each segment internally.

## Experiments after the 862.172 submission

All initial pilots use the same saved benchmark inputs and two seconds per run. Source snapshots and binary hashes are in each manifest. These are screening runs, not promotion evidence.

- Segment subset DP: +0.0381 across 14 cases, 5 wins/2 ties/7 losses.
- Four-boundary-edge segment exchange: -0.8558 across 14 cases. Rejected.
- Constrained EDF-witness constructive starts: -0.3891 across five constrained cases. Rejected.
- Feasible-completion beam: +0.5034 across 14 cases, 8 wins/2 ties/4 losses. Needs stronger evidence.
- Nonadjacent assignment: +0.5294 across 14 cases, 6 wins/2 ties/6 losses. Needs stronger evidence.

All candidate pilots produced valid outputs under both judges, and each main implementation passed 154 checks before its pilot. `tail_probe.py` now isolates finishing algorithms by starting each one from exactly the same saved v4 route; instrumented sources live only under `results/tail-probe/`. Stable `solver.cpp` remains unchanged v4.

## v5 full-budget result

V5 adds a beam over feasible prefix/suffix completions; the rest retain relative order. The controlled finishing comparison started every method from identical saved v4 outputs and gave each 0.6 seconds: beam gained 0.9016103668 total; v4's existing finisher gained 0.0983502336.

Full-budget 14-case/two-seed comparison: v5 1331.9766989390 vs v4 1330.6109292893, gain 1.3657696497; 16 wins, 6 ties, 6 losses. All 56 outputs valid under both judges; maximum process wall time 4.4411 seconds. See `results/v5-full/`. V5 passed 154 checks before this comparison.

Final review changed the beam's initial fixed-size array to value initialization, avoiding copying unused uninitialized trailing elements when N<500. Algorithm and active route entries are unchanged. The full comparison predates this initialization fix; final binaries still need to be rebuilt and checked before release. Fresh holdout comparison is in progress. V4 remains the official fallback.

Fresh holdout, six cases at full time, seed 941: v5 240.5571810277 vs v4 239.6599412525, +0.8972397752; five wins, one tie, zero losses; all 12 outputs valid. Candidate max process wall time 4.440s. The baseline had one 4.979s wall-time measurement on the shared machine, so the aggregate max in the paired summary is not the candidate maximum. Final rebuilt v5 validation and a second holdout seed are running.

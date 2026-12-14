# Current progress — 8 December 2026

## Official baseline supplied by the user

- All 25 tests received OK. No invalid output or timeout in the supplied protocol.
- Sum of pasted per-test points: **846.709316014**.
- Standings screenshot: **846.707**, rank **413**, handle `freakycoder_151`. The user confirmed these refer to the same submission. Both numerical representations are retained; per-test comparisons will use the pasted protocol.
- Runtime range: 3250–4343 ms. Reported memory: 0–1 MB (Codeforces reporting granularity; not a meaningful zero-memory claim).
- `results/official-baseline/` contains the JSON and text protocol, screenshot, and a copy/hash of the presumed submitted v3 source. Source attribution is presumed because the submission URL/source has not been checked.

## Stable source and candidates

- `solver.cpp` and `solver-v3.cpp`: tested v3, preserved while experiments run. The clipboard was filled with v3 earlier; new candidates have not been copied there.
- `solver-candidate.cpp`: cached positions/prefix sums and configurable cooling. Approximately 1.4–2.4x as many proposals in paired short experiments, depending on instance.
- `solver-polish.cpp`: adds systematic relocation descent at the end.
- `solver-dp.cpp`: additionally computes exact minimum-cost schedules for 11–22 agents when the time guard permits completion.
- `solver-lns.cpp`: additionally optimizes short windows with subset path DP; accepts proposed windows only after exact objective/budget evaluation.
- `solver-construct.cpp`: additionally builds constrained starts using an EDF continuation oracle for each committed prefix.

Candidates remain experimental until full-budget comparisons and correctness checks justify promotion.

## Official scorer

The user supplied `problem-a-local_scorer.zip`; its source is extracted unchanged to `files/local_scorer.cpp` and compiled as `bin/local_scorer`. Fifty-one historical solution/invalid-output comparisons agree with the independent judge, with maximum score difference below 5e-11. New benchmark runs use the official scorer automatically. Results are in `results/official-crosscheck.json`.

## Experiments completed

- `results/cache-experiment/report.json`: six fresh generated instances, two seeds, four configurations, 1.2 seconds per run. Total scores across 12 matched runs: v3 660.615594; cached 660.846086; cooler cached 662.250244; cached plus final descent 661.920087. All outputs checked by the official scorer.
- `results/lns-experiment/report.json`: same tuning instances/seeds, 1.5 seconds per run. Cooler cached 662.529368; cooler plus descent 661.907697; window-DP candidate 663.254398. These reused instances are now tuning data, not untouched holdout evidence.
- Candidate constructor passed 154 validation assertions: 24 tiny exhaustive-optimum comparisons, 10 sanitized/full-delta-recomputation cases, validator checks, and saved benchmark witnesses. `results/verification.json` records the latest validation; this run used `bin/solver-construct` / `bin/construct-check`.
- `check_minimum_cost.py` independently computes minimum-cost schedules and sets B to the exact optimum. Its reports are under `results/exact-cost/` when complete.

## Active next steps

1. Completed exact-cost DP validation: N=11,14,16,18 all matched the independent recursive oracle at exact minimum-cost budgets and passed the official scorer.
2. Evaluate constructor and window-DP candidates at the full time budget on fresh instances and compare them with preserved v3.
3. Prefer score improvements now that the submitted baseline passed all official tests. Continue testing feasibility as a regression requirement.
4. Promote only a measured, validated candidate to `solver.cpp`, preserve its source/hash and reports, and provide the next submission file.
5. Record future Codeforces protocols by submission/version to compare per-test changes. Do not infer hidden test families or sizes from scores alone.

Run `make` to build the stable solver and official scorer, `make check` for stable validation, and `python3 benchmark.py --exe bin/solver-construct --tag constructor-full` for a candidate benchmark. All work stays in this Desktop folder.

## Completed full-budget comparison

`results/promotion/report.json` contains eight previously unused cases at the default 4.45-second limit (seed 471). All were checked by the official scorer. Aggregate totals: v3 397.386537, cached/window-DP candidate 400.245541, additional constructor 399.979064. The window-DP candidate is preferred; the constructor adds complexity without an aggregate gain in this comparison.

`solver-assignment.cpp` is a further experimental candidate using Hungarian cycle covers and cycle patching for unconstrained instances. Its initial pilot did not improve construction scores on the original random/risk/planted families; it is not promoted. Specialized fixed-cost/gain cases are being generated to test whether the method has a narrower useful role.

`solver-wide.cpp` expands local windows from 10–12 to 14–16 nodes with an inner-loop time guard. Its fresh full-budget comparison is under `results/wide-experiment/`.

## Second official submission supplied by user

The user supplied another full source and its 25-test judgement protocol. Exact source and protocol are preserved in `results/official-submission-2/`; the convenient source copy is `user-submitted.cpp`. Total: **853.2147969104**, an improvement of **6.5054808964** over the first pasted protocol. It improves 22 tests, ties #20, and regresses on #17 and #21; all 25 are OK. Runtime 3937–4500 ms, reported memory 6 MB. This is now the strongest source with an actual official result in this workspace.

`user-optimized.cpp` is an experimental derivative reducing relocation/swap edge-delta work, updating only changed prefix ranges, and amortizing annealing clock/temperature updates over 256 proposals. The untouched supplied source remains preserved. Its scattered-slot DP and calibrated temperature are being compared with the independently developed candidates. The supplied comment claiming window centers recover a hidden generator order is an unverified heuristic assumption, not established contest information.

The consolidated independent candidate `solver-next.cpp` passed 154 validation checks, four exact-cost oracle cases, numeric edge cases including N=22 subset DP and maximum integer costs, and all 26 full-budget local benchmark cases. The 26-case total was 959.754080, including six stress cases not present in the original 20-case total. Do not compare those totals without matching the case list.

## Current checkpoint: v4 promoted

`solver.cpp` now equals `solver-v4.cpp` / `solver-next.cpp` byte-for-byte. `bin/solver` and `bin/solver-check` are the corresponding previously validated release and sanitizer binaries. Source hashes and official/local status are in `VERSIONS.json`.

Main suite: 26/26 valid, officially cross-checked. The finalist comparison favored v4 in all eight cases: 400.2885370922 versus 395.3250959349 for `user-optimized-dp.cpp`. Preserve `user-submitted.cpp` as the strongest source with a known actual official result (853.2147969104). V4 has not been submitted by this agent and no official score is claimed.

The next experimental source is `solver-scattered.cpp`, which generalizes the independent candidate's window DP to mixed/scattered selected positions and targets weak edges. This source is **not yet validated or promoted**. The user's DP derivative has already passed exhaustive small scattered/mixed-slot tests; the generalized independent implementation still needs its own validation and comparisons.

## 9 December: third official submission recorded

Submission 401357004: displayed 853.645, full-precision protocol total 853.6489787927; 25/25 OK, maximum 4421 ms. Source `user-submitted-3.cpp` and exact evidence in `results/official-submission-3/`. This replaces submission 401356167 as the strongest known official result. The change is +0.432 displayed / +0.4341818823 full precision, with 12 improved tests, 12 regressions, and one tie. One randomized run does not establish the causal effect of added block descent. Rounding each per-test score to three decimals reproduces all three displayed totals. V4 remains locally validated, with no official result attributed to it. Scattered-DP candidate passed 154 validation checks (24 exhaustive tiny cases and 10 sanitizer cases); benchmark comparison remains pending.

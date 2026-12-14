# V7 development — 10 December 2026

Target: 900+. Latest supplied official result: v6 revision 2, submission 401518225, 881.081 displayed points (881.0820058970 full precision). All 25 tests OK; 24 improvements and one tie versus v5. Maximum official time: 3984 ms. Screenshot/protocol/source: `results/official-v6/`.

## Work in progress

Testing wider beams and distant promising candidates. Previous v6 scans the next 12–24 positions; the global variant occasionally scans farther while evaluating only agents ranked among the best successors/predecessors of the fixed endpoint. A compact variant stores each beam permutation in 16-bit identifiers to reduce copying. All proposed routes still undergo precedence, interval and exact-budget checks.

- `solver-v7-global.cpp`: distant-candidate implementation; 154 checks passed.
- `solver-v7-compact.cpp`: compact order storage and configurable beam width; currently in pilot comparisons.
- `v7_tuning.py`: full-budget comparison of v6, width 512, width 1024, guided width 512, guided width 256.
- `results/v7-global-checks/verification.json`: correctness evidence and binary hashes.
- `results/v7-pilot/`: source snapshots, settings/hashes, incremental per-run reports, raw outputs and diagnostic logs. `summary.json` appears only after completion.
- `make_v7_holdout.py`: reproducible fresh-case generator, not yet run.

No v7 release has been selected or submitted. Further checks depend on pilot results. The 900 target has not been reached.

## Local storage

Everything for this work is under `/Users/mac/Desktop/codeforces-2291A-multi-agent-routing`. Source variants are in the project root; executables in `bin/`; generated inputs/witnesses in `benchmarks/`; test outputs, metrics, screenshots and logs in `results/`; final submission files/manifests in `releases/`. `VERSIONS.json` maps known submissions and source identities. `RESULTS.md`, `PROGRESS.md`, and `optimization-notes.md` retain outcomes and explanations. No external submission was made by the agent.

## First pilot complete

Seven-case full-budget totals: v6 322.7264177933; compact width512 without global candidates 323.1396030161; width1024 322.7948222235; guided512 322.9537917423; guided256 323.1334426067. All 35 outputs valid. The 1024-state setting did not improve consistently. Testing a faster 512-state implementation: partition candidates before sorting survivors, and use a concave-log upper bound to avoid expensive full-score comparisons that cannot improve the incumbent. A longer finishing allocation is also being compared while retaining the same total deadline.

## Candidate-selection and time-allocation pilot

Six-case totals: compact512 240.9362945233, partitioned-selection fast512 241.1624145367, fast-long (3.1-second finishing reserve) 241.2028597989. All 18 outputs valid. Despite the score gains, proposal throughput did not improve consistently, so the partitioning change is not being treated as an established speedup. A separate pilot retains partial_sort while using the safe log-score upper bound and compares three-agent with four-agent groups. Sources, settings and complete output reports are local under `results/v7-fast-pilot/` and `results/v7-kernel-pilot/`. Fresh holdout inputs are now saved in `benchmarks/v7-holdout/` and have not yet been used for selection.

## Four-agent group pilot

Four-case totals: compact3 150.3859367032, score-bound3 150.3000740355, score-bound4 150.6357647190. Four-agent groups improved all four cases over compact3. Keeping partial_sort and adding the score bound changed proposal rates by approximately 0.99–1.06x in this run; the partition-based selector was not a consistent speedup. A final horizon comparison tests a fixed 36-position range against the original cycling 12–24 range, both at width512 and maximum group length4. All variants and outputs are stored under the project folder.

## Frozen v7 candidate

The final horizon pilot gained +0.2868330049 across four cases with fixed horizon36: improvements on the 400-agent cluster and 500-agent window cases, regressions on the smaller 300-agent dense and 350-agent mixed-output cases. Selected an instance-size rule before fresh validation: horizon36 for N >= 400, otherwise the original cycling 12–24 range. Final candidate uses compact 16-bit orders, beam width512, maximum block length4, partial_sort, and the log-score upper bound. Global candidate passes and the longer finishing allocation are omitted. Total deadline remains 4.45 seconds, finishing reserve 2.5 seconds.

Source: `solver-v7.cpp`, SHA-256 `d72c46dcb3968b6c329dd8ccaeaa2e28bcbc33315724e38e7623bcdd142c855f`. This source is frozen for final tests. A new sanitizer build and the 154-check suite are running before the two-seed fresh holdout comparison against official v6. No v7 official score exists yet.

## First frozen candidate validation and risk regression

Nine fresh cases × two seeds: +0.9394540280 versus v6, 13 wins/5 losses, all 36 outputs valid. The 500-agent gain/risk-conflict instance regressed on both seeds. This suite is now development evidence for a follow-up allocation change, not an untouched final holdout for that change.

Testing an analytical allocation rule: compare edge-gain standard deviation divided by current Q+G with 0.002 times edge-risk standard deviation. If risk variation exceeds gain variation by 2x, use the smaller width256/group3/12–24-position beam; otherwise retain width512/group4 and the larger-instance horizon36. The rule uses instance data, not test identifiers. Pilot comparison is under `results/v7-adaptive-pilot/`; a separate new final holdout generator is saved as `make_v7_final_holdout.py` and will run only after selection.

## Final holdout and release (Claude session, 10 Dec 10:45)

Untouched final holdout (`benchmarks/v7-final-holdout/`, 8 cases, seeds 61417 and 73991): v6 686.6792068125, v7 687.4763414272, **+0.7971346147**, 10 wins / 2 ties / 4 losses, all 32 outputs valid. Losses: 175-tight (one seed), 420-windows (one seed), 450-risk-conflict (both seeds, small). Max wall 4.785 s on a first launch (solver timer 4.42 s).

Released: `releases/v7/submission.cpp` = `solver-v7.cpp`, SHA-256 `5c48b7375b68a115bd96cc6be2cff9793eaed715b898685b7096a8ad793241f6`. Builds clean under C++23 -pedantic; samples match. Copied to the clipboard for submission. Official score pending.

## Exact release audit on continuation

Rebuilt `releases/v7/submission.cpp` with C++23 warnings enabled and with ASan/UBSan + LOCAL_CHECK. The exact release passed 154 checks, six beam-direction checks at group lengths 2/3/4, two quality extremes, three numeric extremes, four exact budgets, six budget-stress cases, and both samples. Revalidated all 32 saved final-holdout outputs. Reports are under `results/v7-resume-audit/` and `results/v7-resume-audit-edges/`. `solver.cpp` now matches the v7 release. Official v7 score remains pending.

# Search for a verified 913+ general solver

Started 2026-12-15. Status: **913+ not verified; no candidate promoted.**

The target is an official score, not a sum on synthetic instances. A local improvement cannot guarantee 913 on unknown tests. All measurements below must distinguish fixed-work experiments, equal-time experiments, and official results.

## Starting evidence

- `STATE_15DEC.md` records best official 911.005 with per-test settings and a general solver level around 908.7–909.5.
- `claude-v8/spx/REPORT.md` records no reliable sparse-family improvement and no candidate produced.
- The final 15:10 entry in `claude-v8/FINDINGS.md` retracts the interpretation that local saturation proves global optimality. Stronger competitors suggest room, but their results do not establish our achievable score.
- `README.md` and some checkpoints are older than the current status. Names such as codex-920/codex-925 are experiment names, not achieved scores.
- Existing reverse search, local polishing, fragment locking, crossover, static forced-cost bounds, and exact residual assignment experiments were reviewed before choosing new work.

## Experiment 1: residual temporal compatibility

The current beam builds future-link lists using static position intervals and static precedence reachability. At a partial prefix, an unplaced vertex cannot occur before all of its remaining ancestors, and cannot occur after all of its remaining descendants. These residual cardinalities can tighten future-link compatibility as the search progresses.

Prototype: periodically estimate residual earliest/latest positions from representative beam states, rebuild the future-link lists, and retain the existing exact feasibility and final objective checks. This changes ranking only. The sampled bounds are heuristic across different states and are not claimed to be admissible bounds for every state.

First compare at fixed beam width, then at equal CPU budget if quality warrants it. Every output is checked with the supplied C++ scorer and the independent Python judge.

## Promotion requirements

1. Valid outputs under both judges.
2. Gains survive fresh instances and repeated paired runs at the judge-equivalent local budget.
3. A complete source with no per-test result table and a recorded hash.
4. An official result of at least 913 before calling the target achieved. Until then, the score is unverified.

## Results

### Temporal compatibility: rejected on holdout

| Set | Width | Control total | Position-only total | Ancestor-count total |
|---|---:|---:|---:|---:|
| 6 existing cases | 1000 | 246.594399 | 246.801847 | 246.795499 |
| 11 existing cases | 4000 | 422.378595 | 422.644211 | 422.639389 |
| 12 fresh link matrices | 4000 | 547.531788 | 547.120278 | 546.999528 |

The apparent existing-case gain reversed on fresh data. Position-only filtering lost 0.411510 total points; ancestor-count filtering lost 0.532260. All 87 outputs across these three sets passed both judges. Fixed-width runs are deterministic quality comparisons, not equal-time release comparisons. No full-solver integration is justified.

Holdout limitation: the 12 cases have fresh IID collaboration/risk matrices on three frozen feasible dense constraint/cost skeletons (four seeds each). They are independent matrices, not 12 independent families or new hidden-test evidence. Generation and reference commands are in `make_holdout.py`.

Raw results: `temporal-pilot/`, `temporal-wide/`, `temporal-holdout/`.

### Free endpoint in outgoing-link estimate: rejected

Tested removing the weakest eligible sink-row contribution from the outgoing relaxation, including changes caused by consuming a proposed successor. At width 1500 on six existing cases, control total was 247.132209; endpoint correction was 246.870623 (-0.261586), and endpoint plus temporal filtering was 246.981162 (-0.151047). CPU rose from 3.25 seconds aggregate to 4.90–5.10 seconds. All 18 outputs passed both judges. This implementation is unsuitable on both quality and runtime.

Raw results: `endpoint-pilot/`. Mode bit 8 enables this correction; low mode bits select temporal filtering.

### Incumbent-preserving corridor search: no release-sized gain

Earlier `claude-v8/prec/cdp.cpp` work reported that capped discrepancy-3 DP pruned the incumbent, making that capped result inconclusive. New `corridor.cpp` keeps an incumbent-compatible state at every depth and ranks states by an explicitly completed reference order. It tracks exact token-cost and link deltas for moving a remaining agent to the next prefix position. An optional optimistic credit for temporary shortcut links tests whether this helps cross a local-search barrier. Final acceptance uses the actual nonlinear score and full feasibility.

The first nine runs (three dense cases, three credit weights, width 800, discrepancy 4, up to two passes) found +0.003112% on f01 and no improvement on f02/f14. All outputs passed both judges; extra compute was 0.66–1.96 seconds per run, beyond the time spent obtaining the reference.

At width 8000 and discrepancy 8, the best gains were f01 +0.058648%, f02 +0.020246%, and f14 unchanged. The six runs took 14.1–42.7 CPU seconds each, in addition to the baseline solve. The gains do not justify contest-budget integration. These capped searches do not prove local or global optimality.

On four sparse cases at width 2000/discrepancy 6, the best gains were mirror7/t10 +0.007150%, mirror7/t23 unchanged, sp2/gs10a_.05 +0.111924%, and sp2/gs23a_.05 +0.037252%. The eight runs took 5.5–25.4 CPU seconds each. Best-of across settings is reported only as offline headroom, not an achievable one-run policy.

Arithmetic/implementation checks: 48 sanitizer-backed runs on 12 seven-agent instances, including 332 exhaustively enumerated feasible orders. Every generated transition in the audited build was independently reconstructed to check token cost, gain, risk, shortcut credit, and optional perturbation sums. Without perturbation, full-width results retained a solution at least as good as the best tangent-objective solution (or the original route). Every reported output passed the supplied scorer and independent Python judge. The refreshed 48-run audit also passed with the window-violation penalty enabled, independently checking every provisional completion’s violation distance.

Raw results: `corridor-pilot/`, `corridor-wide/`, `corridor-sparse/`, `corridor-check/`.

### Perturbed corridor search: no useful gain so far

To test whether strict improvement acceptance was trapping the new search, added fixed random edge perturbations per pass, permitted worse working references, and retained the best feasible true-score route separately. Twelve passes with noise of 2 collaboration units, width 600/discrepancy 6, gave f01 unchanged, f14 +0.024665%, and sparse gs10a unchanged. Runtime was 8.7–19.8 CPU seconds, additional to reference generation. The references were freshly generated for this test, so these gains must not be directly subtracted from the earlier corridor gains.

Stronger perturbation and a provisional-window-violation penalty are under test on those same frozen references. The penalty affects ranking only; output feasibility remains exact.

Raw results: `corridor-noise2/`, `corridor-escape/`.


## Reproduction

Run from the repository root:

```sh
python3 experiments/codex-913/build_temporal.py
clang++ -std=c++17 -O2 experiments/codex-913/beam_probe.cpp -o experiments/codex-913/beam_probe_v2
python3 experiments/codex-913/run_temporal.py --binary beam_probe_v2 --tag temporal-reproduction --width 4000 --cases f01 f02 f04 f05 f08 f11 f12 f14 f18 f21 f25
clang++ -std=c++17 -O2 experiments/codex-913/corridor.cpp -o experiments/codex-913/corridor
python3 experiments/codex-913/run_corridor.py --tag corridor-reproduction
clang++ -std=c++17 -O1 -g -fsanitize=address,undefined -DCORRIDOR_AUDIT experiments/codex-913/corridor.cpp -o experiments/codex-913/corridor_audit
CORRIDOR_WINDOW=20 python3 experiments/codex-913/check_corridor.py
python3 experiments/codex-913/summarize.py
```

Use `make_holdout.py` to recreate the fresh-matrix inputs. Saved reference outputs and raw JSON reports preserve the actual runs; regenerating time-limited references can change their score. CPU timings on this shared machine are indicative only. Fixed-width comparisons establish search quality on these inputs, not judge speed.

## Current conclusion

No tested change supports a 913+ prediction, let alone a guaranteed score. The best measured corridor gain is about 0.112% on one sparse copy with substantial extra compute. Temporal filtering failed fresh-instance validation. Endpoint correction lost both quality and speed. No submission source has been promoted and this investigation has made no Codeforces submissions.

The numerical target remains unresolved. This report is evidence of unsuccessful and small-gain experiments, not a claim that the existing solver is globally optimal or that 913 is impossible. A future promotion needs a substantially stronger general method and an actual official result; rerunning these same settings is not supported by the evidence.

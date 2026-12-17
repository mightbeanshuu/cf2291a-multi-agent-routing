# Search for a verified 913+ general solver

Started 2026-12-15; updated 2026-12-17. Status: **913+ not verified; no candidate promoted.**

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

### Free endpoint in outgoing-link estimate: original prototype superseded

Tested removing the weakest eligible sink-row contribution from the outgoing relaxation, including changes caused by consuming a proposed successor. At width 1500 on six existing cases, control total was 247.132209; endpoint correction was 246.870623 (-0.261586), and endpoint plus temporal filtering was 246.981162 (-0.151047). CPU rose from 3.25 seconds aggregate to 4.90–5.10 seconds. All 18 outputs passed both judges. This implementation is unsuitable on both quality and runtime. **17 December correction:** a direct arithmetic audit later found that the sink-update shortcut mishandles increasing fallback values. These original measurements establish only that this prototype lost, not that a correctly implemented endpoint model loses. The frozen original source is retained for reproduction; the corrected implementation is in `continuation_beam.h`, described below.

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

Completed nine stronger-perturbation/window-penalty runs on the same references. Noise 8 found no gain on any of the three cases, with or without a 20-unit window penalty. Without noise, the penalty recovered only the existing +0.024665% f14 improvement; the other two cases were unchanged. All nine outputs passed both judges. No candidate was promoted.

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


## 17 December continuation: delayed pruning

New repository evidence (`claude-v8/basin/REPORT.md` and `claude-v8/gap2/REPORT.md`) corrects the earlier time-scaling interpretation: release builds cap beam time even when ROUTE_SECONDS is increased. The old long-run observations therefore do not prove the beam had converged. Genuinely uncapped runs found more headroom, especially on sparse inputs, but at impractical time budgets.

Testing alternating beam widths: narrow and wide layers average the same nominal width as the control, with ratios 3:1 and both parity choices. This tests whether keeping alternatives through one extra decision helps paths survive transient ranking errors. Allocation uses the wide capacity throughout, so memory usage differs; actual CPU and generated proposal counts are recorded rather than assuming exactly equal work. These are fixed-width research probes, not submission candidates.

Source/build: `build_delayed.py`, `delayed_probe.cpp`, `delayed_beam.h`; harness: `run_delayed.py`.

At nominal width 3000 (alternating 1500/4500), the eight-case pilot gave mean relative changes +0.0026% for phase 0 and +0.0636% for phase 1. Phase 1 used 8.7% more CPU and its apparent gain was concentrated on f25. On the twelve fresh link matrices, both schedules lost: phase 0 -0.0727%, phase 1 -0.1013%; each won only 3/12 cases. Aggregate scores were control 547.082196, phase 0 546.701471, phase 1 546.531340. CPU totals were 11.92, 11.22, and 12.67 seconds, respectively. Reject delayed pruning; no equal-time integration is justified by this evidence.

All 60 outputs passed both scorers. The disabled-feature control was byte-identical to the original probe on f01. Both alternating phases also passed ASan/UBSan at width 128. Raw results: `delayed-pilot/`, `delayed-holdout/`, `delayed-check/`.

## 17 December continuation: prefix endpoint in future-link estimates

Initial hypothesis: the residual incoming/outgoing estimates remove a newly placed vertex from the future graph, although this vertex remains the source of the next route edge. Tested adding its best residual outgoing edge (mode 1), also adding its possible contribution to incoming maxima (mode 3), and combining both with the free-sink correction (mode 7). **The hypothesis was incorrect:** although the stored child sums exclude that vertex, the candidate-ranking delta already preserves its endpoint role. Modes 1/3 therefore double-count endpoint terms. Their measurements remain useful negative evidence, not fixes to a production omission. Existing bands, regret penalties, truncated candidate lists, and extrapolated fallback values also mean this is not an admissible mathematical upper bound.

Compared at width 1000 on the same eight existing cases, including a disabled-feature control. Source/build: `build_continuation.py`, `continuation_beam.h`, `continuation_probe.cpp`; harness: `run_continuation.py`.

| Set | Control total | Outgoing only (1) | Outgoing + incoming (3) |
|---|---:|---:|---:|
| 8 existing cases, width 1000 | 292.886770 | 292.887100 | 292.880580 |
| 12 fresh matrices, width 1000 | 545.931012 | 546.021910 | Not run |
| 4 sparse copies, width 3000 | 142.611388 | 142.436271 | 142.457384 |

Outgoing-only gained just +0.0145% mean on the fresh matrices, with 5/12 wins and 25.6% more CPU. On the sparse copies modes 1/3 lost -0.1285%/-0.1262% mean and used substantially more CPU. No integration is justified.

The initial mode-7 sink correction failed direct recomputation on a seven-agent instance. Auction-adjusted outgoing rows can fall back to a value greater than their previous best; the original shortcut only accounted for decreases. This affects mode 7 and the earlier endpoint experiment, not modes 1/3. The corrected code groups sink rows by their best target and accounts for both increases and decreases. The old raw mode-7 measurements are marked `sink-group-v0` and must not be used as evidence for the corrected model.

The corrected evaluator passed 48 ASan/UBSan runs across 12 tiny instances (modes 1/3/4/7). Every proposed correction and the original endpoint-ranking identity were checked against direct recomputation of all remaining incoming/outgoing candidates, and every output passed both judges. A disabled-feature control on f01 was byte-identical to the original probe. On the 12 fresh matrices, corrected mode 7 scored 545.550885 versus control 545.931012, a mean relative loss of -0.0747%, with 5/12 wins. Aggregate CPU was 19.36 versus 4.90 seconds on the shared machine. This rejects the corrected combined model for dense integration.

On four sparse copies at width 3000, corrected mode 7 gained +0.1724% mean (3/4 wins; score totals 142.611388 → 142.862329), but CPU increased from 6.28 to 39.97 seconds. This is offline headroom only, and the endpoint double counting means it does not validate the motivating hypothesis. No release candidate is justified.

The candidate-ranking identity explains the result. If `A` is the parent incoming estimate and `O` its outgoing estimate, the ranker subtracts the candidate's incoming maximum, its auction price, and the losses from consuming it as a destination. It does not subtract its outgoing row or the incoming losses from removing it as a source. Therefore `A + O - q * G[t]` already estimates a future path beginning at the candidate endpoint, up to quantization. Added an independent reconstruction of this identity to the tiny-instance audit.

Mode 4 tests only the corrected free-sink subtraction. On the twelve fresh dense matrices it scored 545.920605 versus control 545.931012, a mean relative change of -0.0052% (6/12 wins), using 19.05 versus 6.20 CPU seconds. On four sparse copies it scored 142.690886 versus 142.611388, +0.0560% mean with 2/4 wins, using 45.52 versus 9.82 CPU seconds. These results do not justify integration: effectively flat dense quality and a small, inconsistent sparse gain at over four times the CPU cost. These are fixed-width probes, not equal-time release gains.

Raw results: `continuation-pilot/`, `continuation-holdout/`, `continuation-sparse/`, `continuation-fixed-holdout/`, `continuation-fixed-sparse/`, `sink-fixed-holdout/`, `sink-fixed-sparse/`, `continuation-check/`.

End-of-run status: all experiments described here are complete. The 913+ target remains unmet. The continuation produced two rejected search changes, a corrected experimental arithmetic bug, and a verified explanation of the existing endpoint ranking. No production release or official submission was created. `checkpoint.json` records report counts, validity, superseded measurements, and current source hashes.

Reproduce the new experiments from the repository root:

```sh
python3 experiments/codex-913/build_delayed.py
clang++ -std=c++17 -O2 experiments/codex-913/delayed_probe.cpp -o experiments/codex-913/delayed_probe
python3 experiments/codex-913/run_delayed.py --holdout
python3 experiments/codex-913/build_continuation.py
clang++ -std=c++17 -O2 experiments/codex-913/continuation_probe.cpp -o experiments/codex-913/continuation_probe
python3 experiments/codex-913/run_continuation.py --holdout --modes 0 7 --tag continuation-fixed-holdout
python3 experiments/codex-913/run_continuation.py --sparse --width 3000 --modes 0 7 --tag continuation-fixed-sparse
python3 experiments/codex-913/run_continuation.py --holdout --modes 0 4 --tag sink-fixed-holdout
python3 experiments/codex-913/run_continuation.py --sparse --width 3000 --modes 0 4 --tag sink-fixed-sparse
clang++ -std=c++17 -O1 -g -fsanitize=address,undefined -DCONT_AUDIT experiments/codex-913/continuation_probe.cpp -o experiments/codex-913/continuation_audit
python3 experiments/codex-913/check_continuation.py
python3 experiments/codex-913/summarize.py
```

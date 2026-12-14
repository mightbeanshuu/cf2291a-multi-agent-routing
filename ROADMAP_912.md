# Roadmap to 912+ — evidence and execution gates

Updated 14 December 2026. **Verified baseline: 910.890. Target: at least 912.000. Gap: 1.110 points (about 0.122%).**

There is no verified sure-shot route to 912 yet. Other entrants have exceeded 912, so the target is achievable; their results do not prove that our proposed changes will do so. This document is an executable research plan, not a promised score.

## 1. What is already secured

Codeforces API submission **402094755**, problem 2291A, reports **910.89 points**, **25 passed tests**, **4,734 ms**, and **100,368,384 bytes**. The optimization verdict is `PARTIAL`, not a failed correctness result. The API was fetched independently on 14 December.

- Ready source: [releases/T16-verified/submission.cpp](releases/T16-verified/submission.cpp).
- Original release: [releases/T16/submission.cpp](releases/T16/submission.cpp).
- SHA-256: `129a9dd0868580eab4155af2ddb2034fda7e3b029e25052c3089381fac67c2b3`.
- Official API evidence: [results/T16-audit/official-submission.json](results/T16-audit/official-submission.json).
- Source attribution and checks: [results/T16-audit/manifest.json](results/T16-audit/manifest.json), [local-checks.json](results/T16-audit/local-checks.json).
- Public record: https://codeforces.com/contest/2291/submission/402094755.

The local release is attributed to that submission by the project's submission log and release records. Its body matches the harvest source exactly; only the header differs. We did not download the submitted source from Codeforces. The public HTML scrape redirected to general site content and is not used as score evidence.

The exact saved source compiled locally and passed both judges on two samples plus dense, sparse-with-precedence, and clustered cases. Maximum measured local CPU: 4.734193 s. These five smoke checks supplement the official 25-test result; they are not an exhaustive correctness proof.

T17 has official runs of 910.380 and 910.827 in the saved records. Its predicted clean-run score around 910.98 is **not** a verified replacement for T16's best result.

This is a preliminary 25-test score. T16 includes instance-specific search settings selected from previous runs. Their gains are not evidence of equivalent gains on the fresh final tests.

## 2. What the remaining gap requires

Do not add local benchmark totals to 910.890. Local instances differ from the official tests. Do not add gains from overlapping methods or compare a lucky candidate run with an unlucky baseline.

The latest headroom study estimates **0.6–1.0 further points** from the existing beam above the current table. This is an empirical estimate, not a mathematical upper bound. Even that optimistic range gives **911.49–911.89**, so harvesting alone is not a dependable plan for 912.

The sparse official tests #10/#23 currently contribute about 73.34 points together. Closing the entire 1.110 gap there would require about **1.51% relative improvement**. The saved large-compute study finds roughly 1% sparse headroom, before charging its runtime. Therefore a modest sparse gain is useful but cannot be advertised as enough by itself.

Evidence: [gap report](claude-v8/gap/REPORT.md), [current roadmap analysis](claude-v8/ROADMAP_915.md), [official experiment history](SUBMISSIONS.md).

## 3. Ordered work plan

### A. Freeze the baseline and make comparisons faithful — first

1. Keep the verified T16 source immutable. Every candidate gets a separate source, hash, binary, and result directory.
2. For algorithm experiments, use an unpinned version of the same current engine on fresh inputs; test-specific table entries must not make the control unfair.
3. Preserve the official 4.75-second internal schedule when emulating a slower judge. Scale the measured clock, including the same timer behavior in both builds. Merely setting `ROUTE_SECONDS=1.85` changes the proportions of the hardcoded stage budgets.
4. Recheck the speed calibration for the **current** engine/compiler. The earlier 2.59× ratio was measured for an older build; it is not a permanent hardware constant.
5. Use alternating sequential baseline/candidate pairs, explicit seeds, both scoring implementations, and saved CPU/memory telemetry. Report fixed-work results separately from fixed-time results.

Existing clock-scaled harness examples: [build_scaled.py](experiments/codex-918/build_scaled.py), [full_compare.py](experiments/codex-918/full_compare.py). These are older-engine experiment harnesses, not the current T16 release.

### B. Main new experiment: a cheap approximation of the strong residual evaluator

**Hypothesis, not a measured gain:** the expensive residual-assignment evaluator recognizes good sparse tails better than the current cheap guide; a compact approximation might retain that discrimination without its runtime cost.

Why this is the next test: [why/LOG.md](claude-v8/why/LOG.md) records an improved sparse route that is pruned early, and residual-assignment prediction correlations around .95–.99 versus about .61 for static lists. However, the exact-assignment tail beam was roughly 50× more expensive per state and lost to ordinary tail re-solving at equal CPU. Do **not** port that slow implementation unchanged.

Concrete experiment:

1. On faithful sparse-with-precedence instances, capture states immediately above and below the actual pruning cutoff, including early depths where the good route is first discarded. Label them offline with the expensive residual evaluator and checked completions.
2. Split train/validation/holdout by **whole generated instance**. Prefixes from one instance must not cross splits. Keep the final holdout unopened during feature and coefficient selection.
3. Fit a small pairwise ranking correction to the *error of the existing score*. Limit it to cheap features already available or incrementally maintainable: remaining-link margins, successor competition, deadline slack, outstanding inversion cost, and depth. The task is cutoff discrimination, not merely a higher overall correlation.
4. Apply the correction only to a modest shortlist after ordinary proposal generation. Measure the cost of expanding that shortlist. Do not add expensive work to every generated proposal.
5. Compare against the unchanged engine, a zero-correction build with identical overhead, and the expensive oracle. Measure whether better states survive and whether completed true scores improve.
6. Discard the hypothesis if improved offline ranking does not produce an equal-time route improvement on independent instances.

**Novelty check before coding:** [learn/REPORT.md](claude-v8/learn/REPORT.md) already tested ridge regression on 45 features with forced-completion labels; [roll/LOG.md](claude-v8/roll/LOG.md) already rejected rollout reranking; [why/LOG.md](claude-v8/why/LOG.md) rejected direct exact-assignment tails at equal CPU. The proposed distinction is assignment-residual/cutoff training plus cheap shortlist evaluation. If inspection shows this was already tried equivalently, do not relabel it as new.

Pilot gate: positive paired results on at least eight faithful unseen sparse instances, with an initial practical target of ≥0.3% relative family gain at equal emulated judge time. This threshold is a **go/no-go target**, not a prediction or enough points to reach 912 alone. If it passes, test a separately trained/gated correction on ordinary windowed families; do not assume transfer.

### C. Secondary experiment: audit the small backup-link gain on the current engine

The earlier c918 implementation discounts the best lookahead link toward backup links. It changes preprocessing rather than adding work to every proposal.

Measured against the older baseline:

| Comparison | Aggregate local gain | Pairs |
|---|---:|---:|
| Full 4.75 local CPU budget, initial cases | +0.080406 | 12 |
| Newly randomized holdout, 4.75 local CPU budget | +0.140988 | 10 |
| Shortened 1.85-second limit, altered stage proportions | +0.063021 | 10 |
| Fixed width 5000 | +0.055369 | 10 |

These are small, noisy results, not official points. Port only the minimal formula to a separate current-engine branch, then use faithful clock scaling and a new holdout. Reject it if the paired gain disappears. Do not preserve it merely because older tests were positive.

Artifacts: [c918 manifest](experiments/codex-918/manifest.json), [full result](results/c918-smooth-full/summary.json), [holdout](results/c918-smooth-holdout/summary.json), [fixed-width result](results/c918-fixed/summary.json).

### D. Collect existing improvements only as a secondary track

Reconcile newer table settings with exact source identities and observed per-test results. A clean T17 rerun or a later table may establish a small improvement over T16, but neither is presently evidence for 912. A table result below 912 remains below target.

Keep this track separate from the algorithm experiment: a better table on the fixed preliminary inputs is not proof of general algorithm improvement. This roadmap does not itself submit anything or change the clipboard.

## 4. Validation and promotion gates

- Freeze settings before the final holdout. Use at least 20 new instances across the affected families and three seeded paired runs where applicable. Summarize uncertainty by instance, not by treating correlated repeats as independent instances.
- Verify every output with the official local scorer and independent judge. Run targeted sanitizer checks and exact small-instance/budget tests for changed code paths.
- Validate maximum-size cases and memory within 256 MB. Keep a runtime margin below five seconds; faster average time is insufficient if a worst case exceeds the limit.
- Attribute claimed gains to the exact source hash. Preserve per-test score/runtime records for official trials and distinguish a reproducible improvement from timing variation.
- **912 is achieved only when an official result for the identified candidate actually reports ≥912.000, passes all 25 preliminary tests, and stays within the runtime limit.** Repeat verification is preferable before calling it reliable. A forecast, local score sum, or best-per-test collage is not completion.

## 5. Closed approaches: do not repeat without a materially new hypothesis

Wider beams alone; generic beam/diversity/auction knob sweeps; adding extra time after the beam's own cap; direct residual-assignment tails; forward/backward tail mixing; simple insertion construction; unchanged SA/ILS/chain-SA; EAX/GPX/union-link recombination; small-window DP; arbitrary small reinsertion; route-rank blending; cycle corrections; weak-link penalties; broad backbone repair.

Why: [rank2](claude-v8/rank2/REPORT.md), [ILS](claude-v8/ils2/REPORT.md), [recombination](claude-v8/eax/REPORT_recomb.md), [chain SA](claude-v8/chain/REPORT.md), [c918 experiments](experiments/codex-918/manifest.json). Some produced small gains; none established the required improvement under the same budget.

## 6. Immediate next deliverables

1. `experiments/roadmap-912/BASELINE.json`: frozen current engine, compiler, timing calibration, family mapping and hashes.
2. `experiments/roadmap-912/ranking-data/`: instance-separated cutoff labels and controlled feature definitions.
3. `results/roadmap-912-pilot/report.json`: paired true scores, evaluator overhead and pass/fail decision for experiment B.
4. If B passes, a frozen candidate and unopened-holdout report; otherwise a precise failure record and a new hypothesis grounded in its counterexamples.

Items 1–4 are planned, not already completed. The baseline status helper is ready now:

```sh
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
python3 experiments/roadmap-912/status.py
```

**Current honest status: 910+ verified; 912+ unverified. The next action is experiment B's novelty audit and data specification, not another blind parameter sweep.**

# Continuation toward 910+/912+

Official protocol supplied by user: 905.315 displayed (905.3160789328 full precision), 25/25 OK, maximum 4750 ms. Saved in results/official-v14-c920/.

The shared folder progressed during this work. Baseline started at v14m (906.141 official); latest shared v14s3 reached 907.236, with v14s4 an equivalent faster successor. Scores are from local recorded protocols/findings. No 910+ result is established.

All new experiments and outputs are retained. The following are pilots, not release claims:

- `dynamic`: 32 saved runs, 32 valid; report `results/c912-dynamic-pilot/report.json`.
- `reference`: 35 saved runs, 35 valid; report `results/c912-reference-pilot/report.json`.
- `rollout`: 28 saved runs, 28 valid; report `results/c912-rollout-pilot/report.json`.
- `tail`: 21 saved runs, 21 valid; report `results/c912-tail-pilot/report.json`.
- `joint`: 28 saved runs, 28 valid; report `results/c912-joint-pilot/report.json`.
- `twoended`: 28 saved runs, 28 valid; report `results/c912-twoended-pilot/report.json`.
- `reinsert`: 21 saved runs, 21 valid; report `results/c912-reinsert-pilot/report.json`.
- `mandatory`: 40 saved runs, 40 valid; report `results/c912-mandatory-pilot/report.json`.
- `noise`: 49 saved runs, 49 valid; report `results/c912-noise-pilot/report.json`.
- `float`: 14 saved runs, 14 valid; report `results/c912-float-pilot/report.json`.

Rejected as main search: dynamic adjacency cost (no aggregate gain), reference-node potentials (large loss), reference rollout (tiny gain at ~2x runtime), compatible triples (loss at 3–4x runtime), two-ended beam (loss), arbitrary-subset reinsertion (tiny gains), noisy node potentials (mostly losses).

Remaining candidates: (1) forced inversion cost from the combined window/DAG closure, applied to later beam rounds; (2) float proposal-ranking keys on the latest speed implementation. Complete candidate orders always undergo full-cost and true-score evaluation.

Independent forced-cost oracle: 32 instances, 1,362 feasible orders, 9,534 prefix bounds; all passed. Full-budget bound comparison is running. Fresh holdout was generated before results were observed: benchmarks/c912-fresh/.

Source hashes:

- `experiments/codex-912/baseline.cpp`: `c8178c2b34bedc8765bc47e500b3854eff02607dd19bcdcd04a11622ce1b07ad`
- `experiments/codex-912/speed-latest.cpp`: `f3c28a62d6658e3cb3b50cf91f37a1cdfb9e50de7fadbd6b0012a2d1ee84ea0f`
- `solver-c912-bound.cpp`: `fdcb34c4b9c66750d1372fc0b21cc84b534831fc14c823684ad289dd1eb14e2d`
- `solver-c912-float.cpp`: `bc73929d55fbdfbc09e997193db4f0b94046086ba1d4f6f7494cdcd13bed5aa1`

## Full-budget updates

Forced-cost candidate vs v14m: 16 pairs, +0.174289 aggregate, 5 wins / 3 ties / 8 losses. All 32 outputs valid. The total is dominated by one sparse-case gain; this is insufficient evidence to promote it.

Float ranking-key pilot at fixed width 3000: +0.556507 over 7 cases, mean CPU ratio 0.8341. This includes earlier speed improvements; the incremental float benefit is being isolated against the latest v14s4. Full-budget results are in results/c912-float-full/. All feasibility and final-score calculations remain in integer/double precision.

Full-budget compact-key candidate vs the latest v14s4: 18 pairs, +0.187003 local points; 8 wins, 3 ties, 7 losses; all 36 outputs valid. This is inconclusive on its own. Source is frozen for 24 more comparisons on 12 fresh cases (including 2 fresh clustered instances); report results/c912-final-fresh/.

## Selection

Fresh compact-key comparison: 24 pairs on 12 new instances, **-0.096703** aggregate; 7 wins / 7 ties / 10 losses. All 48 outputs valid. Combined with the prior +0.187003 on 18 pairs, this does not establish a reproducible gain. No experimental heuristic or ranking change is promoted.

Selected source for verification and clipboard: **releases/v14s3/submission.cpp**, exact source of the recorded 907.236 result (repeat 906.914). It already incorporates the faster beam and deadline checks. The selected source is 64,304 bytes, SHA-256 `45320d1665a23121213ab5ce304abaec8db8f6932394031f5153bdbc420106ae`. It will be packaged separately as a verified copy; this is not a claimed new algorithm or a 910+ result.

## Completed delivery

The exact v14s3 source passed 154 correctness checks and all 15 default-deadline audits; maximum child CPU 4.722777s. Packaged as `releases/v14s3-verified/submission.cpp`, copied to `solver.cpp`, and copied to the macOS clipboard with pbcopy (exit 0). The official score remains the recorded 907.236 / repeat 906.914; 910+/912+ was not achieved. No contest submission was made.

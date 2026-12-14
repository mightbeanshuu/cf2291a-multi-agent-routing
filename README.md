# Codeforces 2291A — Multi-Agent Collaboration Routing

Latest verified official result: **910.890**, submission **402094755**, 25 tests passed, maximum **4734 ms**. Ready source: **`releases/T16-verified/submission.cpp`** (byte-identical to `releases/T16/submission.cpp`). Official API evidence and the local audit are in `results/T16-audit/`. `solver.cpp` remains the earlier v14s3 source; use the T16 release explicitly for the verified 910+ version.

The requested plan for the next target is saved in **[ROADMAP_912.md](ROADMAP_912.md)**. **912+ is not yet verified.** The roadmap separates measured results, failed approaches, new hypotheses, and promotion gates. Earlier experiments are retained under `experiments/codex-912/`, `codex-915/`, and `codex-918/`.

## Run

```sh
cd ~/Desktop/codeforces-2291A-multi-agent-routing
make
./bin/solver < sample-1.in > results/sample-1.out
python3 local_judge.py sample-1.in results/sample-1.out
make check
make bench
```

A shorter benchmark or a different random seed:

```sh
python3 benchmark.py --seconds 0.4 --seed 42 --tag short-seed42
```

Use `--exe bin/solver-check` to benchmark the diagnostic build. This build recomputes accepted moves and runs address/undefined-behavior sanitizers; its runtime is not representative of the submission build. Environment variables `ROUTE_SECONDS` and `ROUTE_SEED` configure standalone local runs. Leave them unset for the default submission behavior.

## Files

- `solver.cpp`: current solver, with exact small-case enumeration and annealed relocation/swap/block search.
- `solver-v1.cpp`, `solver-v2.cpp`: development snapshots for comparison.
- `official_check.py`: official scorer adapter and agreement checks.
- `local_judge.py`: independent implementation of validity and scoring from the supplied statement. It is **not** the official scorer.
- `benchmark.py`: deterministic generators, execution timeout, judge integration, JSON/CSV reports.
- `verify.py`: exhaustive tiny-instance oracle, judge rejection cases, and sanitized delta checks.
- `RESEARCH.md`: cited research, derivations, implementation decisions, and limitations.
- `RESULTS.md`: measured score improvements, timing, correctness evidence, and limitations.
- `stress_budget.py`: six held-out constrained cases at the exact minimum-cost budget.
- `benchmarks/`: generated inputs and their known feasible `.witness` orders.
- `results/`: solver outputs, stderr telemetry, validation results, and versioned reports.
- `problem-understanding.md`, `optimization-notes.md`: explanation and formulas.
- `.firecrawl/`, `codeforces-page.json`: saved research sources and source-page extraction.
- `sample-*.in` / `sample-*.out`: official statement examples.

The process runner checks elapsed time and return code. It does not currently emulate Codeforces' 256 MB memory enforcement on macOS. Sanitizer builds require substantially more memory. These local cases are synthetic and do not reproduce hidden contest data. No leaderboard result or optimality claim follows from their scores.

The official archive was supplied from Downloads and is preserved as `problem-a-local_scorer.zip`. Its unmodified source is `files/local_scorer.cpp`; `make` builds `bin/local_scorer`. All new benchmarks cross-check the independent judge against this official binary. `results/official-crosscheck.json` records 51 matching historical and invalid-output checks. The earlier Cloudflare response is retained only as historical provenance.

Latest comparison: `results/finalist-comparison/report.json`; full v4 validation suite: `results/next-full/report.json`; official submitted protocols and source snapshots: `results/official-baseline/` `results/official-submission-2/`, and `results/official-submission-3/`.

Diagnostic upper bound: `make check-bound`, then `./bin/score_bound INSTANCE OUTPUT`. This reports score, a relaxed score upper bound, cost lower bound, gain, and risk. Fresh-distribution comparisons are recorded under `results/diverse-full/`.

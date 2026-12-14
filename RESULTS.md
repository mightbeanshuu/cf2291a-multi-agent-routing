# Local results — 8 December 2026

Historical baseline for the first benchmark below: `solver-v3.cpp`. Current candidate: `solver.cpp` (v4). Platform: local macOS, clang++, C++17, `-O2`. GNU C++23 is the intended Codeforces submission option; the code uses portable C++17 facilities.

## Recorded benchmark

The fixed 20-case development suite includes two supplied samples, four small generated cases, and seven scenario families at each of N=50 and N=500. Budgets and witnesses are saved with the generated inputs. This suite is not the official preliminary or final test set.

| Run | Valid cases | Total score |
| --- | ---: | ---: |
| Initial EDF schedules | 20/20 | 577.631 |
| v2: annealing with block exchanges | 20/20 | 809.926 |
| v3: additional constructive starts | 20/20 | 822.599 |

The measured v3 gain over the initial schedules is about 42.4%. Its 500-agent cases finished in approximately 4.46 seconds of process wall time, including launch overhead. The internal solver deadline is 4.45 seconds. Results are from one seed per run, with time-based stopping; small run-to-run changes are expected. These measurements do not establish performance on Codeforces hardware or a leaderboard position.

Full details: `results/full-v3/report.json` and `.csv`; each case also has its output and diagnostic stderr file. The diagnostic stream records validity, score, initial score, cost, budget, attempted moves, legal moves, accepted moves, improvements, completion of exact search, and elapsed time.

## Correctness evidence

`results/verification.json` records 148 passing assertions:

- 24 independently generated seven-agent instances matched a Python exhaustive oracle.
- Ten cases ran with address and undefined-behavior sanitizers and full recomputation of accepted move costs, gains, risks, and ordering constraints.
- The judge rejected malformed integers, duplicate IDs, missing or extra IDs, invalid precedence, and over-budget output.
- Checks covered both samples, zero quality, the U=0 special case, and generated feasible witnesses.

The independently implemented Python judge is based on the supplied statement. After the user supplied the official archive, 51 saved-solution and invalid-output checks agreed with the unmodified official scorer. Maximum score difference was below 5e-11 (`results/official-crosscheck.json`).

## Remaining limitation

An additional six held-out 80-agent cases combined precedence and position windows with a budget exactly equal to the global minimum token cost. All six produced valid outputs at that exact budget (`results/budget-stress.json`). These cases were run after the v3 benchmark and are not included in its total score. The script is `stress_budget.py`.

A separate release-build measurement on a 500-agent case used approximately 6.41 MiB maximum resident memory on this Mac (`results/resources.json`). This is an observed case, not a bound for all environments. The benchmark runner does not enforce the contest memory limit on macOS.

Finding a budget-feasible order on every arbitrary constrained instance is not guaranteed by this heuristic. A missing feasible order is reported explicitly by diagnostics and rejected by the independent judge. This is the main reliability target for further development, alongside improving score on actual contest feedback.

## v4 candidate promoted on 9 December

The independent consolidated candidate is now `solver.cpp` / `solver-v4.cpp`. It passed all 26 full-budget benchmark/stress cases with both judges; the total is 959.754079776. Restricting to exactly the original 20 cases gives **825.091267719**, compared with v3's **822.599155707**. Results: `results/next-full/report.json`.

In a paired full-budget comparison on eight other cases, v4 scored 400.2885370922 versus 395.3250959349 for the optimized derivative of the user's 853.2148-point source. It won all eight local cases. This does not establish an official contest score. The unchanged supplied source remains preserved.

The candidate includes faster incremental state updates, varied greedy starts, conditional assignment-based construction when ordering has little cost impact, exact minimum-cost subset DP for 11–22 agents when completed, simulated annealing, short-window path DP, and final relocation descent. Memory and numeric edge cases passed, including a fully completed 22-agent subset DP and maximum integer inputs.

## Submitted feedback and rejected experiments (9 December)

The latest known official source is `user-submitted-3.cpp`, submission 401357004: displayed 853.645, protocol total 853.6489787927; 25/25 OK. Rounding per-test scores to three decimals before summation reproduces the displayed total. It gains 0.4341818823 full-precision points over submission 401356167, with 12 wins, 12 regressions, one tie.

Fresh six-case/two-seed, two-second pilot: v4 585.2323017311; scattered-position DP 585.0677612101; latest submitted source 564.1787069425. All 36 outputs passed both judges. Full-budget six-case/two-seed comparison: v4 586.5591226947; short-block descent 585.8153368218. All 24 outputs passed both judges. Neither experiment replaced v4. These are synthetic local scores, not predicted Codeforces totals. Reports and exact source snapshots are in `results/scattered-pilot/` and `results/blocks-full/`.

Fresh diverse full-budget holdout: v4 372.2296238391, supplied submission3 367.7226611123; 6 wins/2 ties/0 losses, all 16 outputs valid. Maximum measured v4 process wall time 4.324s. See `results/diverse-full/summary.json` and its per-case report with upper bounds.

## Official v4 result

User-supplied protocol for submission 401388184: 862.172 displayed, 862.1704481500 full precision, 25/25 OK, max 4312 ms. Compared with submission 401357004: 21 gains, 3 regressions (#6, #10, #23), 1 tie (#20). This replaces the earlier pending-score status for the v4 clipboard release. Screenshot also shows submission 401386713 at 858.349; its source is not identified.

## v5 candidate release

The finishing beam beat the existing finisher from identical saved routes: +0.9016103668 versus +0.0983502336. Full-budget paired comparisons favored v5: +1.3657696497 over 28 pairs, then +0.8972397752 and +1.0733573774 on six fresh cases with two seeds. All 80 compared outputs were valid. The final rebuilt release also passed 154 checks, numeric edge cases, and exact-budget stress cases. See `releases/v5/manifest.json` for provenance and the distinction between pre-initialization-fix and final-source tests.

At that checkpoint v5 became `solver.cpp` with its official score pending; the later official-v5 section below supersedes that status.

## Official v5 result and v6 tuning

The user supplied submission 401453836: displayed 869.221, full-precision total 869.2221658595, all 25 tests OK, maximum 4437 ms. V5 improves 22 tests versus v4 and regresses on #2, #16, #19. Its clipboard release is the attributed source.

An eight-case allocation/width pilot favored the 2.5-second finishing reserve and 128-state beam (+1.5560396148 versus v5). A separate four-case comparison of the optimized beam against the same unoptimized setting gave +0.1481401565, all eight outputs valid, with roughly 1.8–2.5x more beam proposals in the same time. These are screening results; broader repeated and fresh-case tests are required before promotion.

## V6 full comparison against the submitted v5 baseline

Final candidate source (including unchanged repair time allowance before feasibility) was tested on 12 existing cases at two solver seeds, 913 and 2218, with a 4.45-second limit. V5 total: 1067.0740456581; v6 total: 1071.7472709468; gain: 4.6732252887. Results: 21 wins, 2 ties, 1 loss; all 48 outputs valid under both judges. Maximum candidate wall time: 4.441744 seconds. The sole per-run regression was the 100-agent window case, seed 913, -0.0767219746 points. Source and binary hashes, exact outputs, telemetry and timings are preserved in `results/v6-full/`. Fresh holdouts remain pending; no prediction of hidden-test score is made.

## V6 release and fresh holdout

The eight fresh inputs (generation seeds 20261209100–20261209107), each run with solver seeds 6193 and 8817, scored v5 614.1316903969 versus v6 617.1861615209: **+3.0544711240**, 13 wins and 3 losses. All 32 outputs passed both judges. Maximum candidate wall time was 4.440797 seconds. Together with the 24 earlier matched runs, v6 improved 34 of 40 pairs, tied 2 and regressed on 4. Every one of the 80 compared outputs was valid. No parameters were changed after inspecting fresh-holdout results.

The final source passed 154 assertions, three numeric edge cases, four independent minimum-cost oracle cases and six exact-budget constrained stress cases plus samples. V6 is promoted to `solver.cpp`; the tested bytes are in `releases/v6/submission.cpp`. Release metadata links all source/binary hashes and reports. Official score is pending, and 890 has not been reached. V5/401453836 at 869.221 remains the preserved official fallback.

## Revised v6 screening and disjoint holdout (10 December)

Target raised to 900 by the user. Three-agent block moves inside the beam gave +1.2566557294 versus initial v6 on an eight-case pilot. Ranking diversification after stalls gave +0.4955582109 on its own. The six-case combined tuning run selected plain block3: 279.2167506097, versus block2 278.5408475860, diverse3 279.1128473854, diverse2 279.1106154784.

Frozen plain-block3 source then ran on eight new cases (generation seeds 20261210100–20261210107), at solver seeds 64111 and 78217. Initial v6 scored 596.5835775268; revised v6 scored 598.3051755885: **+1.7215980617**, 14 wins and 2 losses. All 32 outputs passed the unchanged official scorer and independent judge. Both regressions were on the 160-agent window case; no parameters were altered in response. Reports now also save cost, Q, G and E separately.

A newly named executable's first local launch took 4.989689 seconds end to end; the solver's own elapsed timer remained approximately 4.415 seconds. Similar first-launch overhead appeared in tuning, including one 5.019-second process measurement. The final report retains these observations rather than silently discarding them. Subsequent measurements and an additional solver seed are being checked before promotion. These are local synthetic scores, not an official 900-point result.

## Revised v6 promoted

The additional six-case comparison at seed 92821 scored previous v6 241.2567806019 versus revised v6 242.3638397701: **+1.1070591682**, 5 wins and 1 tie, all 12 outputs valid. Combined with the frozen-source fresh holdouts: 19 wins, 1 tie and 2 losses over 22 pairs; all 44 outputs valid. The final repeated comparison maximum candidate wall time was 4.430073 seconds.

Focused ASan/UBSan tests executed both beam directions with groups of length two and three, checking each retained route and the remaining-sequence hash from scratch (minimum 143 passes per case). Numeric, exact-cost and exact-budget checks passed. The tested source is now `solver.cpp`, `solver-v6.cpp`, and `releases/v6/submission.cpp`, recorded as revision 2. This prepares the next submission toward 900; no official v6 score is claimed.

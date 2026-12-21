GOAL: Reach 915+ on Codeforces contest 2291 problem A (Huawei ICPC 2026 Online Challenge 2, "Multi-Agent Collaboration Routing"). We are at ~909.4 with a clean solver (best shown 911.014 with a per-test table). Leaders sit at ~914.9-915. The contest ends 22 Dec 2026, so work fast and ship something that measurably beats our current solver. Push as hard as you can toward 915.

THE PROBLEM (short refresh; full notes in problem-understanding.md)
- N <= 500 agents. Output one permutation of 1..N.
- Each agent i has Q[i] (0-100), output length O[i] (0-50,000), input price pin[i] and output price pout[i] (1-10,000).
- S[i][j] (0-100) is the collaboration gain and R[i][j] (0-1) the risk when j immediately follows i. Only adjacent pairs count; both are directed.
- Cost of position k: pin[pi_k] * (L0 + sum of O over earlier agents) + pout[pi_k] * O[pi_k]. The total must be <= B.
- Hard constraints: a precedence DAG (up to 5,000 edges, every official test has some), a position window [l_i, r_i] per agent, and the budget B.
- Score = 100 * (Q+G)/U * exp(-Cost/B) * exp(-0.002*E), where G = sum of S over adjacent pairs, E = sum of R over adjacent pairs, U = Q + 100(N-1).
  Equivalent objective: maximize log(Q+G) - Cost/B - 0.002E. An invalid output scores 0.
- Judge: 25 preliminary tests, 5 s and 256 MB each, about 40 points per test.
  - Compiler: GNU G++23 14.2 (msys2, Windows). The judge machine is about 2.5x slower than this Mac.
  - Source limit 65,535 bytes.
  - NO whole-file `#pragma GCC optimize/target` (function attributes are OK).
- FINAL ranking reruns ONLY the last submission on 100 FRESH tests from the same generators. So per-test tables do not help the final; only a better general solver does.

REPO: /Users/mac/Desktop/codeforces-2291A-multi-agent-routing (call it ROOT). Read ROOT/CONTEXT_FOR_AGENTS.md first, then ROOT/claude-v8/FINDINGS.md (the last ~150 lines cover the latest work and every dead end with numbers).
- CURRENT BEST CLEAN SOLVER:
  - Shipped file: ROOT/releases/clean/r1mf.cpp (65,357 B; judge 909.135; honest level ~909.3-909.4; judge noise ~0.35 between identical runs).
  - Readable source: ROOT/claude-v8/r1mf/r1mf_unshort.cpp.
  - Binary: ROOT/claude-v8/pred/r1mf (build with `clang++ -O2 -std=c++20 -w`).
- The solver is mainly a Smith-rank prefix beam search (`fastBeam`: fbGen/fbUpd/fbFull, with a W=300 calibration beam, then one main beam sized to the time left). Clustered tests #6/#19 use an annealer (hbLS).
  - Families: "spIid" sparse (#10/#23) uses a candidate mask gK0=16/gHM=32. "ordFam" dense covers most tests. Plus path and clustered families.
- Env: the solver reads ROUTE_SECONDS, ROUTE_SEED and ROUTE_NOLS. Judge-equivalent compute on this Mac is ROUTE_SECONDS=1.85. It ignores ROUTE_CLOCK.
- Scorer: ROOT/bin/local_scorer INSTANCE.in OUTPUT (prints "points: X").
- PREDICTOR (the faithful 25-test copy of the hidden suite): ROOT/claude-v8/pred/.
  - Run: `cd ROOT/claude-v8/pred && SECS=1.85 NJ=4 python3 run.py TAG REPS binA binB`. It appends to runs.csv.
  - Analyse: `python3 pred.py` and the paired script /private/tmp/claude-501/s/849706899537/scratchpad/pse.py TAG BASEBIN.
  - Use >= 24 paired seeds before believing any gain. Below +0.10 points is noise.
- Sparse A/B harness: ROOT/claude-v8/sparse3/ab.py (14 sparse copies). Dense copies: ROOT/claude-v8/allf/f*.in.

WHAT WE KNOW (don't redo it)
- Doubling compute everywhere gains only ~+1.0 point total (#10 +0.87%, #23 +0.51%, #6 +0.31%, #17 +0.26%, rest smaller). So pure speedups of the current beam cap out near 910.5.
- To reach 915 you need a DIFFERENT, stronger search, or a model that finds much better orders per unit of time. Plenty of 10-40x compute on our own beam converges to only about +0.24% on dense.
- Dead ends, all measured:
  - SA/ILS/LK/ejection chains, LNS, recombination, insertion/backward/frontier beams, an independent from-scratch annealer (-1.5% dense).
  - Rollouts and pilot ranking, band tie-breaks, key reweighting, noise, reverse-instance beam, ghost re-beam.
  - Byte tables, lowmem, colder hbLS, the dfin dense mask, sparse knob retuning (FBD, FBHB, calibration width).
- Gains on local copies often do NOT transfer to the judge. Verify on the predictor at SECS=1.85.

RULES
- Work in ROOT/claude-v8/astra/. Keep notes in ROOT/claude-v8/astra/NOTES.md as you go, one line per measurement.
- Do not edit other folders. You have the whole machine: nothing else is running, so use NJ up to 4 for timing-fair runs.
- Do not look at other contestants' code. Do not submit anything. Do not touch git.
- Deliverable: ROOT/claude-v8/astra/submit.cpp (<= 65,535 bytes, compiles with g++ -std=c++23 -O2, no whole-file pragma, peak memory < 200 MB), plus its predictor result vs pred/r1mf over >= 24 paired seeds. The user will submit it.
- Finish with a short report: what you changed, predictor mean and se in points vs r1mf, per-test deltas, and the path to the file.

Now go: find the biggest structural gain you can and get as close to 915 as possible.

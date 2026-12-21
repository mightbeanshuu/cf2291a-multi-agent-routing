GOAL: Reach 915+ on Codeforces contest 2291 problem A ("Multi-Agent Collaboration Routing", ICPC 2026 Online Challenge 2 powered by Huawei). Hard deadline: contest ends 22 Dec 2026 16:30 IST. Milestones: first a validated clean build that is expected to score >= 912 on the judge, then keep going toward 915. Do not stop on your own. After each validated gain, write the deliverable, report, and keep working on the next lever.

STANDING (21 Dec 17:20 IST)
- Our judge best (clean, no per-test tables): 911.361206 = claude-v8/astra/bp-final.cpp (same as astra/submit.cpp and astra/front/submit.cpp, 63,989 B). Rank ~648.
- Leaderboard: rank 1 is 915.327. 23 people are at >= 915, 72 at >= 914.5, 155 at >= 914, 533 at >= 912.
- The gap is 3.64 points, about 0.15 points per test on 25 tests (~0.4 % relative). Our own search converged with 30-150x compute reaches only ~912.5, so the leaders use a structurally stronger search or model. Speedups alone cannot close the gap.

THE PROBLEM
- N <= 500 agents. Output one permutation of 1..N.
- Each agent i has Q[i] (0-100), output length O[i] (0-50,000), input price pin[i] and output price pout[i] (1-10,000).
- S[i][j] (0-100) is the gain and R[i][j] (0-1) the risk when j immediately follows i. Both are directed, and only adjacent pairs count.
- Cost of position k: pin[pi_k]*(L0 + sum of O over earlier agents) + pout[pi_k]*O[pi_k]. The total must be <= B.
- Hard constraints: a precedence DAG (up to 5,000 edges, every official test has some), a position window [l_i, r_i] per agent, and the budget B. An invalid output scores 0.
- Score = 100*(Q+G)/U * exp(-Cost/B) * exp(-0.002E), where G = sum of adjacent S, E = sum of adjacent R, U = Q + 100(N-1). Equivalently maximize log(Q+G) - Cost/B - 0.002E. The cost part is weighted completion time (Smith order o/pin); the G part is a max-weight Hamiltonian path (TSP-like). The tension between the two is the problem.
- Judge: 25 preliminary tests, 5 s and 256 MB each, ~40 points per test. GNU G++23 14.2 msys2 on Windows, about 2.5x slower than this Mac.
- Source limit 65,535 bytes. No whole-file #pragma GCC optimize/target (function attributes are OK). Keep peak memory under ~150 MB (more memory measurably slowed the judge).
- Hidden-test families, decoded from earlier probes:
  - Dense (#1-5, 8, 11, 12, 14, 15, 17, 18, 21, 25): S iid U[0,100], R independent, n 25-475, windows on all tests, budget slack ~1.0 or 1.4-1.7.
  - Sparse "spIid" (#10, #23).
  - Planted chains of high-S/low-R links (#9, #22).
  - Clustered (#6, #19): routed to the annealer hbLS.
  - Path family (#13).
  - Small tests: already optimal.

REPO: ROOT = /Users/mac/Desktop/codeforces-2291A-multi-agent-routing.
- Read ROOT/CONTEXT_FOR_AGENTS.md, then ROOT/claude-v8/FINDINGS.md (last ~200 lines), then ROOT/claude-v8/astra/STATE.md, NOTES.md and MODEL.md.
- The current solver is a Smith-rank prefix beam (fastBeam: fbGen/fbUpd/fbFull, an auction on successor lists, a W=300 calibration beam, then one main beam sized to the time left). It is steered by BP slot posteriors: belief propagation over agent -> position, with DAG and window messages giving DL/DR/DP left/right/position marginals, used to reprice links. Clustered tests use hbLS.
- NEW CANDIDATE, validated by me today: ROOT/claude-v8/astra/stack/sub.cpp (64,441 B, minified, compiles, no pragma).
  - Source: stack/stack.cpp (unminified). Built by `python3 stack/stack.py` then `python3 stack/rel.py` (run both from astra/).
  - Contents: m0 (= mix.cpp release: dyn link repricing at auction steps + ranks (reference order by DAG posterior mean, BETA gK0?.55:1) + energybp on sparse, EFF .75), plus rec (conditions the slot marginals on surviving predecessors among 32 beam parents, SH .65), plus quota (branch2: receding deadline fee for released agents due within 22 slots, fitted from how many of 32 parents already placed them; alpha*(gK0?35:18)).
  - Full-suite paired result vs bp-final, 25 tests x 15 seeds (SEED0=500, tag full1 in astra/runs.csv): stack +0.520 points, SE 0.045 (m0 alone +0.410, SE 0.044).
    - Family means: dense +0.057 %, sparse +0.153 %, planted +0.224 %, clustered -0.023 %.
    - Per test: #10 +.086, #9 +.070, #22 +.063, #17 +.053, #4 +.047, #2 +.039, #15 +.040, #3 +.031, #19 -.031.
  - JUDGE RESULT (submission 403059349, 21 Dec 20:24 IST): 911.075 vs bp-final 911.361 (-0.29). #6 -0.26 although the clustered code is unchanged (hbLS draw noise); #10 -0.14, #23 +0.15, #3 +0.10, #4 +0.09; without #6/#19 about +0.04. The local +0.52 did NOT show on one judge draw (judge noise ~0.35 between identical runs). Treat local dense gains under ~0.05 per test as unproven on the judge. Protocol: ROOT/results/official-stack/403059349.txt.
HARNESS (all in ROOT/claude-v8/astra)
- Run: `SEED0=<unused, start at 600> SECS=1.85 NJ=3 [TESTS=1,2,...] python3 run.py TAG REPS ../astra/bp-final ../astra/<bin>[+ENV=VAL...]`. It appends tag,bin,test,rep,points to runs.csv.
- Analyse: `python3 ana.py TAG bp-final` gives the paired mean (SE) in judge points, per-test deltas and family %.
- SECS=1.85 is judge-equivalent. The binaries ignore ROUTE_CLOCK. They read ROUTE_SECONDS, ROUTE_SEED and ROUTE_NOLS.
- Scorer: ROOT/bin/local_scorer IN OUT. Predictor suite (25 faithful copies of the hidden tests): ROOT/claude-v8/pred/suite.txt.
- The 14-test x 3-seed screen (TESTS=1,2,3,5,9,10,12,14,15,17,18,22,23,25) takes ~3 min.
  - Its noise SE is ~0.05-0.2, and gains under +0.3 in a screen often vanish.
  - Promote only after >= 15-24 full paired seeds over all 25 tests.
- Minify: `python3 ../r1m/short2.py src.cpp dst.cpp "comment"`. Check the size is <= 65,535, then `clang++ -O2 -std=c++20 -w`. pack.py and lift/release.py show identifier renaming if you need bytes.
- Judge noise between identical runs is ~0.35 points. Local gains of +0.1 have often not transferred to the judge.

WHAT WORKED (screen numbers vs bp-final, 14 tests x 3 seeds unless noted)
- ranks +0.44..0.47
- rec +0.36
- m0 combined +0.43
- quota +0.28 (12 tests)
- dyn +0.14
- soft log-sum-exp lookahead TAU=1.35 SW=.65 +0.17 (planted only). NOT yet stacked; candidate.
- lift/epoch (DAG + window reference order, BETA=1 PATH=0 FWD=12) +0.19 (SE .15). NOT stacked; weak.

DEAD ENDS (measured, don't redo)
- Local search and annealing: SA/ILS/LK/ejection chains/or-opt/swap polish on beam output, LNS, recombination/crossover (good solutions share no prefix sets), an independent annealer (-1.5 % dense), a from-scratch LS solver (903).
- Other beam shapes: insertion/backward/frontier/reverse-instance beams; rollouts and pilot ranking; band tie-breaks; diversity/anti-crowding (-0.25); continuation option value (0); next-step reranking (0); stronger quota 1.6 (-0.02).
- Model tweaks: flow messages (holdout +0.03 %); lag survival penalty; posterior parameter fit (-0.14..-0.34; better likelihood != better routes); energybp on dense; cp DAG/path feedback (no increment).
- Clustered #6/#19: every variant of the BP beam, tabu, swaps, cycles, warm starts, reheating is <= 0. Keep hbLS.
- Speed and memory: byte tables, lowmem, exact 1.09x speedups (the memory growth lost on the judge), sparse knob retuning, a smaller calibration beam.
- Compute: 2x compute everywhere gives only +1.0 point total (#10 +.87 %, #23 +.51 %, #6 +.31 %, #17 +.26 %).
- Harvest/per-test seed tables: BANNED by the user. The final ranking reruns only the last submission on 100 fresh tests, so per-test tables are worthless there.

WHERE THE HEADROOM IS (converged-search estimates)
- Sparse #10/#23: ~1.15 points. Compute-limited; the bound slack is links needing Smith-rank jumps > 100.
- Dense: ~1.1 total (#12/#25/#18 tight, n 390-445).
- Clustered: ~0.46.
- Planted #9/#22: ~0.2.
- The assignment-bound share is .90-.93 dense, .87 sparse, .905 clustered.
- To reach 915 you need something the beam cannot represent. Ideas not yet tried:
  - A position-indexed DP or assignment relaxation solved jointly with the Smith cost (Lagrangian on the windows and DAG, then repair).
  - Block/chain-level search: contract strong links into chains, then beam over chains with exact block cost.
  - Learning link prices across the calibration beam and the main beam (two-pass: price, then re-beam).
  - Making the sparse beam much cheaper per state so it gets 3-5x width.
  - Any idea that gives > +0.5 on the 14-test screen.

RULES
- Work only in ROOT/claude-v8/astra/ (make a new subfolder for your branch). Don't edit front/, lift/, heat2/, branch2/ or stack/ in place; copy instead.
- NJ <= 3 for timing-fair runs. No git, no submissions (the user submits), no other contestants' code, no hidden-test probes, no harvest or per-test tables.
- Log every measurement as one line in your branch's NOTES.md (tag, seeds, mean, SE, family split).
- Deliverable each time something beats the current best on >= 15 full paired seeds: ROOT/claude-v8/astra/submit_next.cpp (<= 65,535 B, compiles with g++ -std=c++23 -O2, no whole-file pragma, memory < 150 MB). Report the predictor mean and SE vs bp-final and vs stack/sub, the per-test deltas, and the file path. Then continue.
- Stack every confirmed gain on top of stack/sub.cpp. Re-verify the stack: gains here overlap (m0 +0.43 and quota +0.28 stacked to only +0.52).

Start now: (1) full paired run of stack/sub vs bp-final, 16 seeds, SEED0=600; (2) try stacking soft (TAU=1.35 SW=.65) onto stack; (3) then go after the sparse family and a structural idea from the list. Don't stop until 915 or the contest ends.

UPDATE 21 Dec evening (Claude), read before starting again
- Judge: stack/sub run 7x = 911.075 .565 .345 .261 .246 .481 .263 (mean 911.32, sd .16); bp-final 2x mean 911.19. Best shown 911.565. More resubmissions only add noise.
- Locally the stack beats bp-final by +0.52 / +0.42 / +0.47 (full1, hzbase, hzfull2). The judge shows about +0.13 of that.
- DEAD today, don't redo:
  - width cap 12000 (it never binds at 1.85 s on n>=200; widths.tsv);
  - 16x compute with the cap lifted = +1.30 points total, so compute can't close 3.7;
  - depth-ramped cost weight (-0.17..-0.39);
  - beam knobs AG/HK/AI/HX;
  - flow and soft on top of stack (+0.03/+0.07);
  - spfast +0.09 (SE .06);
  - cleanmatch 0;
  - joint re-tune of every frozen stack constant (SH, DS, QUOTA, EFF, TC, UP, TEMP, MIX, WID, B0, B1, PATH: c21t/mk.py exposes them).
- WARNING: 14-test x 3-seed screens lie on sparse. SH=.45 was +0.09/+0.08/+0.13 on three 14-test screens and -0.11 (SE .09) on 25 tests x 8 seeds. Gate every candidate on 25 tests x >=8 fresh seeds before calling it a gain.
- What worked before (ranks, rec, quota) were NEW MECHANISMS that use BP posteriors in the beam's pruning. Tuning is exhausted. Spend the remaining hours on new mechanisms of that kind only.

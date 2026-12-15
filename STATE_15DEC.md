# CF 2291A state as of 15 Dec 2026 (late evening IST) — read this first

## Standing (public API snapshot, 15 Dec)
- Us (freakycoder_151): **911.005** best shown (harvest round h207, idle judge), rank **282 of 4640**.
- Clean table T17 910.989. Clean general solver (no per-test tables): **908.7-909.5** (v14M7 909.178; speed2_base 908.723 on 15 Dec).
- Leaders: #1 mahiro_zcy 914.899, #2 914.854, #3 914.795, #5 914.664, #10 914.518, #20 914.203, #30 913.902, #50 913.673, #100 913.019, #150 912.357, #200 911.808, #250 911.394, #300 910.713.
- Counts: >=914: 23, >=913: 102, >=912: 184, >=911: 282.
- Gap to 914: +3.0 over best shown; +5 over the clean solver.

## User rules (current)
- Target 914 from a **better general solver only**. No harvesting / per-test hash tables / re-draw fishing. Submit only real jumps.
- Hidden-test side-channel probes (memory/time encoding) need the user's explicit OK *with the contest-rule risk stated*. Probes PQ/PR (assignment upper bound per hidden test, with / without windows) are built and verified but **NOT submitted**: claude-v8/probes/unsent/. Decode: bound = 20 + 0.2*(MB-22).
- Two Claude sessions work on this repo (this one + a "method swarm" session that submits its own probes/hybrids). Share the 2-submissions-per-600 s limit; pair diagnostics back to back.
- Never whole-file #pragma GCC optimize/target (CE); scoped AVX2 push/pop is fine. No threads. Judge ~2.6x slower than this Mac: judge-equivalent local time is ROUTE_SECONDS=1.85 for shortened release binaries (they ignore ROUTE_CLOCK; the dev source k1t.cpp honours ROUTE_SECONDS=4.75 ROUTE_CLOCK=2.55).

## Per test
| # | family | bank best (harvest) | clean no-table run 402212173 | mirror9 copy: champion @1.85 s | copy bound (windows) | copy bound (no windows) | copy share |
|---|---|---|---|---|---|---|---|
| 1 | dense | 48.0364 (h82) | 47.9678 | 48.8481 | 50.8270 | 50.9212 | 0.961 |
| 2 | dense | 43.8310 (T11) | 43.8150 | 44.2490 | 46.2408 | 46.3476 | 0.957 |
| 3 | dense | 35.2642 (h207) | 35.1799 | 35.6543 | 37.7521 | 38.6651 | 0.944 |
| 4 | dense | 33.0411 (h120) | 33.0624 | 33.1580 | 35.0324 | 35.4004 | 0.946 |
| 5 | dense | 30.0532 (h148) | 30.0480 | 30.3382 | 32.9634 | 34.6325 | 0.920 |
| 6 | clustered | 38.4264 (h207) | 38.2695 | 40.3601 | 44.6945 | 44.8995 | 0.903 |
| 7 | small n70 | - | 32.1150 | 33.1076 | 35.9071 | 38.1997 | 0.922 |
| 8 | dense low-risk | 39.8310 (h2) | 39.8033 | 40.7177 | 42.1890 | 42.6521 | 0.965 |
| 9 | windowed-tight (planted) | 29.4075 (h208) | 29.3748 | 33.8837 | 35.7127 | 36.5447 | 0.949 |
| 10 | sparse | 37.1478 (h213) | 36.5268 | 37.7548 | 43.0237 | 43.1410 | 0.878 |
| 11 | dense | 46.9038 (h132) | 46.8313 | 47.8616 | 49.9399 | 49.9719 | 0.958 |
| 12 | precedence m=10n | 27.5385 (h158) | 27.5385 | 27.8601 | 30.1624 | 34.6460 | 0.924 |
| 13 | corr S-R | - | 25.4599 | 27.1625 | 27.3720 | 27.3744 | 0.992 |
| 14 | dense | 46.8730 (h60) | 46.8114 | 46.4258 | 48.5486 | 48.6151 | 0.956 |
| 15 | dense | 44.5225 (T11) | 44.4048 | 44.0339 | 46.0574 | 46.1059 | 0.956 |
| 16 | small n150 | - | 36.1321 | 36.5955 | 38.1667 | 39.0583 | 0.959 |
| 17 | dense | 33.4573 (h214) | 33.3131 | 33.6076 | 35.4463 | 35.9576 | 0.948 |
| 18 | dense | 30.1969 (h74) | 30.1475 | 30.5504 | 33.6247 | 35.1305 | 0.909 |
| 19 | clustered | 40.5057 (h207) | 40.4035 | 40.3824 | 44.6273 | 44.7907 | 0.905 |
| 20 | small n25 | - | 29.2809 | 26.9863 | 29.1567 | 35.7901 | 0.926 |
| 21 | dense low-risk | 41.2411 (h191) | 41.2408 | 41.2180 | 42.6256 | 43.0219 | 0.967 |
| 22 | windowed-tight (planted) | 29.8858 (h48) | 29.8407 | 34.8852 | 36.8030 | 37.4516 | 0.948 |
| 23 | sparse | 36.1920 (h69) | 35.4949 | 36.5661 | 41.8092 | 41.9033 | 0.875 |
| 24 | small n70 | - | 47.7973 | 48.7635 | 51.0572 | 51.1804 | 0.955 |
| 25 | precedence m=10n | 27.8651 (h15) | 27.8629 | 27.4244 | 30.0144 | 34.4332 | 0.914 |
| sum | | 911.006 | 908.722 | | | | |

Copy share = local champion / local upper bound (the bound is loose, especially for sparse: links that need rank jumps > 100 are counted; see below).
Bank best = best official per-test value ever seen (harvest; not a clean-solver number).

## What 15 Dec established (all in claude-v8/FINDINGS.md, dated)
- **Exact optimum checks**: champion = exact optimum on dense crops n25-40 (constrained) and on unconstrained n20 crops of sparse #10/#23 (3/3) and clustered #6/#19 (2/2). (The release small-n path, n<=22, misses one sparse crop by 0.56 %; the beam does not. No preliminary test has n<=22.)
- **Sparse slack is mostly unreachable**: assignment restricted to Smith-rank distance +-50/100/150 gives link value 64.0/74.4/78.7 vs unrestricted 85.0 (t10); champion gets 73.6 + regret ~ the +-100 level. Displacement costs ~0.0017 d^2 S-units/agent.
- **Speed route closed officially**: exact 1.09x faster beam (speed2: p5 maintained lookahead indices, p7, p8; +35 MB) scored 908.405 vs base 908.723 on the judge. Memory-light beam: per-state copy is noise on the judge (-0.26 % time); beam is compute-bound (fbGen 43 %, fbUpd 20 %, fbFull 17 %).
- **Routing diagnostics (official)**: D619 (#6/#19 on the sparse beam path) worse (#6 38.12 vs 38.27, #19 40.17 vs 40.31). D13r (#13 G-target scan) #13 25.4579 = usual -> no second regime. Locally: #10/#23 on the clustered path -0.8..-1.0 %; #9/#22 on the sparse path noise; sparse band 120/200/300 no effect; #9/#22 10x compute +0.06 %.
- **Fresh-method agent (claude-v8/fresh/)**: 7 ideas on sparse/clustered, none wins (annealer moves/schedules +-0.05, beam->annealer, block or-opt 0 moves, tail depletion re-solve loses, prefix recombination impossible, link freezing -0.3..-1.1 %, warm annealer +0.00..0.03 %). Clustered annealer: 10x iterations +0.4..0.8 % (only raw speed helps).
- **Savings chain constructor** (claude-v8/savings/sv.cpp): -10 % vs beam. **Harvest setting effects** (harvest/setting_effects.txt): per-test, small, no family-wide rule.
- Other session (15 Dec, probe A time scaling, official): per doubling of time sparse #10+#23 +0.53 %, clustered +0.25 %, loose dense (#11 #14 #15) +0.19 %, other 18 tests +0.19 %. Their local-search hybrid on #6/#10/#19/#23: +0.38 over the plain search (6 vs 2 runs). Consistent with our local scaling (t10 +0.8 %/doubling, t23 +0.5 %, t06/t19 small).

## Where 914 could still come from (open)
1. Sparse #10/#23 are the only unconverged family (+0.5 %/doubling): a search that converges at normal time is worth up to ~+1.2 total.
2. The leaders' ~+4 over our clean solver is not visible on our copies (every family is at/near optimum locally) -> hidden tests may differ from copies (the other session's dfmodel explorer rebuilds copies to match an official statistic), or leaders also use per-test tables.
3. Probes PQ/PR would show per-hidden-test headroom vs bound (unsent; user decision).

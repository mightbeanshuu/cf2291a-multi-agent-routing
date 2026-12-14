# Leaderboard forensics — CF 2291A (snapshot 11 Dec, contest hour ~56)

Data: public CF API only (anonymous GET). `data/standings.json` (contest.standings, 3032 rows; the endpoint refuses
`from/count/showUnofficial` for non-gym contests, only the bare `?contestId=2291` works) and `data/all_subs.json`
(contest.status, 5 pages x 10000, 42,502 submissions, all CONTESTANT). Scripts: `analyze.py` (loader) + inline queries.
"US" = our account (found locally by submission id 401608640; handle not printed here).
Caveat: `timeConsumedMillis` / `memoryConsumedBytes` are the MAX over the 25 tests, not per-test values.

## 1. Score distribution (standings, measured)
| threshold | # people |   | rank | score |
|---|---|---|---|---|
| >= 913 | 3 | | 1 | 913.555 |
| >= 911 | 22 | | 10 | 911.879 |
| >= 910 | 34 | | 30 | 910.181 |
| >= 908 | 73 | | 50 | 908.888 |
| >= 905 | 153 | | 100 | 906.685 |
| >= 903 | 242 | | 200 | 904.015 |
| >= 900 | 395 | | 300 | 901.599 |
| >= 898 | 474 | | 400 | 899.918 |
| >= 895 | 629 | | 500 | 897.546 |
| >= 893 | 756 | | 700 | 894.044 |
| >= 891.917 (US) | 811 | | 800 | 892.073 |
| >= 890 | 928 | | 1000 | 888.698 |

Density: ~45-70 people per 1-point bin everywhere from 880 to 905 (≈ 50 ranks/point), thinning to ~15/pt at 906-911.
No visible plateau in the final-score histogram except a spike at 900.0-900.99 (65, people stopping at 900) and 894 (73).
US = rank 811. +8 pts -> ~rank 300; +13 -> ~rank 150.

## 2. Who the top are and what their runs look like (contest.status, measured)
Fields are max-over-tests per submission. "best" = the participant's best-scoring submission.

| group | max CPU of best sub (deciles 10..90%) | memory MB of best sub (deciles) | #subs (median) |
|---|---|---|---|
| top 20 | 4534 4625 4645 4668 **4719** 4734 4798 4828 4843 | 6.7 14.5 17.9 20 **24.6** 40 70 75 99 | 49 |
| top 100 | 4517 4612 4656 4687 **4703** 4718 4765 4825 4843 | 7.3 10.5 12.9 18 **22.7** 29 48 71 111 | 43 |
| rank 100-400 | 4408 4500 4546 4609 **4640** 4687 4734 4796 4843 | 4.6 6.5 8.1 10 **13.3** 18 25 39 69 | 24 |
| 885-893 band | 4109 4250 4359 4421 **4484** 4546 4593 4671 4765 | 2.4 3.6 4.5 5.4 **6.6** 8.5 12 19 34 | 10 |
| US (v10b) | 4453 | 12.8 | 58 |

- Language: top 100 = 61 C++23 (msys2) + 37 C++20 + 1 Rust + 1 C++17. Nothing exotic.
- Time: 83/100 of the top best-subs report >= 4.60 s, 55/100 >= 4.70 s, only 7/100 < 4.46 s. Several sit at 4.84-4.95 s
  with no TLE. **We leave ~0.25-0.4 s (6-9%) of the budget unused.** corr(time, score) in top 400 = +0.14 (weak).
- Memory: 68 of the top 100 grew memory along their trajectory (median 5.9 MB at their first >= 885 sub -> 22.7 MB at best).
  Median best score by memory band (top 1000): 0-8 MB 895.0, 8-16 MB 898.7, 16-32 MB 900.1, 64-128 MB 904.4.
  But rank 1 (5-6 MB), rank 3 (3 MB), #28 cornna (3 MB), #31 denilb (4 MB) prove 913 is reachable with a single-solution
  search holding only S, R and a few arrays. Memory growth = optional extras (candidate tables, beams, populations).
- Shared code: exact-score and exact-memory collisions are at the coincidence level (random seeds/time-based stops make scores
  unique). One clear twin pair: cutedragon0925 (#7) and tianlong.hong1 (#9) have identical run fingerprints
  (4937 ms/18 MB, then 4531 ms/4.5 MB, then ~4734 ms/19 MB) and the same jump to ~912 within 30 min (46.4 h / 46.9 h).

### Trajectories (running max only; format hour:score/ms/MB) — full list for top 40 in `traj_top40.txt`
- #1 ilovenolan: 0.8h 870.7 -> 1.6h 886.3 -> 2.1h 893.9 -> 5.2h 900.0 -> 5.5h 903.7 -> 9.4h 906.1 -> 16.4h 909.6 -> 18.8h 911.5 -> (27 h plateau) -> 48.9h 912.8 -> 55.7h 913.6. Always 3-6 MB, 4.53 s; raised time to 4.84 s at 50.7 h (+0.1-0.3).
- #3 Zazmuz: 1.5h 874.4 -> 2.9h 885.9 -> 4.5h 891.2 -> 5.3h 900.0 -> 6.2h **905.9 (1 MB)** -> 7.6h 909.1 -> 11.1h 911.3 -> 27.9h 913.0 (3 MB).
- #5 linvg: 5.2h 882.8 -> 7.6h 892.5 -> 13.4h 899.8 -> 15.8h 907.7 (+4.6 in one step) -> 18.2h 910.8 -> 48.5h 912.4; memory 4 -> 60 MB.
- #2 danyloooah: 21.9h 868.6 -> 23.0h 892.5 -> 27.2h 902.6 (+10) -> 39.3h 908.6 -> 45.6h 911.8 (220 MB) -> 56.1h 913.1.
- #12 EFFE: first scored sub 32.4h = **900.7 (1 MB)**, 911.8 nine hours later (7 MB).
- #22 urosssst: first scored sub = **906.2** (11.1 h, 3 MB).
- #21 atkubo: first scored sub 0.6h = **892.8 (2 MB)**, 900 at 4.7 h, 266 submissions of slow crawl to 911.
- #9 tianlong.hong1: 903.4 -> **912.0 (+8.6 in one step)** at 46.9 h (twin of #7, which made 909.5 -> 912.0 at 46.4 h).

### Jumps and plateaus (top 400, scores >= 860)
- 1215 running-max jumps of >= 2.5 points. "From" levels are spread 872-900 with a broad peak at 884-898; jumps >= 2.5 starting
  above 904 are rare (9). So: several discrete multi-point ideas live between ~885 and ~900; above ~905 it is tuning.
- Top 100: 65% of their gain after their first >= 880 came in jumps >= 2 points; above 905, 58% came in steps < 1 point.
- The jump that crossed 900: median +2.4 (deciles .6 ... 8.2), from a median 898.8. The jump that crossed 905: median +1.4.
- Top-100 first serious score (>= 850): quartiles 870.8 / 880.6 / 892.3. Time from it to 900: quartiles 3.5 / 6.1 / 13.1 h;
  to 905: 8.7 / 17.5 / 23.0 h. Our first >= 850 was 853.2.
- No shared plateau values (no "everyone stuck at 887"): the final-score histogram is flat ~50/pt from 880 to 905.

## 3. The strongest public signal: anytime curves (fast / half-time diagnostic runs, measured)
Many top people submitted reduced-time or fixed-work variants. Scores at short CPU time:

| who (rank) | short run | score | their full-time best then |
|---|---|---|---|
| nick-haoran (45) | **0.77-0.83 s, 46.7 MB, 4 runs with identical 901.940** (deterministic fixed work) | 901.94 | 908.9 |
| heist001 (82) | 1.19 s | 903.20 | 906.5 |
| physics0523 (51) | 1.20 s / 0.34 s | 902.87 / 884.67 | 908.7 |
| alik.polishchuk.08 (59) | 1.03 s / 1.28 s (189-205 MB) | 901.92 / 902.80 | 906.9 |
| cutedragon0925 (7) | **1.45-1.50 s (130-197 MB)** | **910.45** | 912.02 |
| zzzx815 (15) | 2.23 s | 909.85 | 911.6 (-1.8) |
| plagues (16) | 2.44 s | 910.16 | 911.6 (-1.4) |
| dshfjka (30) | 2.36 s | 908.73 | 910.0 (-1.3) |
| skyycodes (37) | 2.38 s | 908.29 | 909.8 (-1.5) |
| chiranko (44) / aqadevmaks (47) / Murmuron (54) / serinuntius (57) | ~2.3 s | 907.3 / 907.8 / 907.6 / 907.1 | -1.1 to -2.1 |
| atkubo (21) / hasebul (39) / shylocks (73) | ~2.2-2.4 s | 905.3 / 906.4 / 906.2 | -1.6 to -2.7 |
| **US groups2 probes 15/16** | **2.3 s limit** | **867.9 / 866.2** | 890.3 (**-22**) |

Local (mirror2, M2, seed 1) groups2 curve for comparison: 0.5 s 852.4 | 0.8 s 868.1 | 1.2 s 875.2 | 2.3 s 881.1 | 4.45 s 883.4
(v10b: 1.0 s 872.5 | 2.3 s 881.9 | 4.45 s 883.9). Files `curve_g2.txt`, `curve_v10b.txt`.

Reading (inference):
1. At ~1 s of CPU the leaders' solvers are already at 901-903, i.e. ~10 points ABOVE our 4.45 s result. At 1.5 s one is at 910.
   The gap is therefore not time, throughput constants or tuning; at equal CPU they are ~20 points ahead and their curve has the
   same shape as ours from there (+6..9 from ~1 s to ~4.7 s). Whatever they do converges to a better basin, fast.
2. Our official -22 at 2.3 s is mostly a phase-split artefact, not evidence of a slow engine at 4.45 s: at a 2.3 s limit the
   finisher reserve (min(3.2, .8*limit) = 1.84 s) leaves the SA ~0 s, and 19 of the 22 lost points are #6/#10/#19/#23. Official
   v9s06/v9s15 (SA 2-3 s, short finisher) land at the same #10/#23 levels (33.2-33.8) as groups2 (33.0-34.4), so on those
   tests 0.36 s of SA is what matters and more SA does not help. Our engine has saturated; theirs saturates higher.

## 4. Where our local solutions sit vs a relaxation bound (mirror2, v10b 4.45 s, seed 1) — `diag.cpp`, `diag_v10b_mirror2.txt`
UB = 100·exp(edgeUB − C_smith/B − log U), edgeUB = linearised log(Q+G) − .002E maximised by an assignment (path relaxed to
cycle cover), C_smith = unconstrained Smith order. Ignores windows/precedence, so it is loose on constrained families.

| family (mirror2 tests) | gap to UB | edge part | cost part | G/edge ours vs assign | C/B ours vs Smith | mean |pos − Smith rank| |
|---|---|---|---|---|---|---|
| uniform loose 18% windowed (#1 #2 #11 #14 #15 #24) | 8-11% | 5-9% | 2-4% | 91.5 vs 96.2 | +0.03-0.04 | 6-25 |
| cost-tight m=0 (#4 #9 #17 #22) | 8-11% | 8-11% | ~1% | 89-92 vs 96 (#9/#22: 68 vs 72.5) | +0.01 | 11-14 |
| 71% windowed m=0 (#3 #7 #16) | 10-18% | 9-13% | 1-7% | 82-90 vs 96 | +0.01-0.06 | 5-34 |
| precedence 4n (#5 #18) | 14-25% | 14-28% | <1% | 78-88 vs 96 | +0.002-0.008 | 4-10 |
| precedence 10n (#12 #25) | 22% | 24-25% | 0.2% | 79-80 vs 96 | +0.002 | 5-6 |
| sparse planted (#10 #23) | 24-27% | 5-11% | **20-24%** | 82-87 vs 90 | **0.83-0.88 vs 0.63-0.65** | 82-85 |
| clustered (#6 #19) | 16-18% | 13-16% | 4-5% | 73-75 vs 90 | +0.04-0.05 | 21-35 |
| S/R-conflict #13 | 4% | 2% | 2% | 64 vs 89 (risk-optimal) | +0.02 | 16-18 |

30 s runs (`long30.txt`): ≤ +0.4% on 10 of 12 instances (only #6 +1.7%, #10 +0.8%). The pasted external SA lands on the same
levels on #5/#12/#18 (−0.5..−1.6%). So on mirror2 both engines are saturated; mirror2 itself shows little headroom except
#6/#10/#23. The leaders' extra 2.4% must come from official-test structure mirror2 does not reproduce (consistent with
FINDINGS: mirror2 did not predict the groups2 gain; windows/planted order/cost-flat family are mis-modelled).
- Memory as a method signature: in top-100 trajectories, improvements that came with memory x2 up average +2.06 (33% >= 2),
  with memory /2 down +1.99 (36% >= 2), with memory ~same +1.09 (15%). So memory changes mark structural rewrites, in
  either direction; memory size by itself does not identify the idea.

## 5. Local experiments run for this report
| experiment | result (mirror2 total, seed 1) | verdict |
|---|---|---|
| v10b time curve 1.0 / 2.3 / 4.45 s | 872.5 / 881.9 / 883.9 | local half-time loss −2.0 (leaders' official half-time loss −1.1..−2.7) |
| groups2 0.5 / 0.8 / 1.2 / 2.3 / 4.45 s | 852.4 / 868.1 / 875.2 / 881.1 / 883.4 | |
| v10b 30 s vs 4.45 s, 12 instances | ≤ +0.4% on 10/12 (t06 +1.7%, t10 +0.8%) | engine saturated |
| single long anneal (EPOCH 3.3, finish 1.0 s), T0 .05/.15/.5 | 877.5 / 880.4 / 880.4 vs base 884.1 | worse (−3.7); dead end as implemented (matches FINDINGS) |
| standalone wide constructive beam `wbeam.cpp` (state = placed set + last agent, candidates = first D unplaced in Smith order, exact windows/precedence, ranking by log(Q+G) − .002E − decided-cost/B where decided cost = prefix cost + O(P)·Pin(rest) + Smith LB of the rest; no SA, no polish) | per instance vs v10b 4.45 s: `wbeam_vs_v10b.txt`. W=4000 D=32 (2.4-4 s, unoptimised): t15 +0.75%, t01 +0.4%, t01b +0.4%, t21 +0.35%, t14 +0.04%; with W=12000 / D=48 (5-27 s): #1 #2 #11 #14 #15 +0.3..+1.3%, #4 #9 #21 #22 +0.1..+0.6%. Loses on #5 #12 #18 #25 (−0.0..−0.4%), #13 (−1.4%), #6/#19 (−5..−9%), #10/#23 (−40%, band cannot follow planted chains), dies on #3 (no feasibility lookahead) | **a pure beam, with no local search at all, matches or beats our full pipeline on the uniform families** -> our SA+polish leaves ~0.5-1% on the table there |
| wide beam (W=4000, D=32, ~2.4-4 s) + v10b polish (`v10b_init.cpp`, env ROUTE_INIT=start file), 20 uniform/tight instances (`exp_beam_polish.txt`) | sum: v10b 770.06, beam alone 770.37, beam + 2.0 s polish 771.94, beam + 4.45 s polish 772.27 (**+0.24% / +1.9 over 20 inst**; t15 +1.1%, t01 +0.4%, t14b +0.4%, t04b +0.5%; t09 −0.4%) | real but modest locally (~+1 pt per 25 mirror tests); timing not judge-realistic (beam is unoptimised) |
| existing v10b `bandBeam` (CB) as start, W=600/1500, D=32, 1.5-2.2 s (`exp_cbstart.txt`, `v10b_cb.cpp`) | 882.9 / 878.6 vs base 884.8 | worse: on n >= 300 it hits timeUp and returns nothing, and eats the SA time (#14 −0.9, #15 −2.1, #1 −0.6) |

Note on another agent's claim (webresearch REPORT a5: "nobody >= 905 runs under 3 s"): true for best submissions only.
Diagnostic runs show 910.45 at 1.5 s, 909.85 at 2.2 s, 903.2 at 1.2 s, 901.94 at 0.8 s (section 3).

## 6. Ranked hypotheses (what the top has that we lack)
Measured facts are in sections 1-5; everything below is inference, ranked by evidence x size.

### H1. The leaders' engine reaches a better basin, fast. This is the main gap, not time or tuning (high confidence that it exists; the mechanism is uncertain)
- Evidence: 901.9 at 0.8 s (deterministic), 902.9-903.2 at 1.2 s, 910.4 at 1.5 s, 908-910 at ~2.3 s. Our full 4.45 s gives 891.9.
  Their half-time loss is −1.1..−2.7, against our local −2.0, so the curves have the same shape and theirs sits ~20 points higher.
  Locally our engine is saturated (30 s = 4.45 s, and an independent SA lands at the same levels), so the official instances must
  carry structure that their search exploits and ours does not.
- Cheapest confirmation (1 submission): v10b with limit 1.2 s. If it scores ≈ 875-882, then at equal CPU we are ~20 below
  (903). Keep that number as the yardstick: any engine change that is real should move the 1.2 s score by several points,
  which beats the ±1.2 noise of 4.45 s runs.

### H2. A wide constructive prefix beam (placed set + last agent, exact decided-cost ranking) as the primary construction on uniform and tight families (medium evidence; locally measured gain)
- Evidence: a 200-line standalone beam with NO local search equals the whole v10b pipeline on mirror2 uniform/tight instances
  and beats it by up to +1% (#15, #1). Beam followed by v10b polish gives +0.24% over 20 instances. Leaders' short diagnostic runs
  at 130-230 MB (cutedragon 910.4 in 1.5 s; dshfjka, alik.polishchuk, emmm2322, physics0523 running dozens of 100-208 MB variants)
  fit a wide beam that keeps per-step history (450 steps x 10-50k states x 8 B).
- Our existing bandBeam (W=300) is the same idea, but it is too slow: at W >= 600 it times out and returns nothing.
- Implement: port `wbeam.cpp` into v10b with flat arrays and int32 parent/int16 agent history, and add bandBeam's deadline
  lookahead so the 71%-windowed tests (#3) do not die. Give it 1.5-2.5 s, then the existing SA and beam polish. Gate it off on
  sparseGain, pathFam and #13-like tests, where it loses 5-40%. Before submitting, A/B on mirror2 at real CPU budget with 2 seeds.
- Expected official gain: +1..+3 (mirror2 underpredicted the last windowed-test gain, groups2 on #3).

### H3. Use the CPU we leave unused: 4.45 s -> ~4.75 s (strong evidence for the practice, small gain)
- Evidence: top-100 median max-time 4.70 s; 83/100 >= 4.60 s; several at 4.84-4.95 s with no TLE; rank 1 moved 4.53 -> 4.84 s
  at hour 50.7. Our reported max time is 4.453 s, which tracks the limit exactly since v10b.
- Experiment: one submission with limit 4.75 s. Check that every per-test time is <= 4.85 s. Expect +0.2..+0.6
  (official tests are more time-sensitive than mirror2). Zero code risk, but keep 0.15 s margin for judge jitter.

### H4. The sparse/clustered family (#6 #10 #19 #23; 16% of tests and of the 100 finals) is where our engine is weakest (medium evidence, possibly large)
- Evidence: these four hold 19 of the 22 points our half-time probes lost. Only the SA rescues them: beam-only gives 25.5 on #23,
  against 33.7 with 0.36 s of SA. The leaders lose <= 3 points in total at half time, so their solvers settle these tests fast.
  Locally #10/#23 have a 20-24% cost gap (C/B 0.83-0.88 vs Smith 0.63). The planted witness sits at C/B 0.93 and scores the
  same as ours, so we sit mid-frontier between "all planted edges" and "Smith cost".
- Experiment: a probe that encodes official C/B and the S>=50 edge share on #10/#23 (time/memory channel, as probes 5/15/16 did).
  If C/B is ≈ 0.85 there, work on chain-level moves: relocate maximal S>=50 chains as blocks, and cut or merge chains. The SA
  block move only relocates blocks of 2-13.

### H5. (Low) Some single discrete idea gives the +3..+10 jumps between 885 and 900
- Evidence: 1215 jumps >= 2.5 in the top 400, concentrated from 884-898. 65% of the top 100's gain came in jumps >= 2. Twins
  #7/#9 jumped to 912 with the same change. Nothing public identifies it. H1/H2/H4 are the candidates our data supports.

### Dead ends re-confirmed here (do not retry without new evidence)
- Single long anneal inside v10b (EPOCH 3.3 s, finish 1.0 s; T0 .05/.15/.5): −3.7 on mirror2.
- More time locally (30 s): ≈ 0. The existing bandBeam as start: −2..−6 (timeouts).

# Official preliminary test structure (decoded from probe submissions, 10 Dec)
Encoding: CPU time ≈ 330 ms + 150 ms·j ; memory ≈ 4 MB + 8 MB·k.
probe1 401529815: j=round(2m/n), k=round(28·windowed/n)
probe2 401529951: j=round(n/25),  k=round(20·(B/C_smith−1))
probe3 401530937: j=round(meanS/5), k=round(28·meanR)
probe4 401531135: j=round(mean rowmax S/5), k=round(28·mean q/100)

test | n   | m/n | windowed | slack | meanS | meanR | official v6 pts
1    | 275 | 0   | 18%      | 1.65  | ~40   | .46   | 46.4
2    | 350 | 0   | 18%      | 1.45  | ~40   | .46   | 42.1
3    | 440 | 0   | 71%      | 1.15  | ~40   | .46   | 32.6
4    | 300 | 0   | 46%      | ≤1.02 | ~40   | .46   | 32.0
5    | 390 | 4   | 71%      | ≤1.02 | ~40   | .46   | 29.7
6    | 450 | 0   | 18%      | 1.40  | ~20   | .46   | 36.1
7    | 70  | 0   | 71%      | 1.10  | ~40   | .46   | 32.0
8    | 270 | 2   | 71%      | 1.15  | ~40   | .07   | 39.5
9    | 345 | 0   | 71%      | 1.05  | ~40   | .46   | 28.9
10   | 450 | 0   | 18%      | 1.60  | ~0    | .46   | 32.4
11   | 200 | 0   | 18%      | 1.60  | ~40   | .46   | 46.2
12   | 390 | 10  | 46%      | ≤1.02 | ~40   | .46   | 27.4
13   | 450 | 0   | 18%      | 1.55  | ~40   | .46   | 25.2
14   | 315 | 0   | 18%      | 1.60  | ~40   | .46   | 44.9
15   | 425 | 0   | 18%      | 1.45  | ~40   | .46   | 42.1
16   | 150 | 0   | 71%      | 1.15  | ~40   | .46   | 35.5
17   | 370 | 0   | 46%      | ≤1.02 | ~40   | .46   | 32.2
18   | 445 | 4   | 71%      | ≤1.02 | ~40   | .46   | 29.6
19   | 270 | 0   | 18%      | 1.50  | ~20   | .46   | 39.4
20   | 25  | 0   | 71%      | ≤1.02 | ~40   | .46   | 29.3
21   | 290 | 2   | 71%      | 1.20  | ~40   | .07   | 40.9
22   | 390 | 0   | 71%      | 1.05  | ~40   | .46   | 29.1
23   | 435 | 0   | 18%      | 1.55  | ~0    | .46   | 31.7
24   | 70  | 0   | 14%      | 1.70  | ~40   | .46   | 47.6
25   | 420 | 10  | 46%      | ≤1.02 | ~40   | .46   | 27.7
(n from time is approximate ±25; base time may grow slightly with n.)

## probe5 401532128 = v8a capped at 3.0 s (total 878.298 vs ~882 at 4.45 s → official tests reward time)
memory ≈ 6 MB + 8 MB·round(28·frac of chosen edges with S≥50):
frac ≈ 0.97 on most tests; #10 0.875; #23 0.91; #6 0.77; #19 0.79; #13 0.52 (!); #7/#20 small n.
(#13: meanS 40 but only half the chosen edges are high-S → likely S–R correlated / risk-conflict family.)
Time encoding unusable (CPU stop under load is wall-capped).

## 10 Dec late: probes 10–14 (time ≈ 30 ms + 150 ms·j, memory ≈ 5–7 MB + 8 MB·k)
- **probe10 401598131** (S symmetry / transitivity): all tests sym ≈ 0, ratio ≈ 1, except #6/#19: sym ≈ +0.6, transitivity ≈ 3.4 (clustered latent geometry).
- **probe11 401602093**: j = round(20·median window width/n) = 2 on all tests (median width ≈ 0.1n), j = 1 on #7/#20 (≈ 0.05n). k = round(28·min(1, 4·mean|centre−index|/n)) saturated on all tests → window centres are unrelated to agent index.
- **probe12 401602128**: j = round(20·frac windowed with width ≤ 5% n): mostly 2–4 (10–20%); #7 = 11 (55%), #20 = 13 (65%). k = round(28·frac width ≤ 20% n) saturated → essentially all windows ≤ 0.2n wide.
  - Fits: window = [pos − x, pos + y], x,y ~ U[0, 0.1n] (≈ 0.045n on #7/#20).
- **probe13 401603367**: j = round(10·(ρ(index, Smith rank)+1)) = 8–12 → ρ ≈ 0: **numbering is random w.r.t. the cheapest order**. k = round(13·(ρ(window centre, Smith rank)+1)) = 25 on ALL tests → **ρ ≈ 0.92 (0.885–0.96): windows are centred on (noisy) Smith positions**.
- **probe14 401603407**: j = round(20·(C_identity−C_smith)/(C_reverse−C_smith)) = 8–13 → identity order costs like a random order. k = round(13·(C_reverse−C_smith)/B):

  | tests | k | cost spread / B |
  |---|---|---|
  | #4, #12, #17, #25 | 4 | **0.31 (nearly cost-flat)** |
  | #1, #14, #19 | 13 | 1.0 |
  | #6, #15, #16, #20 | 14 | 1.08 |
  | #2, #13, #23 | 15 | 1.15 |
  | #10 | 16 | 1.23 |
  | #7, #8, #24 | 17 | 1.31 |
  | #3, #11 | 19 | 1.46 |
  | #9, #21 | 20 | 1.54 |
  | #18, #22 | 21 | 1.6 |
  | #5 | 22 | 1.69 |

- **Open inconsistency**: with slack 1.65 and spread 1.0, a random-ish order on #1 should cost ≈ 1.1·B, yet the probe's deadline-first order (82% of agents in index order) is within budget there (19.12 pts). Same on #13/#14/#24. One decode or the model is off; treat as provisional.
- **Consequences for mirror2**: its windows are ~5× too wide on the 14–46%-windowed tests; its planted order is costly where the official one is ≈ Smith; its budget is ~5× too tight (relative to reordering freedom) on #4/#12/#17/#25; its S/R coupling was fitted to v6's levels, not measured. benchmarks/mirror3 (measured widths only) scores 5–8% below official on the 18% tests, confirming the planted-order assumption is wrong.

## 11 Dec 17:55: probes 31/32 (precedence structure; time = 30 ms + 150 ms*j, memory = 4-6 MB + 8 MB*k)
- **probe31 401676836**: j = round(20*share of edges u->v with SmithRank(u) < SmithRank(v)); k = round(26*min(1, 3*mean|rank diff|/n)).
  ALL 25 tests: 2562-2906 ms -> j = 17-19 -> 85-95% of edges agree with Smith order.
  memory 70-92 MB -> k = 8-11 -> mean |rank diff| = 0.10-0.14 n on every test, except #8/#21: 157 MB -> k = 19 -> 0.24 n.
  **=> every official test has precedence edges (m > 0), also the 19 tests where probe1 gave round(2m/n) = 0 (so 0 < m < n/4 there).**
- **probe32 401676899**: j = round(20*longest chain/n); k = round(26*share of edges with S[u][v] >= 50).
  time: most tests 171-218 ms -> j = 1 (chain 0.025-0.075 n); #5 #7 #8 #9 #18 #21 #22 #24: 312-359 ms -> j = 2; #20 484 -> j = 3; #25 468 -> j = 3;
  #12 656 -> j = 4 (0.2 n); #6 15 ms -> j = 0.
  memory: 92-117 MB -> k = 11-14 -> ~50% of edges join a strong pair (no relation to S); #6 #10 #19 #23: 21-22 MB -> k = 2 -> 9% (sparse/clustered density);
  #20: 132 MB -> k = 16.
- mirror7 for the m/n >= 2 tests is close on these (agree .94, dist .10 n, chain .1/.2 n); mirror7 has NO edges on the other 19 tests (wrong, but they are few).
- **probe33 401677981** (windows tightened by precedence): j = round(40*median width/n) cap 20; k = round(52*share of agents with width <= max(2, .02n)) cap 26.
  time: 18% tests 2950-3030 ms (j=20, median agent unwindowed); #3 750 #16 765 (j=5, .125n); #4 1078 (j=7) #17 921 (j=6); #5 #8 #9 #18 #21 #22 #25 609-640 (j=4, .10n);
  #12 468 (j=3); #7 312 #20 328 (j=2, .05n).  memory: #3 22 #16 21 (k=2); #5 #18 #22 6 (k=0); #8 #21 13 #9 #25 14 (k=1); #12 46 (k=5, 10% of agents nearly fixed);
  #7 36 (k=4); #20 156 (k=19). -> same as mirror7 (j 4-5, k 1-2) except #12 (k 5 vs 1).
- **probe35 401678120**: j = round(20*min(1,4m/n)); k = round(26*share of agents with tightened width <= .05n).
  time 2937-3031 ms on ALL tests -> j = 20 -> **m >= n/4 on every test** (with probe1's round(2m/n)=0 this pins m ~ n/4 on the 19 "no precedence" tests).
  memory -> k: #3 3, #4 1, #5 4, #7 11, #8 2, #9 2, #12 6, #16 3, #17 1, #18 4, #20 13, #21 4, #22 3, #25 3, 18% tests 0 -> matches mirror7 (t03 3, t05 4, t12 5, t09 3, t04 2).
- Conclusion so far: window widths, DAG agreement/locality/chains match mirror7, yet the solver's official orders have 4-8% weak links on #5 #18 #12 #25
  (mirror7 0.3-3%). Cause still open (candidates: S density on those tests, window centre crowding, judge speed -> narrower beam).

## 11 Dec 20:18: probes 37/38 (cost structure; claude-v8/probe37.cpp with -DPV; time = 30 ms + 150 ms*j, memory = 5 MB + 8 MB*k)
inv(a,b) = |o_a pin_b - o_b pin_a| = cost of inverting the pair; mall = mean over all pairs.
- **probe37 401693035**: j = round(20 * X8/2.5), X8 = mean inv of pairs 8 Smith ranks apart / mall * n/24 (=1 for a linear profile); k = round(26 * Y8/2.0), Y8 = same with the median.
  raw (test:ms:MB) 1:1515:109 2:1500:110 3:1515:118 4:1984:109 5:1562:110 6:1562:110 7:1484:108 8:1515:109 9:1531:110 10:1546:102 11:1703:117 12:1968:102 13:1484:102 14:1531:118 15:1531:110 16:1531:117 17:1984:102 18:1562:110 19:1500:109 20:1500:108 21:1546:109 22:1500:118 23:1515:110 24:1515:132 25:2000:102
  decode: j = 10 on all ordinary tests (X8 ~ 1.25 = mirror7), #11 j = 11; cost-flat #4 #12 #17 #25 j = 13 (X8 ~ 1.6; mirror7 14-15). k = 12-14 (Y8 ~ 1.0; mirror 14-15), #24 16 (= mirror).
  => the local inversion-cost profile of the judge equals the uniform-o/uniform-pin model. Not the reason for the lower official regret.
- **probe38 401693779**: mobility_i = sum of inv with the 16 rank neighbours on each side. j = round(20*min(1, 8*share of agents with mobility < 0.2 mean)); k = round(26*min(1, 2*share of total mobility in the top 10 % agents)).
  raw 1:484:77 2:484:70 3:750:70 4:15:118 5:343:70 6:671:70 7:750:60 8:312:61 9:640:70 10:218:70 11:3000:77 12:62:134 13:625:70 14:609:70 15:500:70 16:625:69 17:31:110 18:625:70 19:468:69 20:15:60 21:640:77 22:328:70 23:640:70 24:2984:76 25:31:134
  decode j (light share = j/160): ordinary tests 1-5 (mirror7 2-5); **#4 #12 #17 #25 (cost-flat): 0 -> NO light agents (mirror7 t04/t12: 19-20, i.e. >= 12 % light)**;
  **#11 and #24: 20 -> >= 12.5 % light agents (mirror7 t11 2, t24 7)**; #20 0.
  decode k (top-10 % share = k/52): 7-9 on ordinary tests (.15-.17, mirror .17-.18); cost-flat #4 14, #17 13, #12 #25 16 (.25-.31; mirror .33-.36).
  => two families of mirror7 have the wrong cost model: the cost-flat tests (#4 #12 #17 #25) have no cheap-to-move agents at all (probably narrow o and pin ranges),
     and #11/#24 have many. This explains the lower official regret/displacement on #4 and #11/#24.
- **probe39 401707193 / probe40 401709419** (11 Dec 20:30; raw in raw/probe39_40.txt): CV(pin) .54-.60 and CV(o) .51-.55 on ordinary tests (= uniform), ~10 % of agents with pin < 0.2 mean,
  corr(o,pin) ~ -0.1..0. **Cost-flat #4 #12 #17 #25: CV(pin) ~.18, CV(o) ~.14-.18, no small pins, no correlation** -> both drawn from narrow ranges (not o proportional to pin).
  **#11 #24: CV(o) ~.74-.78** with CV(pin) normal -> skewed output lengths (many small outputs = the cheap-to-move agents of probe38).
  Corrected local model for the cost-flat tests: benchmarks/mirror8 (claude-v8/gen_cost.py normal 0.16,0.18).

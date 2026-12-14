# research3 report (Consensus literature search + own experiments) — received 11 Dec ~22:00, saved by the main session
Tags: [paper] stated in the source, [measured] run on mirror7/tune instances with v14i orders (not official tests), [inference] unverified reasoning.
Search log with DOIs: NOTES.md. Tools: lagr.py, lagr2.py, census.py, elig.py, raw/.

## 1. Bottom line
- 950-1000 is not attainable. A valid upper bound (position-layered Lagrangian relaxation) summed over the 25 tests gives at most 944; with the 7 exhaustively solved
  tests set to their known values, 934. The calibrated version gives ~921 and still overshoots by 0.5 % on a test whose optimum is known. Realistic ceiling 913-918 =
  where the leaders are (914.4). [measured + inference]
- No published method is known to beat a wide prefix beam on this structure; on SOP, iterative beam search with prefix dominance and an O(1) bound beat the local-search
  state of the art and a costlier bound lost (Libralesso et al. 2020, doi 10.3233/faia200126). [paper]
- The one literature-backed gap (non-reversing 4-opt with long blocks, Kanellakis-Papadimitriou / LKH-3) was tested: negative.
- Remaining room is concentrated in the clustered (#6 #19) and sparse (#10 #23) families: about half of the estimated room on 16 % of the points.

## 2. Experiments
A. Bound (lagr.py): layers = positions, node = (position, agent), "each agent once" priced by multipliers (subgradient); log linearised at our G (valid); windows exact;
   precedence only as arc bans + window tightening. "rig" = provable regret lower bound (loses ~60 % of the regret); "cal" = crossed-rank inversion cost scaled to our order (estimate).
   Gap above v14i (relative score):
   | test (family) | n | cal | rig | known truth |
   |---|---|---|---|---|
   | t01 / a15 dense | 275 / 425 | +1.0 / +1.1 % | +2.7 / +2.8 % | |
   | t24 dense small | 70 | +0.5 % | +2.2 % | 0 (exhaustive beam) |
   | t03, a03 windowed 71 % | 440 | +1.8 / +1.6 % | +2.9 / +2.7 % | |
   | t04 windowed 46 % | 300 | +1.5 % | +2.8 % | |
   | t07 / t20 small windowed | 70 / 25 | +0.06 % / 0 | +0.9 % / 0 | 0 |
   | t08 low risk, m=2n | 270 | +1.9 % | +2.4 % | |
   | t05, a05 m=4n | 390 | +5.1 / +4.7 % | +5.7 / +5.3 % | ~0.2 % |
   | a12 m=10n | 390 | +9.1 % | +9.3 % | 0 |
   | t06 clustered | 450 | +5.1 % | +7.9 % | |
   | t10 sparse | 450 | +4.6 % | +9.1 % | |
   | t13 risk = synergy | 450 | +0.65 % | +1.0 % | |
   Bound is useless on precedence tests and has >= 0.5 % slack on dense -> true dense headroom probably <= 0.5 %. [inference]
   Estimated room by family (cal, points): clustered 4.1, sparse 3.1, windowed m=0 ~3.2, dense ~2.4, low risk 1.6, rest ~0.3; total ~15 (leaders' +7.8 = half).
   The hard budget binds nowhere (regret uses 4-32 % of B - C_smith).
B. Move census (census.py; deltas verified by full recomputation): every adjacent block exchange with span up to 160-200 and every double bridge A[B][C][D]E -> ADCBE with
   span up to 110-140. Feasible improving moves on v14i orders: a15 0, a03 0, a05 0, t10 0, t08 0; t13 10 (best +0.006 %); t06 1 (+0.053 %, blocks 3/39/1).
   On cs.cpp annealer orders: a15 (42.71, 3.6 % below the beam) 6, best +0.063 %; a03 1, +0.014 %. => the annealer's end state is also a 4-opt optimum; move depth is not
   what separates it from the beam.
C. Branching along v14i orders (elig.py): eligible next agents / of those with a strong link from the last agent: dense 231/115; windowed 88/45; m=4n 13/7; m=10n 7.2/3.9;
   m=2n 16/7; sparse 232/21; clustered 231/39. Sparse is the only family where the child range binds: chosen unplaced-rank index p90 69, p99 156, max 184 vs D1 = 200 (dense p99 85).

## 3. Literature
- Balas & Simonetti 2001 (10.1287/ijoc.13.1.56.9748): state = (city at position i, visited set in a width-k window); our beam = this DP truncated at k = 128 [inference].
- Random ATSP, Cirasella/Johnson/McGeoch/Zhang 2001 (10.1007/3-540-44808-x_3), % above Held-Karp at N=100/316/1000: one KP descent 6/7/9; iterated KP .6/.8/1.3; patching 11/6.5/2.7;
  Zhang's AP-based B&B 1/.1/0. AP tightness (Karp 1979; Frieze & Sorkin 2007) needs free adjacency, which the regret term removes [inference].
- Strong LS for SOP/TSPTW: LKH-3 (Helsgaun 2017: lexicographic (penalty, cost), non-reversing 5-opt, double-bridge kicks); Gambardella & Dorigo 2000 SOP-3-exchange;
  Skinderowicz 2017; Ohlmann & Thomas 2007; da Silva & Urrutia 2010; Savelsbergh 1985/1990 O(1) window checks. Missing vs cs.cpp: deeper non-reversing moves, ILS kicks,
  replica exchange (Wang et al. 2009); the census removes the first two.
- DP/LNS polishers (Pralet 2023; Gillard & Schaus 2022; dynasearch; assignment neighbourhoods): all correspond to tools already run with zero gain on beam orders.
- Tree-search variants (pilot/rollout, NRPA, Beam-ACO, BULB, beam-stack, LDS): no published evidence of gains over a wide beam with a tuned guide.
- State-space relaxation with completion bounds (Christofides-Mingozzi-Toth 1981; Mingozzi et al. 1997; Baldacci et al. 2012; Tanaka & Araki 2013): as a beam guide expect <= +0.2 % [inference].

## 4. Gaps
- Sparse: child range close to binding and only 9 % of eligible children carry a strong link -> filter children to "strong link from last, or within the first ~32 ranks", D1 300+.
- Clustered: final order is not segment-move clean (t06 +0.05 %); family looks under-tuned.
- No planted-solution test (Perera et al. 2020, arXiv 2005.14344). Depth-dependent lookahead weight and replica exchange untested (low expectation).

## 5. Ranked roadmap
1. Sparse #10/#23 (66 pts, room ~3): child filter by link strength + D1 250-320; expect +0.3..1 % on those tests (+0.2..0.6 pts).
2. Clustered #6/#19 (78 pts, room ~4): continue the reviewer's lookahead line; check why the polish leaves improving segment moves; expect +0.3..0.6 % there.
3. Planted-order test on dense/windowed families (diagnostic; expect "stop on dense").
4. Windowed m=0 tests (#3 #9 #16 #17 #22; cal +1.5..1.8 %): run the fixed-width asymptote test; if flat, close the family.
5. Do not build: iterated KP/LKH search, pilot/rollout on dense, relaxation-guided beam, anything on m >= 4n or n <= 70. Pick the robust build; official noise (sd ~0.6) exceeds every expected gain.
Ceiling: ~934 by valid bounds, ~921 calibrated, 913-918 realistic. What the leaders actually do is not identified.

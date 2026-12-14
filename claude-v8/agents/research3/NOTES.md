# research3 notes (11 Dec 2026, evening)

## Access
- Consensus REST API works: `GET https://api.consensus.app/v1/search` with header `x-api-key` (key from scratchpad file, never stored here).
  `GET /v1/usage` -> plan "free", 10 papers per call, usage pool is small (1 % per search). Raw JSON of every search: raw/cons_<slug>.json.
- Helper: scratchpad cq.sh (reads key from file; raw responses do not contain the key).

## Search log
1. balas_simonetti: Balas & Simonetti 2001 (INFORMS JoC 13(1) 56-75, doi 10.1287/ijoc.13.1.56.9748); Simonetti & Balas 1996 (IPCO, doi 10.1007/3-540-61310-2_24);
   Balas 1999 "New classes of efficiently solvable generalized TSPs" (Ann OR, doi 10.1023/a:1018939709890).
2. sop_sota: Gambardella & Dorigo 2000 (HAS-SOP / SOP-3-exchange, INFORMS JoC 12(3), doi 10.1287/ijoc.12.3.237.12636); Skinderowicz 2017 (EACS + SA,
   C&OR, doi 10.1016/j.cor.2017.04.012); Helsgaun 2017 LKH-3 report; Libralesso et al. 2020 (iterative beam search SOP, doi 10.3233/faia200126, arXiv 1911.12427);
   Shobaki et al. 2023 (B&B + heuristic, doi 10.1145/3605731.3608929); Montemanni, Smith, Gambardella 2008 heuristic manipulation technique (doi 10.1016/j.cor.2007.05.003).
3. tsptw_heur: da Silva & Urrutia 2010 GVNS (doi 10.1016/j.disopt.2010.04.002); Mladenovic, Todosijevic, Urosevic 2012 GVNS (doi 10.2298/yjor120530015m);
   Lopez-Ibanez & Blum 2010 Beam-ACO (doi 10.1016/j.cor.2009.11.015); Ye, Bartolini, Schneider 2024 GVNS various objectives (doi 10.1016/j.dam.2023.12.006).
4. ibs_sop: Libralesso et al.; Lemons et al. 2022 "Beam search: faster and monotonic" (ICAPS, doi 10.1609/icaps.v32i1.19805); Kuroiwa & Beck 2023 DIDP anytime
   (doi 10.1609/icaps.v33i1.27201); Libralesso et al. 2022 IBS permutation flowshop (doi 10.1016/j.ejor.2021.10.015).
5. sa_sop: Franzin & Stutzle 2019 "Revisiting simulated annealing: a component-based analysis" (doi 10.1016/j.cor.2018.12.015).
6. tdtsp: Hansknecht, Joormann, Stiller 2021 (doi 10.3390/a14010021); Miranda-Bront et al. 2014 facets TDTSP (doi 10.1016/j.ejor.2013.05.022).
7. wct_setup: Subramanian, Battarra, Potts 2014 ILS-RVND for 1|s_ij|sum wT (doi 10.1080/00207543.2014.883472); Liu et al. 2024 neighbourhood combination search
   (doi 10.1007/s11390-023-2007-6); Gonzalez et al. 2017 scatter search (doi 10.1007/s10732-017-9325-1).
8. dynasearch: Congram, Potts, van de Velde 2002 iterated dynasearch (doi 10.1287/ijoc.14.1.52.7712); Ergun & Orlin 2006 DP in VLSN for TSP (doi 10.1016/j.disopt.2005.10.002);
   Pacheco, Martinelli, Subramanian et al. 2023 exponential-size neighbourhoods for PDTSP (Balas-Simonetti neighbourhood inside ILS, doi 10.1287/trsc.2022.1176);
   Pralet 2023 Iterated Maximum LNS for TSPTW / TD-TSPTW (doi 10.1016/j.cor.2022.106078).
9. random_atsp: Karp 1979 patching (doi 10.1137/0208045); Dyer & Frieze 1990 (doi 10.1007/bf01585751); Frieze & Sorkin 2007 (doi 10.1137/s0097539701391518);
   Bell & Frieze 2026 exact random ATSP in quasi-polynomial time whp (doi 10.1002/rsa.70052).
10. pilot: Runarsson, Schoenauer, Sebag 2012 "Pilot, rollout and MCTS methods for job shop scheduling" (doi 10.1007/978-3-642-34413-8_12).
11. nrpa: Cazenave & Teytaud 2012 NRPA for TSPTW (doi 10.1007/978-3-642-34413-8_4); Edelkamp, Gath, Cazenave, Teytaud 2013 NRPA + beam for TSPTW (doi 10.1109/scis.2013.6613251);
    Rimmel, Teytaud, Cazenave 2011 nested Monte-Carlo TSPTW (doi 10.1007/978-3-642-20520-0_51).
12. minlat: Silva, Subramanian, Vidal, Ochi 2012 GILS-RVND for MLP (doi 10.1016/j.ejor.2012.03.044); Salehipour et al. 2011 GRASP+VND (doi 10.1007/s10288-011-0153-0);
    Santana, Plastino, Rosseti 2022 data-mining GILS-RVND (doi 10.1111/itor.12774).
13. maxlns: Pralet 2023 ImaxLNS (doi 10.1016/j.cor.2022.106078): destroy while "insertion width" small, repair = DP optimal reinsertion (linear in n), perturb by random shifts;
    Gillard & Schaus 2022 LNS with decision diagrams (restricted DD = beam around incumbent; doi 10.24963/ijcai.2022/659).
14. atsp_exp: Cirasella, Johnson, McGeoch, Zhang 2001 (ALENEX, doi 10.1007/3-540-44808-x_3): best tours per class come from Zhang's AP-based algorithm or iterated Kanellakis-Papadimitriou.
15. ngroute: Christofides, Mingozzi, Toth 1981 SSR (doi 10.1002/net.3230110207); Mingozzi, Bianco, Ricciardelli 1997 DP for TSP-TWPC with bounding functions (doi 10.1287/opre.45.3.365);
    Baldacci, Mingozzi, Roberti 2012 ngL-tour relaxation TSPTW (doi 10.1287/ijoc.1110.0456); Fontaine, Dibangoye, Solnon 2023 anytime A* for TD-TSPTW (doi 10.1016/j.ejor.2023.06.001);
    Lera-Romero, Miranda-Bront, Soulignac 2022 DP for TD-TSPTW (doi 10.1287/ijoc.2022.1236).
16. ejection: Rego, Gamboa, Glover 2016 doubly-rooted stem-and-cycle for ATSP (doi 10.1002/net.21676); Glover & Rego 2018 assignment-based neighbourhoods (doi 10.1002/net.21801);
    Pesch & Glover 1997 TSP ejection chains (doi 10.1016/s0166-218x(96)00123-0).
17. sidney: Lawler 1978 (doi 10.1016/s0167-5060(08)70323-6); Correa & Schulz 2005 (doi 10.1287/moor.1050.0158); Margot, Queyranne, Wang 2003 (doi 10.1287/opre.51.6.981.24912).

## Project facts checked while reading (so the report does not re-propose them)
- Already built and negative on beam orders: bs_probe.cpp/bsdp.cpp (Balas-Simonetti K 6-12), hk.cpp (exact windows 12-16), assign.cpp (assignment neighbourhood on
  non-adjacent slots), hole.cpp, merge.cpp/mg.cpp (optimal re-merge of 2-3 subsequences), lns.cpp (beam on windows 32-200, W up to 20000), segswap, ils.cpp, recombination.
- cs.cpp annealer: array representation (rotate + prefix rebuild, O(segment) per accepted move), moves = adjacent block exchange (guided by K=6 candidate lists / random) + swap,
  geometric cooling from 1.0 to 0.01 x edge scale, hard windows / precedence (soft windows optional), landscape cap. No variable-depth / chained move, no rejection-free sampling.
18. rdp/bulb/oropt_tw/beamaco: Malandraki & Dial 1996 restricted DP for TD-TSP (doi 10.1016/0377-2217(94)00299-1); Furcy & Koenig 2005 BULB (IJCAI); Zhou & Hansen 2005 beam-stack;
    Savelsbergh 1985 (doi 10.1007/bf02022044) and 1990 (doi 10.1016/0377-2217(90)90091-o) O(1) feasibility in k-exchange with time windows; Blum 2005 Beam-ACO (doi 10.1016/j.cor.2003.11.018);
    Lopez-Ibanez & Blum 2009 Beam-ACO with stochastic sampling (doi 10.1007/978-3-642-11169-3_5).
19. ptemp / tdtsp_poly / backbone / ssdp / planted: Wang, Hyman, Percus, Caflisch 2009 parallel tempering for TSP (doi 10.1142/s0129183109013893);
    Abeledo, Fukasawa, Pessoa, Uchoa 2013 TDTSP polyhedra (doi 10.1007/s12532-012-0047-y); Godinho, Gouveia, Pesneau 2014 (doi 10.1016/j.dam.2011.11.019);
    Dong et al. 2009 pseudo-backbone contraction (doi 10.1007/978-3-642-02158-9_16); Taillard & Helsgaun 2019 POPMUSIC (doi 10.1016/j.ejor.2018.06.039);
    Tanaka & Araki 2013 SSDP exact for 1|s_ij|sum wT (doi 10.1016/j.cor.2012.07.004); Abdul-Razaq & Potts 1988 DP state-space relaxation single machine (doi 10.1057/jors.1988.26);
    Leib, Heller, Kuhn 2025 layered-graph shortest paths for single machine with setups (arXiv 2507.20611); Perera et al. 2020 Chook planted-solution generator (arXiv 2005.14344).
- Consensus usage after 27 searches: 40 % of the free monthly pool.

## Other sources read
- Libralesso et al. arXiv 1911.12427 (full text): iterative beam search (width doubling) + prefix-equivalence (same set + last => keep best) + cheap prefix bound beats DFS/LDS and
  local-search state of the art on SOPLIB; the MST bound opens 1000-10000x fewer nodes and loses; "favour search over inference".
- Cirasella et al. 2001, Fig. 1 (read from the PDF image; values read off the plot, approximate): random-matrix class "amat", % above Held-Karp bound at N = 100/316/1000/3162:
  KP4 (one variable-depth descent) ~6 / 7 / 9 / 11.5; iterated KP4 ~0.6 / 0.8 / 1.3 / 2.4; Patch ~11 / 6.5 / 2.7 / 1.9; Zhang (AP-based truncated B&B) ~1 / 0.1 / 0 / 0.
- LKH-3 report (Helsgaun 2017): asymmetric + constrained problems: penalty kept lexicographically separate (P, C); special 5-opt move generator that never reverses a segment,
  plus restricted sequential 4-/5-opt and non-sequential 4-/6-opt; double-bridge kicks; population 10.

## Own experiment (11 Dec ~20:50): position-layered Lagrangian relaxation, research3/lagr.py
Relax "every agent exactly once" in the layered network (position p, agent at p); price agents with multipliers (subgradient). Arc value = S/(Q+G0) - 0.002 R (log linearised at
our G0: valid upper bound), windows exact (tightened by the precedence closure), arcs i->j forbidden when j must precede i, no other precedence. Position cost:
 rig = 0.5 * (sum of the |p - rank| smallest inversion costs of the agent on the proper side) -> VALID lower bound on regret (each inverted pair is seen from both ends);
 cal = kappa * (inversion costs with the ranks crossed), kappa fitted on our order (0.93-0.97) -> estimate, not a bound.
One pass = O(n^3) numpy, ~0.1-0.4 s; 400-600 passes. Gap = bound - our objective (log units ~ relative score).
 tune a15 (dense, v14i 44.27):          cal +1.10 %   rig +2.77 %
 tune a03 (71 % windowed, 35.59):       cal +1.62 %   rig +2.73 %
 tune a05 (m = 4n, 30.25):              cal +4.73 %   rig +5.34 %
 tune a12 (m = 10n, 27.52):             cal +9.14 %   rig +9.26 %
The relaxed walk still repeats agents (270-300 distinct of 390-440), so no primal solution falls out. Logs: raw/log_*.txt.

## Own experiments, 11 Dec 21:00-22:00 (scripts in this folder: lagr.py, lagr2.py, census.py, elig.py; logs in raw/)
Points = 100 exp(objective)/U, so a gap in objective units is a relative score gap.

### A. Position-layered Lagrangian bound on mirror7 (t-index = official test index) and tune; v14i orders; 180-600 subgradient passes
 test (family)                          n    cal (estimate)   rig (valid bound)   known truth
 t01 dense                              275  +0.99 %          +2.73 %
 a15 dense                              425  +1.10 %          +2.77 %
 t24 dense small                        70   +0.50 %          +2.15 %             0 (exhaustive beam, FINDINGS 21:15)
 t03 / a03 71 % windowed                440  +1.76 / +1.62 %  +2.86 / +2.73 %
 t04 46 % windowed                      300  +1.49 %          +2.79 %
 t07 windowed small                     70   +0.06 %          +0.92 %             0 (exhaustive beam)
 t20 windowed small                     25   0                0                   0
 t08 m=2n low risk                      270  +1.88 %          +2.44 %
 t05 / a05 m=4n                         390  +5.08 / +4.73 %  +5.69 / +5.34 %     about 0.2 % (W=50000 asymptote)
 a12 m=10n                              390  +9.14 %          +9.26 %             0 (state space exhausted)
 t06 clustered                          450  +5.14 %          +7.87 %
 t10 sparse                             450  +4.61 %          +9.13 %
 t13 risk = synergy                     450  +0.65 %          +1.03 %
Slack of the relaxation where the truth is known: 0.5 % (cal) / 2.2 % (rig) on a 70-agent dense test, 5-9 % on precedence tests (precedence is not in the relaxation).
Sum over the 25 official tests (family values, points scaled to 906.6): rig 944.0, cal 930.1; with the 7 exhaustively solved tests set to their known values: rig 933.7, cal 921.3.
Budget: not binding on any instance (our regret uses 4-32 % of B - C_smith), so a budget multiplier would not tighten the bound (lagr2.py has it).

### B. Census of non-reversing segment moves (census.py; formulas checked against full recomputation, error 4e-16)
All adjacent block exchanges A[B][C]E -> ACBE with span <= 160-200 and all double bridges A[B][C][D]E -> ADCBE with span <= 110-140, every block length.
 order                         block exch. positive (linearised)   double bridge positive   feasible and truly improving
 a15 dense, v14i               1                                    4                        0
 a03 windowed, v14i            20                                   2                        0
 a05 m=4n, v14i                229                                  338                      0
 t10 sparse, v14i              4                                    3                        0
 t08 low risk, v14i            64                                   56                       0
 t13 risk = synergy, v14i      17                                   4                        10, best +0.006 %
 t06 clustered, v14i           36                                   49                       1, +0.053 %
 a15, cs.cpp annealer (42.71)  18                                   19                       6, best +0.063 %
 a03, cs.cpp annealer (34.62)  114                                  68                       1, +0.014 %
=> the double bridge with long blocks (the one neighbourhood that was missing from the local-optimality list) is empty on beam orders, and nearly empty on annealer orders
   that are 3.6 % worse. Deeper single segment moves are not what separates the annealer from the beam.

### C. Effective branching along the v14i order (elig.py): eligible next agents / inside the first 128 unplaced ranks / eligible with a strong link from the last agent
 a15 dense 231 / 109 / 115;  a03 windowed 88 / 50 / 45;  a05 m=4n 13 / 13 / 7.0;  a12 m=10n 7.2 / 7.2 / 3.9;  t08 m=2n 15.6 / 15.4 / 6.6;
 t10 sparse 232 / 109 / 21;  t06 clustered 231 / 103 / 39.
 Chosen unplaced-rank index, p90 / p99 / max: a15 39/85/123, a03 29/49/87, a05 17/36/58, a12 14/27/38, t10 69/156/184, t06 54/110/123.

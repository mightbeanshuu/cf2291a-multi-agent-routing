# Link-chaining catalogue: why local search loses to constructive beam on random asymmetric link matrices, and what to try

Scope: general OR / metaheuristics / ATSP / sequencing literature only (nothing about the live contest).
Problem shape used for verdicts: Hamiltonian path over n=275-450 jobs, maximise sum of directed link values
w_ij = S_ij - c*R_ij (iid-like dense, c~100-150; sparse variant ~9 % strong pairs) minus a single-machine
weighted-completion term (pairwise inversion cost |O_i p_j - O_j p_i|, Smith order optimal), position windows,
~n/4 precedence arcs. Beam: 70.7 per link. SA (Or-opt, or-3opt top-8, segment exchange, 11M prop/s): 65-69 per link
at identical cost; SA from the beam order finds nothing; T0>=30 melts.

Status tags: [DEAD] = team already tried and found dead. [PART] = partly covered by existing code.
[NEW] = untried. Verdict scale: HIGH / MED / LOW for closing the LINK-CHAINING gap specifically.

Numbers I quote from papers were read by me for Zhang 2004 (AP vs ATSP table). Others are from memory of
well-known papers and are hedged where I am not sure of exact figures.

---------------------------------------------------------------------------------------------------
## (A) Move operators and variable-depth neighbourhoods for ATSP / sequencing
---------------------------------------------------------------------------------------------------

A1. Or-opt (move a segment of 1-3 jobs, no reversal). Or 1976, PhD thesis, Northwestern Univ. [DEAD as the main engine]
    Verdict LOW: 3 new arcs, and one of them (the bridge pred(seg)->succ(seg)) is FORCED, not chosen from a
    candidate list, so on a random matrix it is on average a mean-value arc (E[w] ~ 50 - c/2 ~ -12 for c=125).
    This is the core of the problem (see theory section).

A2. Reversal-free 3-opt ("or-3opt", swap two adjacent segments: A B C D -> A C B D). Lin 1965 (Bell Syst Tech J 44);
    ATSP 3-opt in Johnson et al. 2002 (chapter cited in theory section). [DEAD]
    Verdict LOW: two new arcs can come from candidate lists, the third is forced. Same closure lottery.

A3. 2-opt / 2h-opt / or-2opt with reversal. Croes 1958 (Oper Res 6:791-812). [DEAD]
    Verdict LOW: reversal flips every arc in the segment; on an asymmetric matrix each flipped arc is a fresh
    random draw. Useless here, as expected.

A4. Double-bridge (segment exchange A C B D with 4 cuts; reversal-free 4-opt, the "non-sequential" move).
    Martin, Otto, Felten 1991, Complex Systems 5:299-326; also the "bridge" move in Kanellakis-Papadimitriou 1980. [PART]
    Verdict MED as a KICK (it is orientation-preserving, so ideal for ATSP), LOW as an improving move: 3 arcs
    can be candidate-chosen, the 4th is forced.

A5. Kanellakis-Papadimitriou (KP) local search for ATSP: Lin-Kernighan adapted to directed tours. Builds a
    sequential chain of reversal-free 3-exchanges (odd alternating paths), continues while partial gain > 0,
    keeps the best prefix of the chain; plus double-bridge moves.
    Kanellakis & Papadimitriou 1980, Oper Res 28(5):1086-1099, doi:10.1287/opre.28.5.1086. [NEW]
    Verdict HIGH: variable depth is exactly what fixes the forced-closure problem: the chain is allowed to dig
    a temporary hole and keeps extending until the closing arc is a good one. Standard KP needs a reduced-cost
    candidate list (B2) to be strong.

A6. LKH on ATSP via the Jonker-Volgenant 2n-node transformation (each job split into in/out copies joined by
    a -M edge), 5-opt sequential basic move, alpha-nearness candidates.
    Jonker & Volgenant 1983, Oper Res Lett 2(4):161-163; Helsgaun 2000, EJOR 126(1):106-130;
    Helsgaun 2009, Math Prog Comp 1:119-163 (general k-opt submoves). http://webhotel4.ruc.dk/~keld/research/LKH/ [NEW]
    Verdict HIGH as an OFFLINE ORACLE (how much better can the links get under the same windows?),
    LOW for the contest itself (code size and time). The 2n trick doubles depth, so 5-opt on 2n nodes ~ 2-3 real arcs
    per level, but the variable depth still wins.

A7. LKH-3 constraint handling by penalty (SOP precedence, TSPTW windows handled as a penalty that is minimised
    lexicographically before cost). Helsgaun 2017, "An extension of LKH to constrained TSP and VRP", Roskilde tech report. [NEW]
    Verdict MED (oracle): lets the oracle in A6 respect windows and precedence; the weighted-completion term
    is not arc-additive, so approximate it by a Smith band (see G13).

A8. Ejection chains (node ejections with a reference structure that keeps a near-tour feasible at every level).
    Glover 1996, Discrete Appl Math 65:223-253, "Ejection chains, reference structures and alternating path methods
    for TSPs". [NEW]
    Verdict HIGH: each ejection picks the new arc from a candidate list and the trial closure is checked at every
    level, so the move only commits when the closure is good: it fixes the forced-arc problem directly.

A9. Stem-and-cycle (S&C) ejection chains. Rego 1998, EJOR 106:522-538; Gamboa, Rego, Glover 2006, C&OR 33:1154-1172. [NEW]
    Verdict MED: very strong on STSP. A directed variant must forbid the reversals that the symmetric
    trial-solution rules use, which removes some of its power.

A10. Survey of leading LK / ejection-chain methods. Rego, Gamboa, Glover, Osterman 2011, EJOR 211(3):427-441. [ref]
     Verdict: a reading map for A5-A9.

A11. Dynasearch: a DP picks the best set of mutually independent swaps or insertions along the sequence in one pass.
     Congram, Potts, van de Velde 2002, INFORMS JOC 14(1):52-67 (single-machine total weighted tardiness);
     Grosso, Della Croce, Tadei 2004, Oper Res Lett 32:68-72 (enhanced dynasearch). [NEW]
     Verdict MED-LOW for links: it compounds many small improving moves but each is still a fixed-k move with a
     forced arc. Good for the completion-cost part, which is what it was built for.

A12. Very large-scale neighbourhood search (VLSN) survey. Ahuja, Ergun, Orlin, Punnen 2002, Discrete Appl Math 123:75-102. [ref]
     Verdict: the right family. Exponential neighbourhoods searched by matching, DP or shortest path pick
     MANY arcs jointly, which is what link chaining needs.

A13. Assignment ("ASSIGN") neighbourhood: remove an independent set of k jobs (e.g. every other job in a window),
     then reinsert all of them optimally into the k gaps by one k x k assignment problem (cost of job x in gap g =
     w(a_g,x) + w(x,b_g) - w(a_g,b_g) plus that position's cost delta). That is k! orderings searched in O(k^3).
     Sarvanov & Doroshko 1981; Gutin 1999, C&OR 26:313-320 (https://www.sciencedirect.com/science/article/abs/pii/S0305054898000641);
     Punnen 2001 (generalisation). [NEW]
     Verdict HIGH (top pick): all 2k new arcs are chosen JOINTLY by an exact matching, so no arc is forced. It is
     the local version of the theory that random ATSP ~ AP. The ordering cost between two reinserted jobs is
     quadratic (QAP-like), so linearise it around the current order, then evaluate the result exactly and accept only
     if it really improves.

A14. Extended ASSIGN with sub-paths: remove sub-paths (chains of strong links) instead of single jobs, reassign
     them to gaps by AP. Gutin et al. 2005, J Heuristics 11:501-505, "Further extension of the TSP assign neighborhood"
     (https://link.springer.com/article/10.1007/s10732-005-3487-y). [NEW]
     Verdict HIGH: chains move as units (link-preserving), and the gap arcs are chosen jointly.

A15. Pyramidal or "twisted" exponential neighbourhoods solved by DP (the best tour that is pyramidal with respect to
     the current order). Carlier & Villon 1990, RAIRO 24:245-253; Deineko & Woeginger 2000, Math Prog 87:519-542;
     Ergun & Orlin 2006, Discrete Optim 3:78-85. [NEW]
     Verdict LOW: pyramidal reorders move jobs far, so the displacement cost explodes. Ergun-Orlin's
     "compounded swaps / insertions" DP neighbourhoods are the usable sub-case (overlaps A11).

A16. Balas-Simonetti DP neighbourhood (best tour in which no job moves more than k positions; linear time for fixed k).
     Balas & Simonetti 2001, INFORMS JOC 13(1):56-75. [DEAD]
     Verdict: dead in our tests. Likely reason: the optimal re-linking needs displacements larger than the k we can
     afford (state space ~ k 2^k).

A17. Cyclic transfer / cyclic exchange: an improvement graph whose negative (here positive) cycles are multi-job
     relocations found by label-correcting search. Thompson & Psaraftis 1993, Oper Res 41(5):935-946;
     Ahuja, Orlin, Sharma 2001 (capacitated MST VLSN). [NEW]
     Verdict MED-HIGH: a cyclic relocation of 3-6 jobs with every created arc a candidate arc is the
     "assignment-like" joint move. Overlaps A13, but it can span the whole sequence rather than one window.

A18. SOP-3-exchange: lexicographic, orientation-preserving 3-exchange with O(1) precedence checks by labelling and
     a don't-push stack. Gambardella & Dorigo 2000, INFORMS JOC 12(3):237-255. [PART]
     Verdict LOW for links (it is or-3opt); useful only as the precedence-check trick.

A19. Neighbour lists plus don't-look bits. Bentley 1992, ORSA JOC 4(4):387-411. [PART]
     Verdict LOW: it changes scheduling, not reach.

A20. GENI / GENIUS generalised insertion (insert between two non-adjacent candidates and reconnect).
     Gendreau, Hertz, Laporte 1992, Oper Res 40(6):1086-1094. [NEW]
     Verdict LOW: the symmetric version relies on reversals; the orientation-preserving subset reduces to or-3opt.

A21. Node swap / interchange (4 to 6 arcs changed). Standard. [PART]
     Verdict LOW: 2 forced arcs, so the closure lottery is even worse.

A22. Block moves for sequence-dependent setups (block insertion and block swap with intelligent end selection) inside GVNS.
     Kirlik & Oguz 2012, C&OR 39(7):1506-1520 (1|s_ij|sum w_j T_j). [PART]
     Verdict LOW-MED: same family as our segment exchanges.

A23. Chained LK (LK plus double-bridge kicks, with kicks chosen by random walk or locally).
     Applegate, Cook, Rohe 2003, INFORMS JOC 15(1):82-92. [NEW for the ATSP variant]
     Verdict MED: only after A5 or A8 exists. Our SA is a chained 3-opt, which is weaker.

A24. LK breadth / backtracking (try the top 5 at level 1, top 3 at level 2, ...). Johnson & McGeoch 1997 (LK-JM).
     Verdict: a tuning knob of A5. Breadth at the first two levels is what finds rare good closures.

A25. Or-opt with exhaustive best-insertion over ALL positions in O(n) (prefix sums of the inversion cost; LOP-style
     insertion sweep). Schiavinotto & Stützle 2004 (cited at G6). [PART]
     Verdict LOW-MED: it fixes the "top-8 only" reach for single jobs, but the forced bridge remains.

A26. Segment reversal of the matrix (solve the transposed problem backwards: links w_ji, reversed cost).
     Folklore. [NEW]
     Verdict LOW-MED: cheap diversity; a different set of local optima.

---------------------------------------------------------------------------------------------------
## (B) Candidate-set theory
---------------------------------------------------------------------------------------------------

B1. Alpha-nearness: alpha(i,j) = increase of the 1-tree lower bound when arc (i,j) is forced in; candidates are the
    smallest alpha, not the cheapest arcs. Helsgaun 2000, EJOR 126:106-130. [NEW]
    Verdict HIGH (through B2): on random matrices the cheapest arcs often point at heads that the optimum
    gives to someone else. Alpha measures how compatible an arc is with a globally consistent structure.

B2. AP reduced costs as the ATSP "alpha": solve the max-weight assignment once (Hungarian, O(n^3), a few ms at n=450),
    then rank arc i->j by the reduced cost rc_ij = u_i + v_j - w_ij (0 on AP arcs). Carpaneto, Dell'Amico, Toth 1995,
    ACM TOMS 21(4):394-409; Fischetti, Lodi, Toth 2002, "Exact methods for the ATSP", in Gutin & Punnen (eds),
    The TSP and its Variations. [NEW as a candidate-list source; residual-AP SCORING in the beam was DEAD]
    Verdict HIGH: theory (Frieze-Sorkin) says optimal-tour arcs have tiny reduced cost w.h.p. Top-8 by reduced cost
    differs from top-8 by raw w in exactly the contested-head cases where link chaining fails.

B3. Reduced-cost arc elimination: drop arc (i,j) if AP_bound - rc_ij < best known (exact for the pure link part).
    Same refs as B2. [NEW]
    Verdict MED: with the cost term it is only heuristic, but it shrinks the move space a lot.

B4. Quadrant / geometric neighbours. Johnson & McGeoch 1997. [n/a]
    Verdict DEAD by construction: there is no geometry.

B5. POPMUSIC-generated candidates: union of arcs that appear in solutions of many small sub-problems.
    Taillard & Helsgaun 2019, EJOR 272(2):420-429 (https://rucforsk.ruc.dk/ws/files/75890828/popmusic_for_the_travelling_salesman_problem.pdf). [NEW]
    Verdict MED-HIGH: transplanted, "candidate arcs = arcs chosen by many beam runs or window beams". It makes SA
    search the arcs a constructive method likes.

B6. Tour merging: the exact best tour inside the union graph of K good tours, by DP on a branch decomposition
    (union graphs have small width). Cook & Seymour 2003, INFORMS JOC 15(3):233-248. [NEW; plain recombination/splice DEAD]
    Verdict MED-HIGH: stronger than GPX or splice because it is exact over the union. The directed union of
    beam and SA tours is sparse; the cost term needs the band trick (G13) or exact evaluation inside the DP over
    positions.

B7. Learned candidate sets: a sparse graph network scores arcs, LKH uses them. Xin et al. 2021, NeurIPS, "NeuroLKH",
    arXiv:2110.07983. [n/a]
    Verdict LOW (training infrastructure), but the lesson matters: learned or statistical candidate sets beat
    alpha-only sets.

B8. Heat-map candidates without learning: Xia et al. 2024, ICML position paper "Rethinking post-hoc search-based
    neural approaches for solving large-scale TSP" (a simple softmax heat map does as well as GNN heat maps for
    MCTS k-opt). [NEW]
    Verdict MED: build the heat map from beam statistics (arc frequency over final-layer states); use it as SA
    candidates and as the sampling bias of moves.

B9. In-lists as well as out-lists (best predecessors of each j), so the closing arc can also be enumerated from a
    list. Johnson & McGeoch 3-opt-JM style enumeration. [PART?]
    Verdict MED: needed for "closure-first" enumeration (B10).

B10. Closure-first ("bridge-aware") enumeration: index the "extractable" segments, those whose removal creates a good
     bridge pred->succ (w(pred,succ) in the top-K in-list or out-list), and pick or-opt / or-3opt moves only among
     them, so that ALL new arcs are candidate arcs. Engineering idea that follows Bentley 1992 and Johnson-McGeoch;
     I found no single source for it. [NEW]
     Verdict HIGH-MED, cheap: turns the forced-arc lottery into a lookup. Kill test below (#1b).

B11. Band-filtered and cost-aware candidates: keep arc i->j only if the Smith-rank distance |rk(i)-rk(j)| <= b
     (b = the 95th percentile of displacement in beam solutions) and it respects precedence and windows. Score it
     as w_ij - lambda*E[cost of placing j right after i]. Standard "granular neighbourhood" logic: Toth & Vigo 2003,
     INFORMS JOC 15(4):333-346, "The granular tabu search". [NEW]
     Verdict HIGH, cheap: if many of the top-8 slots by raw w point at cost-infeasible partners, then SA's
     EFFECTIVE candidate list is 2-3 arcs, while the beam sees every feasible partner. This could be the whole gap.

---------------------------------------------------------------------------------------------------
## (C) Constructions and tree searches that already chain links
---------------------------------------------------------------------------------------------------

C1. Assignment + Karp patching: solve the AP (a cycle cover), then repeatedly merge the two cycles whose cheapest
    2-arc patch loses least (largest cycle first). Karp 1979, SIAM J Comput 8(4):561-573. [NEW as construction]
    Verdict HIGH: asymptotically optimal on iid random ATSP. With a Smith band (AP restricted to |rk diff| <= b,
    windows and precedence as forbidden arcs) it gives a link-optimal fragment set that the cost term can then order.

C2. Karp-Steele patching (KSP) and Glover-Gutin-Yeo-Zverovich (GGYZ) heuristics: "contract-or-patch" (COP) and
    recursive path contraction (RPC). Glover, Gutin, Yeo, Zverovich 2001, EJOR 129(3):555-568
    (https://www.sciencedirect.com/science/article/abs/pii/S0377221799004683); Karp & Steele 1985 in
    Lawler et al. (eds), The TSP. [NEW]
    Verdict HIGH: among the best construction heuristics for ATSP in the Johnson et al. 2002 study. COP contracts
    short AP cycles' best paths and recurses, which is a principled "chain strong links, then sequence chains".

C3. Zhang's truncated depth-first branch-and-bound with AP bounds (stop at the first leaf, or after a node budget).
    Zhang 2000, AAAI, "Depth-first branch-and-bound versus local search: a case study"; also in Johnson et al. 2002. [NEW]
    Verdict HIGH as EVIDENCE, MED as a method: Zhang reported truncated DFBnB beating local search on random
    asymmetric matrices. That is the same phenomenon we see (constructive beats LS).

C4. Greedy arc selection (multi-fragment) for ATSP. Bentley 1992; analysed in Johnson et al. 2002. [NEW]
    Verdict LOW alone: Gutin, Yeo, Zverovich 2002, Discrete Appl Math 117:81-86 ("Traveling salesman should not be
    greedy") show greedy can return the unique worst tour. Fine as a fragment seed inside a band.

C5. Nearest-neighbour / best-successor. Baseline. [DEAD-ish]
    Verdict LOW.

C6. Clarke-Wright savings adapted to directed paths. Clarke & Wright 1964, Oper Res 12:568-581. [NEW]
    Verdict LOW: myopic pairwise merges.

C7. Regret insertion. Potvin & Rousseau 1993 (EJOR 66:331-340). [DEAD]
    Verdict LOW, confirmed.

C8. Cheapest / farthest insertion. Rosenkrantz, Stearns, Lewis 1977, SIAM J Comput 6:563-581. [NEW]
    Verdict LOW: insertion has the same "bridge arc" problem as or-opt.

C9. Beam search / filtered beam search. Ow & Morton 1988, Int J Prod Res 26(1):35-62. [PART: our strongest method]
    Verdict: the baseline to beat or to embed.

C10. Restricted DP (DP over (set, last job) states, keeping only the H best states per stage; that is, beam search
     with exact state dominance). Malandraki & Dial 1996, EJOR 90(1):45-55
     (https://www.sciencedirect.com/science/article/pii/0377221794002991). [NEW?]
     Verdict HIGH (cheap): two prefixes with the same job set and the same last job are interchangeable for the
     future. With exact prefix cost (the inversion cost of a prefix depends only on its set and order) we can
     merge them and keep the better one. That frees beam width spent on duplicates.

C11. Iterative / anytime beam search with doubling width, used as the main solver for the sequential ordering
     problem (ATSP + precedence). Libralesso, Bouhassoun, Cambazard, Jost 2020, ECAI, "Tree search for the
     sequential ordering problem" (https://hal.science/hal-02374896/document); Libralesso, Focke, Secardin, Jost 2022,
     EJOR, "Iterative beam search algorithms for the permutation flowshop" (arXiv:2009.05800). [PART]
     Verdict HIGH as evidence: on SOP (our closest classic relative) a simple iterative beam with prefix dominance
     was competitive with the best metaheuristics. Also MED as a method: run widths 1, 2, 4, ... until time is up,
     reusing bounds.

C12. Beam-stack search (complete, anytime beam with backtracking). Zhou & Hansen 2005, ICAPS. [NEW]
     Verdict MED: a systematic way to spend leftover time on alternatives to early beam decisions.

C13. Pilot method: at each step, evaluate every candidate by running a cheap greedy completion. Duin & Voss 1999,
     Networks 34(3):181-191; Voss, Fink, Duin 2005, J Heuristics 10:591-... ("Looking ahead with the pilot method"). [NEW]
     Verdict MED: lookahead fixes greedy myopia, but the beam already has breadth. Pilot on the beam's frontier
     costs n times more.

C14. Rollout algorithms (a base heuristic improved by one-step lookahead with its own simulation, with a guarantee
     of no worse than the base). Bertsekas, Tsitsiklis, Wu 1997, J Heuristics 3:245-262. [NEW]
     Verdict MED: use the beam as the base policy, then rollout at the weakest decisions only (late positions).

C15. Limited discrepancy search (explore solutions that deviate from the heuristic at <= d decisions).
     Harvey & Ginsberg 1995, IJCAI. [NEW]
     Verdict MED: complementary to beam. Diversity is spent at decision points rather than spread across the width.

C16. Bidirectional construction (grow a prefix and a suffix, then join). For flowshop: Libralesso et al. 2022
     (bi-directional branching). [NEW]
     Verdict MED-HIGH: a prefix beam has poor final links (end effect: nobody good is left). A bidirectional beam
     splits the end damage into the middle, where many partners remain.

C17. NRPA, Nested Rollout Policy Adaptation: nested levels of rollouts with a softmax policy over
     (previous job -> next job) codes, adapted online toward the best sequence found. Rosin 2011, IJCAI;
     Cazenave & Teytaud 2012, LION, "Application of NRPA to the TSPTW" (https://link.springer.com/chapter/10.1007/978-3-642-34413-8_4);
     Cazenave 2020, "Generalized NRPA" (prior bias = heuristic, arXiv:2003.10024); Dang et al. 2023, AAAI
     (warm-start NRPA with optimal stopping, https://ojs.aaai.org/index.php/AAAI/article/view/26459/26231). [NEW]
     Verdict HIGH: NRPA LEARNS ARC PREFERENCES, which is literally "which links chain well", and it is
     constructive (no forced arcs). It reached best-known results on TSPTW benchmarks. GNRPA bias = w_ij/tau plus
     the exact incremental cost.

C18. MCTS / UCT for sequencing. Browne et al. 2012, IEEE TCIAIG survey. [NEW]
     Verdict LOW-MED: NRPA is the better MCTS variant for single-player sequencing.

C19. GRASP construction (randomised restricted candidate list). Feo & Resende 1995, J Global Optim 6:109-133. [NEW]
     Verdict LOW alone.

C20. Repeated assignment (solve AP, keep one representative per cycle, recurse, splice): log2 n approximation.
     Frieze, Galbiati, Maffioli 1982, Networks 12:23-39. [NEW]
     Verdict MED: a structured patching order; COP (C2) is usually better.

C21. Minimum path cover by bipartite matching on the STRONG-pair digraph (sparse instances): the maximum number of
     strong links in any Hamiltonian path is at most the maximum matching (out-copies to in-copies), found by
     Hopcroft-Karp; the cycles in the matching are then patched. Ntafos & Hakimi 1979, IEEE TSE (path covers);
     Hopcroft & Karp 1973, SIAM J Comput 2:225-231. [NEW]
     Verdict HIGH on the sparse (~9 % strong pairs) instance: an exact upper bound on how many strong links are
     achievable, and a fragment set that attains it.

C22. Lookahead with an AP-bound completion ("residual AP") in the beam. [DEAD]

C23. Beam with local-improvement of partial solutions: "recovering beam search". At each level, partial solutions
     are improved by interchanges on their tail before filtering. Della Croce, Ghirardi, Tadei 2004, J Heuristics
     10(1):89-104; Valente & Alves 2005, Comput Ind Eng 48:363-375. [NEW]
     Verdict HIGH-MED: fixes the beam's own early mistakes without losing its chaining ability, and it puts the
     local search where it helps (inside construction).

C24. Stochastic beam with Gumbel-top-k sampling without replacement. Kool, van Hoof, Welling 2019, ICML,
     "Stochastic beams and where to find them". [NEW]
     Verdict LOW-MED: a diversity source for multiple beam runs that feed B5, B6 and F10.

C25. Diverse beam search (a penalty for siblings sharing the same last job or arc). Vijayakumar et al. 2018, AAAI. [NEW]
     Verdict LOW-MED.

C26. Beam guided by a learned cost-to-go (a regression on features of the remaining set, fitted offline on
     instances from the same iid generator). Huber & Raidl 2021, LOD, "Learning beam search: utilizing machine
     learning to guide beam search for solving combinatorial optimization problems". [NEW]
     Verdict MED-HIGH: our instances are iid-like, so a value function fitted offline transfers. A linear model of
     ~10 features is enough, and it replaces the dead residual-AP score with a calibrated one.

C27. Composite dispatching index with setups (ATCS: priority = ratio term x exp(-setup / (k2 * mean setup))).
     Lee, Bhaskaran, Pinedo 1997, IIE Trans 29(1):45-52. [NEW?]
     Verdict MED: a principled one-line guidance rule that combines the Smith ratio and the link value
     multiplicatively. Tune k2 by grid search.

---------------------------------------------------------------------------------------------------
## (D) Acceptance, annealing and landscape techniques
---------------------------------------------------------------------------------------------------
General verdict for this whole section: these change WHICH barriers are crossed, not the SHAPE of the move. The
barrier here is structural (a forced arc worth about -80 relative to a good link), so the expected gain is small.
Exceptions: D17 (guided LS) and D11 (smoothing), which reshape the objective that the moves see.

D1. Late acceptance hill climbing (LAHC). Burke & Bykov 2017, EJOR 258(1):70-78. [NEW] LOW.
D2. Threshold accepting. Dueck & Scheuer 1990, J Comput Phys 90:161-175. [NEW] LOW.
D3. Record-to-record travel. Dueck 1993, J Comput Phys 104:86-92. [NEW] LOW.
D4. Great deluge. Dueck 1993 (same paper). [NEW] LOW.
D5. Step counting hill climbing. Bykov & Petrovic 2016, J Scheduling 19:479-492. [NEW] LOW.
D6. Parallel tempering / replica exchange. Swendsen & Wang 1986, PRL 57:2607; Hukushima & Nemoto 1996,
    J Phys Soc Jpn 65:1604-1608. [NEW] MED-LOW: hot replicas cross the -80 barriers and swaps bring the results down.
    At 11M proposals/s, 8 replicas are affordable. Worth one cheap test, but SA from the beam found nothing at any
    T below the melting point.
D7. Population annealing. Hukushima & Iba 2003, AIP Conf Proc 690; Machta 2010, PRE 82:026704. [NEW] LOW-MED.
D8. Tabu search with frequency-based (long-term) memory. Glover 1989/1990, ORSA JOC 1:190-206 and 2:4-32;
    Glover & Laguna 1997, book. [NEW] LOW-MED: making recently removed arcs tabu forces exploration of new chains,
    but it does not solve closure.
D9. Reactive tabu. Battiti & Tecchiolli 1994, ORSA JOC 6(2):126-140. [NEW] LOW.
D10. Noising methods (add decreasing noise to the data or to the deltas). Charon & Hudry 1993, Oper Res Lett
     14(3):133-137; 2001, EJOR 135(1):86-101. [NEW] LOW-MED.
D11. Search-space smoothing: solve a sequence of smoothed matrices, w^(a) = mean + sign(w - mean)*|w - mean|^a
     with a rising to 1. Gu & Huang 1994, IEEE Trans SMC 24(5):728-735; Schneider et al. 1997, Physica A 243:77-88. [NEW]
     MED: on the smoothed matrix the forced arc's expected loss is smaller, so chains can form; then sharpen.
     A cheap test.
D12. Stochastic tunnelling (transform the energy with 1 - exp(-g(E - E_best))). Wenzel & Hamacher 1999, PRL 82:3003. [NEW] LOW.
D13. Wang-Landau / flat-histogram sampling. Wang & Landau 2001, PRL 86:2050. [NEW] LOW.
D14. Landscape diagnostics: big-valley / fitness-distance correlation; random-landscape correlation length for TSP
     moves. Boese, Kahng, Muddu 1994, Oper Res Lett 16(2):101-113; Stadler & Schnabl 1992, Phys Lett A 161:337-344;
     Jones & Forrest 1995, ICGA (FDC). [NEW, diagnostic]
     MED as a diagnostic: measure the arc-overlap distance between SA local optima, the beam solution and their
     objective values. If there is no correlation (no big valley), population and recombination methods are hopeless
     and constructive or VLSN methods are the way, which is consistent with EAX being dead.
D15. Iterated local search with adaptive kick strength. Lourenco, Martin, Stutzle 2003, in Handbook of
     Metaheuristics. [PART] LOW-MED.
D16. VNS / GVNS / RVND. Mladenovic & Hansen 1997, C&OR 24(11):1097-1100; Subramanian et al. 2010 (RVND). [PART] LOW-MED.
D17. Guided local search (GLS): penalise features (here: WEAK arcs present in the current local optimum) with
     utility = badness/(1 + penalty) and search the augmented objective. Voudouris & Tsang 1999, EJOR 113(2):469-499. [NEW]
     MED-HIGH: it directly pushes the search to replace weak links. On TSP, GLS plus 2-opt was competitive with
     much stronger LK variants. Cheap to add to an O(1)-delta SA.
D18. GRASP plus path relinking; scatter search. Resende & Ribeiro 2005 (chapter); Glover, Laguna, Marti 2000,
     Control & Cybernetics 29(3):653-684. [PART: recombination dead] LOW.
D19. Rejection-free / n-fold-way Monte Carlo: at low T, pick among ALL candidate moves with Boltzmann weights
     instead of rejecting 99.9 % of proposals. Bortz, Kalos, Lebowitz 1975, J Comput Phys 17:10-18. [NEW]
     LOW-MED: it makes the low-T phase exhaustive, but it is still the same neighbourhood.
D20. Simulated quantum annealing (path-integral replicas). Martonak, Santoro, Tosatti 2004, PRE 70:057701. [NEW] LOW.
D21. Strategic oscillation (cross the feasibility boundary of windows and precedence with an adaptive penalty).
     Glover & Hao 2011, Ann Oper Res 183:163-173. [NEW] LOW-MED: infeasible shortcuts can open chains that are blocked
     by windows.
D22. Reverse homotopy on the cost multiplier: start link-only (multiplier ~0) so that chains form, then raise it to 1.
     The opposite of our 2.5 -> 1 schedule; continuation methods. [NEW? compressed annealing DEAD]
     LOW-MED: chains formed without cost get torn apart as the cost rises, unless they move as blocks (G4).
D23. Basin hopping / monotonic basin hopping. Wales & Doye 1997, J Phys Chem A 101:5111; Leary 2000,
     J Global Optim 18:367-383. [=ILS] LOW.

---------------------------------------------------------------------------------------------------
## (E) Decomposition and matheuristics
---------------------------------------------------------------------------------------------------

E1. Window AP plus patching as an LNS move: free a window of L positions, solve AP on the freed jobs with the two
    boundary jobs fixed, patch the cycles (C1) and splice back. Karp 1979 + Shaw 1998 (LNS). [NEW]
    HIGH: it re-links a whole region jointly. It is the windowed version of what the theory says the optimum is.
E2. Lagrangian relaxation guidance (subgradient on degree / precedence constraints, reduced costs as move priority).
    Held & Karp 1970/71; Escudero 1988, EJOR 37:236-249 (SOP via AP plus Lagrangian). [DEAD in position form;
    PART via residual AP]
    LOW now.
E3. LNS with an EXACT or strong repair (CP / DP / beam) instead of regret insertion. Shaw 1998, CP-98,
    "Using constraint programming and local search methods to solve vehicle routing problems";
    Ropke & Pisinger 2006, Transp Sci 40(4):455-472 (ALNS); Schrimpf et al. 2000, J Comput Phys 159:139-171 (ruin & recreate). [R&R with regret DEAD; strong repair NEW]
    HIGH: our R&R died because its REPAIR was myopic insertion with the same forced-arc problem. A beam repair
    of a 30-60 job window brings the beam's chaining power into local search.
E4. POPMUSIC (sweep overlapping sub-problems of r consecutive parts, solve each with a strong solver, stop when
    a full sweep finds nothing). Taillard & Voss 2002, in Essays and Surveys in Metaheuristics, pp. 613-629. [NEW]
    HIGH: the systematic schedule for E3. Natural sub-problem: positions [s, s+W) with fixed ends.
E5. Kernel search. Angelelli, Mansini, Speranza 2010, C&OR 37(11):2017-2026. [NEW] LOW (needs a MIP solver).
E6. Fix-and-optimise / relax-and-fix on time-indexed or position-indexed MIPs. Sahling et al. 2009, C&OR
    36:2546-2553. [NEW] LOW (MIP).
E7. Set partitioning or covering over fragments (pool the chains from all runs, choose a fragment cover by matching,
    then order it by Sidney (G2)). Subramanian, Uchoa, Ochi 2013, C&OR 40(10):2519-2531 (ILS-SP);
    Alvarenga, Mateus, de Tomi 2007, C&OR 34:1561-1584. [NEW]
    MED: the "pool of good chains" idea is strong. Without a MIP, use max-weight matching over fragment end-pairs.
E8. Subset DP (Held-Karp) on windows of 12-14 jobs, any permutation inside the window. [NEW] LOW-MED: similar to
    Balas-Simonetti (dead), but it allows full permutations inside a small window. Windows too small for chains of
    length about log n.
E9. Truncated additive-bounding B&B. Fischetti & Toth 1992, Math Prog 53:173-197. [NEW] LOW-MED.
E10. Smith-band block decomposition: cut the Smith order into overlapping blocks of ~40, solve each block's link
     path with fixed boundaries (beam or LKH), then shift the blocks. This is POPMUSIC specialised to our cost
     structure. [NEW] HIGH-MED (see E4).
E11. CP with global constraints embedding the AP relaxation (reduced-cost filtering). Focacci, Lodi, Milano 2002,
     INFORMS JOC 14(4):403-417. [NEW] LOW in-contest (too heavy); MED as an idea for the beam (reduced-cost pruning of
     successors).
E12. State-space relaxation (ng-route style) DP bounds as the beam's cost-to-go. Christofides, Mingozzi, Toth 1981,
     Networks 11(2):145-164. [NEW] MED-LOW: a different, cheap admissible completion estimate (residual AP was dead,
     so test the calibration before implementing).
E13. Window re-optimisation by an exact Hungarian with position-dependent costs (assign jobs to positions in a
     window with the link term linearised around the current neighbours). [NEW] MED: alternate between "fix positions,
     optimise links" (AP over arcs) and "fix links, optimise positions" (AP over positions). Block-coordinate ascent.

---------------------------------------------------------------------------------------------------
## (F) Population and learning methods
---------------------------------------------------------------------------------------------------

F1. EAX for ATSP. Nagata & Soler 2012, Expert Syst Appl 39(10):8947-8953; Nagata & Kobayashi 2013, INFORMS JOC
    25(2):346-363. [DEAD]
F2. GPX / GPX2 / GAPX partition crossover (exact recombination over common-arc partitions). Whitley, Hains, Howe
    2010, PPSN; Tinos, Whitley, Ochoa 2018, Evol Comput 26(3). [DEAD-ish: recombination/splice dead] LOW.
F3. Tour merging over the union graph. Cook & Seymour 2003 (see B6). [NEW] MED-HIGH.
F4. MAX-MIN Ant System plus local search. Stutzle & Hoos 2000, FGCS 16(8):889-914. [Beam-ACO DEAD] LOW.
F5. Ant Colony System. Dorigo & Gambardella 1997, IEEE TEC 1(1):53-66. [DEAD-ish] LOW.
F6. Cross-entropy method: learn an arc-transition matrix P_ij from elite sampled tours (the tutorial has an ATSP
    example). Rubinstein 1999, Method Comput Appl Probab 1:127-190; de Boer, Kroese, Mannor, Rubinstein 2005,
    Ann Oper Res 134:19-67. [NEW] MED: the same core as NRPA (C17) but cruder.
F7. EDA with edge histograms (EHBSA). Tsutsui 2002, PPSN VII. [NEW] LOW-MED.
F8. Backbone-guided local search: arc frequencies over local optima bias move selection and kicks. Zhang 2004,
    Artif Intell 158(1):1-26; Zhang & Looks 2005, IJCAI, "A novel local search algorithm for the TSP that exploits
    backbones". [NEW] MED-HIGH: build the backbone from the BEAM runs (they chain better) and bias SA toward it.
F9. Multilevel refinement: repeatedly match and contract arcs into super-nodes, solve the coarse problem, uncoarsen
    and refine. Walshaw 2002, Oper Res 50(5):862-877. [NEW] HIGH: contract strong, Smith-near, consensus arcs into
    super-jobs (aggregate p and O, so cost deltas stay exact via block ratios). On the coarse level, or-opt moves
    WHOLE CHAINS, so every move is chain-preserving by construction.
F10. Fixing the common arcs of elite solutions (backbone search, problem reduction). Schneider et al. 1996,
     Comput Phys Commun 96:173-188 ("Searching for backbones: an efficient parallel algorithm for the TSP"). [NEW]
     MED-HIGH: overlaps F9.
F11. Memetic algorithm with distance-preserving crossover; one of the early GLS papers explicitly on ATSP.
     Freisleben & Merz 1996, ICEC, "A genetic local search algorithm for solving symmetric and asymmetric TSPs". [DEAD-ish] LOW.
F12. HGS with granular neighbourhoods and penalised infeasibility. Vidal 2022, C&OR 140:105643. [NEW] LOW-MED
     (the granular-neighbourhood idea is B11).
F13. Adaptive operator selection (bandits over move types). Fialho et al. 2010, Ann Math Artif Intell 60:25-64;
     ALNS weights. [NEW] LOW-MED.
F14. Learned improvement heuristics (deep RL 2-opt). da Costa et al. 2020, ACML; Wu et al. 2021, IEEE TNNLS. [n/a] LOW.
F15. MatNet (neural construction for asymmetric matrices, many-start sampling). Kwon et al. 2021, NeurIPS,
     arXiv:2106.11113. [n/a] LOW to deploy, but it is EVIDENCE: on random ATSP, a learned CONSTRUCTIVE policy with
     sampling was reported competitive with strong solvers at small n. Construction is the natural paradigm on
     random asymmetric matrices.
F16. Heat-map plus MCTS over k-opt moves with online arc-weight updates (Att-GCRN+MCTS; UTSP). Fu, Qiu, Zha 2021,
     AAAI; Min, Bai, Gomes 2023, NeurIPS. [NEW, no NN needed] MED: the MCTS part samples k-opt moves whose new arcs
     have high heat-map weight and raises the weight of arcs that improved. A learned move-sampling bias.
F17. Island model / parameter portfolio of independent beams (different guidance weights, directions, seeds), then
     take the best. Folklore / irace: Lopez-Ibanez et al. 2016, ORP 3:43-58. [PART?] MED-LOW: cheap insurance.
F18. Bi-objective beam that keeps (link sum, cost) non-dominated states per (set, last) and scalarises at the end. [NEW] MED-LOW.

---------------------------------------------------------------------------------------------------
## (G) Handling the coupling with the ordering (weighted-completion) cost
---------------------------------------------------------------------------------------------------

G1. Smith / WSPT rule. Smith 1956, Naval Res Logist Q 3:59-66. [baseline]
G2. Sidney decomposition and the chains theorem: for 1|prec|sum w_j C_j, an optimal schedule is consistent with
    repeatedly taking a rho-maximal initial set (max ratio sum O / sum p). For chains, Lawler's / Sidney's rule
    (cut each chain at its rho-maximal prefixes, then sort the pieces by ratio) is OPTIMAL in O(n log n).
    Sidney 1975, Oper Res 23(2):283-298; Lawler 1978, Ann Discrete Math 2:75-90; Chekuri & Motwani 1999,
    Discrete Appl Math 98:29-38; Correa & Schulz 2005, Math Oper Res 30(4):1005-1021. [NEW]
    HIGH: it gives the exact cost-optimal order of a given set of fragments (with precedence). So "choose links,
    then order fragments" can be done EXACTLY for the cost part. That is the right decomposition for a link-first
    method.
G3. Two-stage "links first in a Smith band, then Sidney order of fragments", plus a link-aware stitch of fragment
    ends. Analogue of route-first/cluster-second (Beasley 1983, Omega 11:403-408). [NEW] HIGH: kill test #6.
G4. Block moves scored at the aggregate ratio (a fragment moved as a unit; delta = sum over crossed jobs of
    (O_B p_j - O_j p_B), exact if all pair signs agree). [PART]
    MED: we have O(1) deltas; the gain is in making block moves dominant once chains exist (F9).
G5. Cost-neutral exchanges: jobs with nearly equal ratio O/p can swap at ~zero cost. Inside such near-tie classes,
    the link problem is a pure ATSP that LS can solve freely. [NEW] MED as a diagnostic: count the near-tie pairs.
    If they are many, a pure-ATSP sub-move (A13 inside tie classes) is free gain.
G6. The cost term IS a Linear Ordering Problem with a Smith-consistent matrix (pairwise inversion cost). LOP local
    search: insertion neighbourhood with a full O(n) sweep per job; memetic LOP. Schiavinotto & Stutzle 2004,
    J Math Model Algorithms 3:367-402; Marti & Reinelt 2011, The Linear Ordering Problem (Springer). [PART]
    MED: confirms that the cost side is "easy" (Smith-consistent LOP is solved by sorting); the difficulty is all in the links.
G7. Target Visitation Problem (TVP) = TSP + LOP combined objective, structurally our closest named problem.
    Grundel & Jeffcoat 2004 (AIAA); Arulselvan, Commander, Pardalos 2007 (hybrid GA for TVP);
    Hildenbrandt 2015, PhD thesis, Heidelberg (https://archiv.ub.uni-heidelberg.de/volltextserver/17993/);
    Hungerlander 2015, SDP approach (https://optimization-online.org/wp-content/uploads/2015/01/4738.pdf);
    Hildenbrandt 2019, EURO J Comput Optim, branch-and-cut (https://www.sciencedirect.com/science/article/abs/pii/S2192440621001167). [NEW]
    MED (insight): the exact literature handles n<=50-ish. Its heuristics (GA with insertion and 2-opt) are not better
    than ours. Useful mainly for formulations: TSP arcs plus LOP pair variables, with "betweenness"-type cuts.
G8. Weighted minimum-latency / deliveryman problems (cumulative completion cost plus a travel sequence), with O(1)
    move evaluation via subsequence concatenation. Silva, Subramanian, Vidal, Ochi 2012, EJOR 221(3):513-520
    (GILS-RVND for MLP); Mladenovic, Urosevic, Hanafi 2013, 4OR 11:57-73; Vidal et al. 2014, EJOR 234(3):658-673
    (concatenation framework). [PART: we have O(1) deltas]
    MED: concatenation makes ANY move built from <=5 segments O(5) to evaluate, including windows. That enables
    the larger segment-recombination neighbourhoods (double-bridge plus insert) at full speed.
G9. Lagrangian relaxation of the displacement or position constraints. [DEAD]
G10. Position-indexed assignment relaxation (job -> position AP with a linearised cost) for targets.
     Keha, Khowala, Fowler 2009, Comput Ind Eng 56(1):357-367 (MIP formulations, 1||sum w C). [DEAD-ish: overlaps G9] LOW.
G11. ATCS-type composite priority for beam guidance (ratio x exp(link / k2)). Lee, Bhaskaran, Pinedo 1997 (see C27). [NEW] MED.
G12. 1|s_ij|sum w_j T_j / sum w_j C_j metaheuristic literature (ILS with RVND plus set partitioning; exact DP-based
     B&B). Subramanian, Battarra, Potts 2014, IJPR 52(9):2729-2742 (https://eprints.soton.ac.uk/361687/);
     Tanaka & Araki 2013, C&OR 40:344-352 (exact SSDP-based); Subramanian & Farias 2017, EJOR (local search limitation
     strategy). [PART]
     MED: the state of the art for sequence-dependent setups plus a weighted completion objective is ILS-RVND with
     SP over route pools, and exact successive-sublimation DP. Their SP-over-pool step is E7.
G13. Smith-band hard constraint for candidate lists (see B11): arcs i->j allowed only if |rk(i) - rk(j)| <= b,
     with b taken from the beam's displacement distribution. [NEW] HIGH, cheap.
G14. Precedence-aware labelling for O(1) feasibility (Gambardella & Dorigo SOP-3-exchange). [PART] LOW.
G15. Iterated greedy (destruct d jobs, greedy reinsertion, accept with a constant temperature), state of the art for
     flowshops. Ruiz & Stutzle 2007, EJOR 177:2033-2049; 2008, EJOR 187:1143-1159 (with SDST). [DEAD: = R&R + regret] LOW.

---------------------------------------------------------------------------------------------------
## (H) Other relevant ideas and diagnostics
---------------------------------------------------------------------------------------------------

H1. Weak-link-targeted kicks: double-bridge or segment shuffle whose cut points are the k WEAKEST links of the
    current solution (never cut a strong link), then local search. Applegate, Cook, Rohe 2003 (geometric and
    random-walk kicks), adapted. [NEW] MED-HIGH, cheap.
H2. Upper bounds as a headroom diagnostic: (a) max-weight AP on w over all arcs, (b) AP restricted to the Smith band
    with window and precedence arcs removed, (c) for sparse instances, maximum strong-arc matching (C21). Compare
    the beam's link sum to (b). Karp 1979; Frieze & Sorkin 2007. [NEW, must-do]
    Verdict: decides whether link chasing is worth anything. If beam_link >= 0.98 x bandAP, the remaining link
    headroom is tiny.
H3. Hamiltonian path to cycle: add a dummy node with 0 arcs both ways; then all ATSP or AP code applies unchanged.
    Folklore. [ref]
H4. Offline exact or near-exact oracle on the pure link part with windows (LKH-3 via A6 and A7), to measure the true
    link optimum at the beam's cost. [NEW] HIGH as a diagnostic.
H5. Domination analysis: exponential neighbourhoods (ASSIGN, pyramidal) have huge domination numbers, while greedy
    and fixed-k local search can have tiny ones on ATSP. Punnen & Kabadi 2002, Discrete Appl Math 119:117-128;
    Gutin, Yeo, Zverovich 2002 (greedy domination 1). [theory]
H6. Bidirectional or transposed restarts (solve with reversed time: links w_ji, reversed cost), see A26 and C16. [NEW] MED-LOW.
H7. irace / automatic configuration on an iid instance generator for beam width, guidance weights and band b.
    Lopez-Ibanez et al. 2016, ORP 3:43-58. [PART?] MED: cheap, and the iid generator makes offline tuning transfer.
H8. Kinetic "SA from beam found nothing": use SA ONLY as a polisher and put the effort into beam variants
    (C10, C11, C16, C23, C26, C17). Meta-lesson supported by Zhang 2000 and Libralesso 2020. [meta]
H9. Cycle-cover move inside SA: periodically compute the AP over (current tour arcs + candidate arcs) with the tour
    as a warm start, take the resulting cycle cover and patch it. A "global" move every few seconds. [NEW] MED-HIGH:
    the AP warm-started from the tour has very short augmenting paths. Each AP-plus-patch is effectively a long
    ejection chain chosen exactly.
H10. Why (set, last) dominance is EXACT here: every future term depends only on (set, last). Those terms are the
     cross inversions (scheduled x unscheduled, a function of the SET), future internal inversions, future links
     (starting from LAST), window positions (= |set|) and precedence feasibility (a function of the SET). So among
     prefixes with an equal Zobrist hash of the set and an equal last job, keep only the best prefix value. This
     justifies C10. [NEW] supports C10.

===================================================================================================
## TOP-10 untried, ranked (each with a cheap kill test)
===================================================================================================
Prerequisite #0 (30 min, decides everything): HEADROOM. Compute (a) the max-weight AP on w (dummy node for the path
ends), (b) the AP restricted to the band |rk_smith(i) - rk_smith(j)| <= b with window and precedence-violating arcs
deleted, for b in {5, 10, 20, 40}, and (c) on the sparse instance, the maximum matching on strong arcs (C21). Report
per-link values next to beam = 70.7 and SA = 65-69. KILL the whole link-chasing direction if bandAP(b = beam's p95
displacement) <= 71.5 per link: the beam is then within ~1 % of a relaxation bound and the 1.4-1.6 % gap to SA is
SA's problem only (so: polish the beam, never replace it).

1. Band-filtered, reduced-cost candidate lists (B2 + B11 + G13), plus in-lists (B9).
   Kill test: on the sparse instance, histogram the Smith-rank distance of (i) the beam's chosen links and
   (ii) the entries of SA's top-8 lists. If > 40 % of the top-8 slots lie beyond the beam's p95 distance, the lists
   are mostly cost-infeasible. Rebuild them as the top-8 by band-AP reduced cost inside the band, rerun the same
   2 s SA. PASS if links >= 69.5 per link at equal cost. (1 hour.)
   1b. Closure-first enumeration (B10): propose or-opt only for segments whose bridge pred->succ is in the
   candidate lists. PASS if the acceptance rate of improving moves at low T rises 3x.

2. ASSIGN neighbourhood on windows (A13, then A14 with sub-paths).
   Kill test: start from the BEAM solution (SA could not improve it). For every window of 40 positions (step 10),
   remove the 20 alternate jobs and solve a 20 x 20 Hungarian with cost(x, gap g) = w(a_g,x) + w(x,b_g) + cost delta
   of x at g against the fixed skeleton (removed-removed inversions ignored). Rebuild, evaluate EXACTLY, accept if
   better. PASS if >= 3 % of windows improve the beam (any improvement of the beam is significant, because SA
   found none). ~50 lines plus an existing Hungarian.

3. Beam-repair LNS / POPMUSIC (E3 + E4 + E10).
   Kill test: sweep windows of W in {24, 40, 64} positions over the beam solution (and over SA's), with fixed
   boundary jobs. Re-solve the window with the existing beam (width 2000, exact cost, boundary link included).
   PASS if one sweep improves the beam by >= 0.1 % total, or lifts SA's solution to >= 70 per link.

4. Variable-depth KP / ejection chains for directed sequences (A5 + A8) with reduced-cost candidates.
   Kill test: depth <= 8 sequential reversal-free 3-exchange chain, breadth (5, 3, 1), positive-partial-gain rule,
   precedence and window checks at the close. Run from SA local optima and from the beam. PASS if it finds improving
   chains on >= 1 % of start nodes at an SA local optimum. If it finds none on the beam, drop it for the beam path.

5. Beam upgrades: exact (set, last) dominance (C10 + H10), recovering steps (C23), bidirectional build (C16).
   Kill test (dominance): log the fraction of duplicate (Zobrist(set), last) states per layer. If > 5 %, dedupe and
   compare at equal time; PASS if >= +0.1 %. Kill test (recovering): at each layer, try 1 adjacent swap and 1
   or-opt on the last 6 jobs of each state before filtering; PASS if +0.1 % at equal time.

6. Fragment model with exact Sidney ordering (G2 + G3 + C1/C2/C21).
   Kill test A (coupling slack): cut the beam solution at links with w < theta (theta in {30, 50}), apply the
   Sidney/Lawler chain rule (with precedence) to the fragments, then re-stitch greedily. If the cost improves while
   the links stay within -0.3 %, the beam leaves cost slack. Kill test B (link-first): band-AP plus Karp patching
   (or COP), then Sidney order, then SA polish. PASS if it beats SA-from-random (>= 69.5 per link at <= beam cost).

7. NRPA with an arc policy and heuristic bias (C17, GNRPA).
   Kill test: level 2 or 3, 100 iterations per level, policy logit(prev->next) = beta*w + learned delta, rollout
   samples feasible successors with the exact incremental cost in the logit, adaptation step alpha = 1. 10 s budget.
   PASS if the best sequence is >= beam's at equal time, or if seeding it with the beam's sequence improves the beam.

8. Multilevel contraction of consensus arcs (F9 + F10 + F8).
   Kill test: run 6 diverse beams (different guidance weights, forward and backward) plus 2 SAs; count the arcs
   present in >= 5 of the 8. Contract them into super-jobs (sum p, sum O, so block-ratio deltas stay exact), run SA on
   the contracted instance, expand, polish. PASS if >= beam. Diagnostic: if consensus covers < 30 % of arcs there is
   no backbone; kill.

9. Weak-link-targeted kicks plus GLS penalties (H1 + D17).
   Kill test: an ILS on top of the current SA where kicks cut only at the 4 weakest links; separately, GLS
   augmentation (penalise the weakest arc by utility = (w_ref - w_ij)/(1 + pen_ij)). 2 s each. PASS if >= 69.5 per
   link. Cheapest test on the list (an hour).

10. Window AP + patch as a periodic global move (E1 / H9) and a learned cost-to-go for the beam (C26).
    Kill test (E1/H9): every 0.2 s, AP over (tour arcs + band candidates) warm-started from the tour, Karp-patch the
    cycles, take the result if it is better after one SA polish. PASS on any accepted improvement from the beam.
    Kill test (C26): fit a linear cost-to-go from 10 features (remaining set size, mean best-in link of the remaining
    set, its inversion potential, window slack, ...) on 50 generated instances. PASS if the beam's guidance with it beats
    the current guidance at equal width on 20 held-out instances.

Expected ranking logic: #0 says whether to bother. #1 is the cheapest possible "bug-level" explanation. #2, #3, #10
import the "joint arc choice" that theory demands. #5 and #7 accept that construction is the right paradigm and
strengthen it.

===================================================================================================
## WHY local search under-performs constructive search on random asymmetric matrices (theory)
===================================================================================================

1. Random ATSP is essentially an assignment problem. For iid arc costs, the optimal ATSP value and the optimal AP
   (cycle cover) value differ by o(1) w.h.p. Karp 1979 (patching is asymptotically optimal); Frieze & Sorkin 2007,
   SIAM J Comput 36(5):1435-1452 (gap polylog(n)/n w.h.p.; https://epubs.siam.org/doi/10.1137/S0097539701391518).
   Both converge to zeta(2) = pi^2/6 for U[0,1] costs (Aldous 2001, Random Struct Alg 18(4):381-418). Zhang 2004,
   JAIR 21:471-497, measured AP = 1.6442 vs ATSP = 1.6446 up to n = 3000, a 0.02 % gap (I read their Table 1).
   Contrast: for SYMMETRIC random-link TSP the TSP/2-matching gap stays Theta(1) (mean-field TSP ~ 2.0415,
   Mezard-Parisi 1986; Wastlund 2010, Acta Math 204:91-150). So the asymmetric case is the one where "a globally
   consistent choice of one good successor per job" IS the whole problem, and subtour or ordering structure is a
   tiny correction.

2. What "globally consistent" costs. In the AP optimum most jobs do NOT get their individually best successor: heads
   are contested. Moving from a good tour toward the AP optimum means exchanging arcs along ALTERNATING CYCLES of the
   symmetric difference (tour XOR assignment). In random bipartite instances those cycles, and the augmenting paths
   of the Hungarian method, are long (they grow with n, typically logarithmically). A fixed-k move can only realise
   alternating cycles of length <= k. In ATSP it can additionally only realise those that keep ONE directed cycle
   without reversals (Kanellakis & Papadimitriou 1980: sequential directed moves are odd 3-exchange chains,
   and 2-exchanges are impossible).

3. The forced-arc (closure) lottery, quantified for our matrix. Every reversal-free k-exchange whose first k-1 new
   arcs are taken from candidate lists has its last arc FORCED by the cut points (for or-opt it is the bridge
   pred(seg)->succ(seg)). A forced arc is a random draw: E[w] = E[S] - c*E[R] ~ 50 - c/2 ~ -12 for c = 125, while a
   chained link is worth ~70-90. Each proposal therefore starts ~80-100 in the hole and is improving only when the
   forced arc happens to be good, with probability ~ K/n (K good partners per row, about 8/350 ~ 2 %). A local optimum
   is a state where no such lottery wins. To accept a -80 step at useful rates, SA needs T ~ 80/ln(1/p) ~ 20-40,
   which also accepts random cost and link damage everywhere else. That is exactly the observed "T0 >= 30 melts the
   beam" plus "SA from the beam finds nothing". The barrier is STRUCTURAL (the move's shape), not a matter of
   temperature schedule. Hence section D (acceptance rules) cannot close it.

4. Why the beam is immune. A constructive step chooses the successor of the current last job from ALL remaining
   jobs: no forced arc until the very end. Width plays the role of alternative assignments for contested heads.
   That is a breadth-wise approximation of the Hungarian conflict resolution. Its weaknesses are myopia (fixed by
   width, dominance, lookahead) and end effects (the last positions get leftovers; fixed by bidirectional builds or
   by window repair).

5. Empirical confirmation in the literature. Johnson, Gutin, McGeoch, Yeo, Zhang, Zverovitch 2002, "Experimental
   analysis of heuristics for the ATSP", ch. 10 in Gutin & Punnen (eds), The TSP and its Variations, Kluwer
   (https://www.researchgate.net/publication/2404400). On random asymmetric matrices, the AP bound is nearly tight and
   assignment-based methods (Zhang's truncated B&B, patching / COP) are near-optimal very fast. Pure local-search
   ATSP codes (3-opt, KP) are clearly weaker there; LKH via the 2n transformation is strong but slow. (Exact
   percentages are from memory; check their tables before quoting.) Zhang 2000 (AAAI) states it directly: truncated
   DFBnB beats local search on random ATSP. On the closest constrained relative, SOP, Libralesso et al. 2020 found a
   plain iterative beam with prefix dominance competitive with long-tuned metaheuristics. Domination analysis
   (Gutin-Yeo-Zverovich 2002; Punnen-Kabadi 2002) shows that exponential, matching-based neighbourhoods dominate
   factorially many tours, while greedy can return the worst tour.

6. What the theory predicts the fix must look like. One of these three things:
   (i) JOINT arc choice over many arcs at once: assignment neighbourhoods (A13, A14), AP-plus-patching moves
       (E1, H9), cycle covers (C1, C2). The matching solves the contested-head conflicts exactly.
   (ii) VARIABLE DEPTH with a gain criterion and candidate arcs everywhere except a CHECKED closure: KP / LK /
        ejection chains (A5, A8), with candidates ranked by AP reduced cost (B2), the ATSP analogue of alpha-nearness.
   (iii) CONSTRUCTIVE re-optimisation of sub-sequences: beam or DP as the repair in LNS / POPMUSIC (E3, E4), or a
         better constructor (dominance, recovering, bidirectional, learned guidance, NRPA).
   Plus the coupling rule: the ordering cost confines useful arcs to a Smith band. Every candidate list and every
   AP above must be BAND-RESTRICTED (B11, G13), otherwise the "good" arcs are cost-infeasible. The exact cost-optimal
   arrangement of fixed chains is Sidney's rule (G2). Inside a band of width b >> log n, the Frieze-Sorkin picture
   still holds (band AP ~ band ATSP), so the band-AP bound (#0) is the correct headroom yardstick.

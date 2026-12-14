# lit: literature research for new methods (13 Dec 2026, research agent of session b9223c85; general OR literature only, no contest searching)

## Ranked ideas (not in the dead list)
1. EXACT RESIDUAL-AP VALUE PER BEAM STATE from layer ~n/3 onward (filtered beam: cheap optimistic AP bound = parent AP - reduced cost(l,j); exact AP
   by one augmenting path / Dynamic Hungarian for the top children). Sources: Carpaneto-Dell'Amico-Toth ACM TOMS 1995; Mills-Tettey/Stentz/Dias
   Dynamic Hungarian CMU-RI-TR-07-27; Frieze-Sorkin SIAM J Comput 2007 (AP over top-O(ln n) per row is exact whp); Ow-Morton filtered beam 1988.
   Twist vs dead items: depletion is CAUSED between n/3 and n-90, so a tail-only AP (why/tailbeam.cpp, last 150) cannot undo it.
   Expected: sparse +0.3..1.0 %, dense ~0. Kill: width 2000, AP (JV on top-20 lists, from scratch) from layer n/3; kill if sparse < +0.15 % over same-width old guidance.
2. COMPRESSED ANNEALING (Ohlmann-Thomas IJOC 2007): soft windows/precedence with penalty pressure rising as T falls, O(1) segment-concatenation
   evaluation (Silva-Subramanian-Vidal-Ochi EJOR 2012, GILS-RVND for min latency), HGS-style adaptive penalty (Vidal). Run from beam output.
   Kill: measure share of SA proposals rejected by window/precedence (< 30 % => weak); 20 s from beam output on 6 tests, kill if <= +0.05 % everywhere.
3. CALIBRATED EXPECTED-VALUE GUIDANCE (Huber-Raidl Learning Beam Search 2021/22; Djukanovic-Raidl-Blum): regress realised completion value on
   features (residual AP, orphans, strong arcs left, regret LB, window tightness) per layer bucket. Kill: Spearman gain < .10 over current lookahead.
4. EXACT PARTITION RECOMBINATION at common prefix-SET cut points (GAPX, Tinos-Whitley-Ochoa GECCO 2014 / EvoComp 2020; Cook-Seymour tour merging
   IJOC 2003): objective separates exactly at positions where prefixes are the same set. Kill: median cuts per pair < 10, or K-way DP <= best-of-7 + 0.1 %.
   (Overlaps dead fb FB_ALLOW recombination / mg.cpp re-merge — check before building.)
5. Filter-and-fan / ejection chains through infeasible states (Rego-Glover ANOR 2010). Expected +0..0.15 %.
6. Diagnostic: decoupled UB per test (log(Q+AP*) - Cost_min/B). Frieze-Sorkin: AP-ATSP gap on iid dense ~9 S-units total -> dense G saturated.
Rejected as overlapping dead items: Zhang truncated B&B / Karp patching, diverse beam, iterated greedy, Dynasearch, SSDP, Libralesso iterative beam.

## Agent's honest estimate
+6 unlikely from these; realistic +1..3 if #1 or #2 works (each ~25-35 %); best case stacked +3..4.

## Bibliography (links)
- Frieze & Sorkin 2007 https://www.math.cmu.edu/~af1p/Texfiles/atsp.pdf
- Carpaneto, Dell'Amico, Toth 1995 https://dblp.uni-trier.de/rec/journals/toms/CarpanetoDT95.html
- Dynamic Hungarian 2007 https://www.ri.cmu.edu/publications/the-dynamic-hungarian-algorithm-for-the-assignment-problem-with-changing-costs
- Ohlmann & Thomas 2007 https://pubsonline.informs.org/doi/10.1287/ijoc.1050.0145
- Silva et al. 2012 MLP https://luizsatoru.github.io/conteudo/artigos/EJOR2012-Marcos.pdf
- Huber & Raidl LBS https://www.ac.tuwien.ac.at/files/pub/huber-21.pdf , https://www.ac.tuwien.ac.at/files/pub/huber-22a.pdf
- Tinos/Whitley/Ochoa GAPX https://www.cs.stir.ac.uk/~goc/papers/AsymGPXGECCO2014.pdf ; EvoComp 28(2) 2020 doi 10.1162/evco_a_00254
- Cook & Seymour 2003 https://pubsonline.informs.org/doi/10.1287/ijoc.15.3.233.16078
- Rego & Glover 2010 https://leeds-faculty.colorado.edu/glover/382%20-%20ejection%20chain%20&%20filter-and-fan%20w%20rego%20ANOR.pdf
- Libralesso et al. arXiv 2009.05800, 1911.12427; Santana et al. arXiv 1908.10705; Johnson et al. 2002 ATSP experimental analysis (Gutin & Punnen)

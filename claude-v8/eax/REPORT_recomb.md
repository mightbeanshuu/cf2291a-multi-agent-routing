# Link-level recombination vs champion beam (agent, 14 Dec 2026 ~13:35) — VERDICT: +0.000 % offline on all 7 instances (gate was +0.2 %)
Parents: beam at ROUTE_SECONDS 1..8, ROUTE_SEED variants, 3 cold ILS seeds (14 per lpd10 instance, 17 per ms7e).
| instance | beam 4.7 s | best parent | best cold ILS | offline merge | gain |
|---|---|---|---|---|---|
| lpd10 t01a | 48.5424 | 48.5662 (b2) | 48.3783 | 48.5662 | 0 |
| lpd10 t03a | 35.5667 | 35.5895 (b3) | 35.2911 | 35.5895 | 0 |
| lpd10 t14a | 46.1880 | 46.2382 (b2.5) | 45.6991 | 46.2382 | 0 |
| lpd10 t15a | 43.8705 | 43.9134 (b3.5) | 43.2613 | 43.9134 | 0 |
| lpd10 t17a | 33.5015 | 33.5059 (b3) | 33.1017 | 33.5059 | 0 |
| ms7e t10_e1 | 37.2937 | 37.4423 (b8) | 36.2913 | 37.4423 | 0 |
| ms7e t23_e1 | 36.0114 | 36.0114 (b4.7) | 35.0652 | 36.0114 | 0 |
Tried: (1) union-of-links merge beam mrg.cpp (exact for linearised objective; verified it recombines on a controlled test, +1.2 %); (2) same-set segment partition crossover gpx.cpp; (3) 1/2-point order crossover ox.cpp (junctions cost 1-3 %); (4) EAX population with ILS core eax.cpp (AB-cycles large, children need window repair, 0.9-3.5 % worse; 60 s no new best); (5) fragment contraction contract.py/expand.py (gain only by breaking windows; repaired below parent).
Landscape: parents share 27-80 % of links but almost no equal-set segments; no better path within the union of their links; windows pin agents so link exchanges need costly repair; good solutions are separate optima.
Side findings: best of several beam widths beats the 4.7 s run by 0.01-0.11 % (lpd10; = harvest effect); on ms7e (faithful sparse) 8 s gives +0.40 % over 4.7 s (sparse is compute-limited); beam output depends on timing.
Files: mrg.cpp gpx.cpp ox.cpp eax.cpp contract.py expand.py rawsc.py sc.py oxpol.py gen1.sh m1.sh insts.txt par/ merged/ eaxo/

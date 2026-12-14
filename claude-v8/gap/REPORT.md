# Gap agent report (14 Dec 2026, ~19:30 IST): headroom map + sparse attack

Result: no family's headroom reaches the +0.44 % gap. Sparse attack best +0.06 %; nothing >= +0.2 %.

## Headroom (champion 4.7 s vs best of 60 s WMAX 100k/80k offline; judge-eq = ROUTE_SECONDS 1.85)
| family | vs 4.7 s | vs judge-eq |
|---|---|---|
| sparse (t10_e1, t23_e1) | 0.98 % | 1.42 % |
| clustered | 0.29 % | 0.44 % |
| windowed | 0.21 % | 0.28 % |
| dense | 0.16 % | 0.21 % |
| chain | 0.14 % | 0.19 % |
| corr | 0.08 % | 0.18 % |
| low-risk | 0.02 % | 0.02 % |
| prec m=10n | 0 | 0 |
Weighted, the judge-eq headroom is ~2.5 points in total, and the harvest has already banked most of it. About 0.6-1.0 point remains vs ~4-point gap.
Conclusion: the gap is method quality, not compute.

## Sparse attack (paired)
- 1.85 s -> 3.7 s: +0.27 % (se .115, 16).
- Candidate lists (SL): +0.05 % (se .09, 32).
- Speed bundle (SL + auction/16 + lists of 8): +0.06 % (se ~.045, n 96); on dense -0.05 / -0.01 %.
- Auction knobs: noise. Pessimistic fallback: -0.20 %. In-side auction prices weight 2: -0.40 %. Lookahead weight 0.4/0.6: +0.02/-0.08 %.
- Gest scale +3-6 %: +0.15..0.22 % on ms7e but -0.05 % on the lps12 holdout. Dead.

Files: wide.cpp, sl.cpp, kn.cpp, ain.cpp, kt.cpp, run.py, pair.py, table.py, stats.py, prov.py, res.csv.

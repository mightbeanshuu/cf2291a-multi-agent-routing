# icb (18 Dec, agent report saved by main session) — incumbent-completion band beam: DEAD
Champion for f*limit, then full-length band beam (+-d of incumbent pos, key = exact score of prefix + incumbent completion, O(1) incremental; 280k keys verified).
Kill test 8 copies x 3 seeds at ROUTE_SECONDS=1.85 vs hr1: all 12 (f,d) negative; best f .85 d 16 = -0.12% (se .074). Sparse loses most.
Acceptance: d4 1/72, d8 1/72, d16 13/72 (+0.003%), d31 11/72 (+0.0075%). Champion orders are locally optimal for moves up to ~30 positions.
Side finding: hr1 ignores ROUTE_CLOCK -> pred/run.py default (SECS 4.75) runs at ~2.5x judge compute. Judge-equivalent is ROUTE_SECONDS=1.85.
Files: NOTES.txt, kt.csv, band.h, mk.py.

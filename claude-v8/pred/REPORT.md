# Local points predictor (18 Dec ~02:40)
Suite: suite.txt = one faithful copy per hidden test (allf dense, gs10a/gs23a sparse genref m=n, c6_1e/c19_1e clustered with edges,
a09_2/a22_2 planted, h13a corr#13; mirror9 t03/t15/t17 where no allf copy). Judge-emulated (ROUTE_SECONDS 4.75, ROUTE_CLOCK 2.55), seeds 1..k.
Predictor: pred.py TAG -> sum_t judge_hr1_t (3-run mean) * local_b_t / local_hr1_t.

Judge noise (hr1 = hr1b = hr1c identical code): totals 908.828 / 908.865 / 908.854; per-test sd #6 .152, #10 .129, #2 .089, #4 .068,
#23 .061, #15 .060, #3 .040, rest <= .02 (small tests 0). Sum of per-test variances -> one total sd ~.25, a pair difference ~.36.
=> a single judge pair cannot confirm anything below ~0.7 total. Judge pairs are sanity checks (compile, time, memory), not gates.

Validation (3 seeds, cal1):
| build | predicted | judge |
| c0 | 908.911 (+0.061) | 908.880 |
| hr2 | 908.922 (+0.073) | 908.804 |
| lm1 | 908.722 (-0.127) | 908.983 |
All three within the judge pair noise (+-0.36). Earlier "hr1 +0.25 on #6/#19 vs c0" shrinks with 3 hr1 judge runs:
#6 hr1 mean 38.293 vs c0 38.274 (+0.02), #19 40.317 vs 40.232 (+0.085); local copies say #6 +0.022, #19 -0.006. Consistent.
Local seed sd per test (hr1): #23 .126, #10 .108, #2 .089, #6 .060, #14 .046; 3 seeds -> predictor sd ~.10 total; use >= 6 seeds.
Copy level / judge: most .97-1.04; #12 1.14, #25 1.12 (copies easier), #10/#23 .945; ratio scaling absorbs level.
Gate for new builds: predicted delta >= +0.10 with >= 6 paired seeds before spending judge slots.

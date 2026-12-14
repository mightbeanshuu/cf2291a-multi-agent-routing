# Verified v12b submission

Submit `submission.cpp` (C++17 or newer). Source SHA-256: `fdc2312d6a30a096748b6c08cc57632ced2892749b7bd4735a6a4d3f4d402195`.

This is the guarded chain-search revision, different from the earlier v7 clipboard file. Local paired comparison against the source recorded at 894.806: **11 wins, 7 ties, 2 losses**, +12.532963 points across 20 matched runs. All 40 outputs were valid. The official score of this release is unknown; 900+ is the target, not a claimed result.

Validation: 154 checks (24 exhaustive small instances, 10 sanitizer cases), six sparse-gate/constraint cases including both sides of the exact threshold, and 15 full-deadline samples, exact budgets, budget-stress and numeric-edge cases. Maximum measured CPU time in the final runtime audit: 4.725147 s; maximum wall time: 4.834597 s.

The one substantial observed regression was a legacy sparse run at seed 71843. Additional runs of both legacy cases at seeds 2291 (the submission default) and 2309 tied v12a. The guard selects a search regime; time-limited search can still produce different routes.

All reports, settings, hashes, and reproduction commands are indexed in `manifest.json`. The older ungated source's larger comparison is retained separately and is not counted as validation of this exact source.

```sh
g++ -std=c++17 -O3 submission.cpp -o solver
./solver < instance.in > solution.out
```

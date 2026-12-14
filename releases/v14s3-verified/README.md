# Verified v14s3

Exact source of the locally recorded official **907.236** result (repeat **906.914**). This is a verified copy, not a newly improved algorithm. **910+/912+ has not been achieved.**

The continuation tested dynamic future-cost guidance, reference-guided rankings, compatible edge triples, two-ended construction, subset reinsertion, forced inversion cost, mild random ranking variation, and compact ranking keys. None showed a reproducible improvement. Detailed experiments and rejected sources remain in `experiments/codex-912/` and `results/c912-*`.

Validation: 154 checks, including 24 exhaustive small instances and 10 sanitizer cases. All 15 full-deadline sample, exact-budget, budget-stress, and numeric cases passed both judges. Maximum measured child CPU: 4.722777 seconds.

Source: 64304 bytes. SHA-256: `45320d1665a23121213ab5ce304abaec8db8f6932394031f5153bdbc420106ae`.

Compile: `clang++ -std=c++17 -O2 submission.cpp -o solver` (GNU C++17 is also supported). The solver prints only the permutation to stdout and diagnostics to stderr. The default CPU allowance is 4.75 seconds. No contest submission was made by this continuation.

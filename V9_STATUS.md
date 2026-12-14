# New optimization round: target 900+

The previous handoff repeated the packaged v7. This round starts from the newer source in `releases/v8l-c3/submission.cpp`, whose later local protocol records submission 401594756 at 887.737. That protocol was found locally, not retrieved from Codeforces in this session. The copied experimental baseline is `solver-v8-reference.cpp`.

All work is local. Generators and source transformations are in `experiments/v9/`; complete source snapshots, seeds, timings, permutations, and independent/official scorer results are in `results/v9-*`. No new submission has been made. An official 900+ result is not established.

## Experiments

- Separated-position subset DP (`solver-v9-holes.cpp`): reassign up to 12 nonadjacent agents using exact cost terms and precedence masks. Passed 154 checks. Eight-case full-budget pilot: -0.199131 points, 3 wins / 2 ties / 3 losses; rejected as a general replacement.
- Constraint-aware sampling (`solver-v9-legal.cpp`): sample within window/precedence limits; use exact prefix-wall checks with precedence edges too. Passed 154 checks. Eight-case pilot: +0.397735 points, 4 wins / 2 ties / 2 losses.
- True-score recording before beam pruning (`solver-v9-frontier.cpp`): passed 154 checks; eight-case pilot -0.047206 points, within timing variation; not selected.
- Nonadjacent single-agent beam swaps (`solver-v9-swaps.cpp`): passed 154 checks and six direction/hash/delta checks. Pilot -1.497594 points; improvements on five cases but losses on three sparse-path cases. Rejected as a general replacement.
- Nonadjacent group exchanges (`solver-v9-groups.cpp`): exchanges one- and two-agent groups without moving intervening agents, preserving the internal edge of a two-agent group. Disabled for sparse-gain inputs because those favor order-preserving relocation. Correctness and comparative testing in progress.

## Fresh holdout

17 newly generated instances in `benchmarks/v9-holdout/`, covering the mirror families not used in the eight-case pilot. Reproduction:

```sh
/opt/homebrew/bin/python3 claude-v8/agents/goldmine/gen_mirror2.py benchmarks/v9-holdout --seeds 27091 --tests 2,4,7,8,9,11,12,14,15,16,17,19,20,21,22,24,25
```

The mirror families are approximate models, not official inputs. Comparative runs are sequential to avoid creating CPU contention. The baseline uses process CPU time with a wall-time cap; report wall times and solver timers separately.

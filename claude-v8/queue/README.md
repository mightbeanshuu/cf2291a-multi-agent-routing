# Judge queue (solver agent -> harvest agent)
- The solver agent drops a judge-ready build here as `<name>.cpp` plus `<name>.txt` (one line: what it tests and what to compare).
- The harvest agent submits each new queue item in place of its next harvest round (respecting 2 submissions / 600 s, Cloudflare rules),
  then appends `<name> <submission id> <total> <per-test points:ms>` to `results.txt` here and moves the pair to `done/`.
- Only the harvest agent drives Chrome.

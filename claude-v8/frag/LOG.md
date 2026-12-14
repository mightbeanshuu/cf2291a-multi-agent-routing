# frag — fragment contraction (ChatGPT consult11 idea 3): ORACLE KILL TEST — DEAD (12 Dec 2026)

## Setup
- f1.cpp = compact/c5.cpp (v14K1 beam source) patched by mkfrag.py; k1clk.cpp = c5 + ROUTE_CLOCK only (champion).
  Both packaged with speed/r4/build_sc.py (same pipeline as releases/v14K1), clang -O2. Run ROUTE_CLOCK=2.55, limit 4.75 (judge-equivalent).
- ROUTE_FRAG=file (one fragment per line, 1-based ids): fragments are forced contiguous inside the prefix beam:
  * forced successor: a state whose last agent is a non-tail member has exactly one child (its successor), scored with the
    same formula as fbGen (link + exact Smith regret + lookahead slot); non-head members removed from all FM masks.
  * lookahead lists: member incoming = its predecessor only, outgoing = successor only; nobody else links into a non-head
    member or out of a non-tail member (so the H-lookahead treats a unit by first agent in, last agent out).
  * AP steering (asgnBuild) forbids non-fragment links into/out of members, members can't end/start paths.
  * windows: member t gets [l_A+t, r_A+t] with l_A=max(l-t), r_A=min(r-t); head inherits all external preds; re-propagated.
  * layers stay = positions (a unit occupies |A| layers with forced moves), so all states in a layer are comparable.
  * SA / block-beam polish after the beam unchanged (they may break fragments).
- ROUTE_FRAGV=1 prints FRAG/BEAM diagnostics (beam score, # broken fragment links in the beam order = 0 always).
- Oracle: orders/ = k1clk outputs at ROUTE_CLOCK 2.55 (src_scores.txt). mkfr.py contracts a random 20 % / 35 % of the order's
  adjacent links into fragments of length <= 4 (seeds 1-3) -> frags/. run.py = paired runs (f1+frag vs fresh k1clk, 2 procs).

## Results (res.txt, O1 rows; % vs the champion's own source order on the same instance)
test  src     | frag20 mean  max      | frag35 mean  max      | fresh champion mean | frag result == src order
t10 37.7133 | -0.488 %   +0.000 % | +0.000 %   +0.000 % | +0.104 % | 4/6
t23 36.6458 | -0.533 %   +0.013 % | -0.230 %   +0.000 % | +0.057 % | 1/6
t01 48.7945 | -0.003 %   +0.000 % | +0.000 %   +0.000 % | -0.009 % | 5/6
t14 46.4923 | -0.066 %   +0.000 % | +0.000 %   +0.000 % | +0.067 % | 4/6
t03 35.5378 | -0.092 %   +0.005 % | +0.002 %   +0.005 % | +0.211 % | 2/6
t17 33.5320 | +0.027 %   +0.081 % | +0.000 %   +0.000 % | +0.121 % | 5/6
all: frag20 mean -0.192 %, max +0.081 %; frag35 mean -0.038 %, max +0.005 %; runs >= +0.3 %: 0/36. Fresh champion runs +0.092 % over src.
Sanity (N0 rows): f1 without fragments = champion within noise (t10 +.04, t23 -.02, t01 -.05, t03 +.09 pts).

## Verdict
Oracle contraction never beats the champion's own result (best +0.08 %, need >= +0.3 % on several tests). With 35 % of the
champion's own links fixed the beam simply re-finds the source order (21/36 runs reproduce it exactly); with 20 % it usually
lands in a worse basin. Contraction restricts the beam to the source basin; it does not add search power. Beam width rose
~15 % (9.2k -> 10.8k on t10) but that buys nothing. DEAD; no non-oracle selector tested, no release built.

# ChatGPT round 10 (12 Dec ~09:05 UTC) — "change the representation"
Why LS wins on clustered: (A) reversal invariance (symmetric S keeps internal G under reversal) and (B) neighbour substitutability (many interchangeable strong neighbours, so an improving transition decomposes into individually acceptable moves; on asymmetric/sparse an improvement needs 6-8 simultaneous edge changes).
Diagnostic: 4 variants of one instance (sym x clustered) -> which property makes LS competitive.
Cost machinery: C = const + K, K_XY = K_X + K_Y + P_X W_Y; swap dC = P_Y W_X - P_X W_Y; reversal dC = P_X W_X - sum O pin - 2 K_X (O(1) via prefix H).
TOP 3: (1) directed variable-depth alternating-path search (directed LK, depth 8-12, candidates by replacement gain w_xy - w_pred(y),y, temporary subtours allowed) = SAME FAMILY as Gemini r6 directed k-opt depth 8 (gem1.cpp, identical output) -> already DEAD.
(2) Order-aware directed path cover: AP cycle cover on w = S - .002DR - gamma (D/B) L_ij (L = min-regret of forcing adjacency), break into fragments, order by aggregate ratio, merge/split with exact score = close to asgn/ + blocksa/ (DEAD).
(3) Symmetric relaxation + orientation reconstruction (experimental; Gemini says it loses 20-30 % G).

# bat2 (Battery 2, round-6 new-basin ideas) — saved by main session 12 Dec ~07:05 UTC
ALL SIX DEAD vs kill criteria.
- Pool: 10 v14s4 orders/instance (fwd 4.75 s seeds 1-4, 3.75 s seeds 1-2, BACKWARD = v14s4 on reversed instance seeds 1-4) in pool/. Reversed instance (inst.py rev) exact.
  Overlap fwd-fwd .69/.47/.57 (mirror/sparse/clu), fwd-bwd .56/.34/.42. Backward vs forward: sparse +0.22 %, mirror ~0, clu ~0; t10 -0.24 %.
1 CMSA union graph: out-degree 2.1-3.8; BS-DP k16 on union = reference only; union beam W20000 dies without fallback; vs best input -0.50/-1.36/-0.81 %.
2 EAX: ~6 AB-cycles/pair; best child +0.072 % max; after anneal ~0.
3 Lagrangian layered DAG: bound gap ~4 %; decoder -8..-66 %; lookahead rank corr 0.08 vs cheap set-aware control (best in-links + exact Smith cost of remaining) 0.80.
4 Sidney contraction: end-to-end -1.15/-3.05/-0.26 %.
5 Clustered: clu1 = 11 cliques; mirror7 t06/t19 have NO clusters (symmetric S, ~78 links>=50 each). clu1 -0.2 %.
6 Sinkhorn: n70 -3..-3.7 %, t15 -9.8 % (-2.4 % after anneal).
Builds: v14b2a (backward solve on sparse family, 62652 B, pred ~0), v14b2b (EAX of beam's orders before SA, 64188 B, ~0), v14b2d (Sidney start pathFam, -0.2), v14b2e (clique-cluster gate probe, 65394 B).
Tools: cmsa.cpp fb2.h eax.cpp lag.cpp sidney.cpp clu.cpp sink.cpp common.h inst.py cmp.py runset.sh; v14z research binary (ROUTE_START, ROUTE_FINSEC, ROUTE_DUMPBEAM).

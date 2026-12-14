# FAM agent report (sparse #10/#23), saved by main session 12 Dec ~09:45 UTC
Build releases/v14fa (v14a1 + spIid-only: strong-link child filter S>=30 + first 8 Smith ranks, D2 280, beam takes annealer time reserve .15). 64703 B, valid, winerr 0.
Fresh holdout 64 pairs: +0.105 % (se .050, 42/64) — borderline (optional stopping after 32 pairs at +0.063). sparse5 +0.26 % (13/16). mirror7 t10/t23 -0.03 (uninformative).
Expected official +0.06..0.07 pts. NOTE: built on v14a1, lacks v14Lb's clustered gate.
Profile (v14a1 sparse): candidate gen 39 %, lookahead recompute after auction 19 %, child construction 24 %, selection 11 %. Width 3-6k first 300 layers.
Fresh tune set compute sensitivity: 2x +0.28 %, 4x +0.34 %.
Dead on sparse: auction every 16/32 layers, early-wide schedules, 2-round best-of-2, in-only lookahead (-0.5..-0.75 %), list length 8/6, threshold 60 (-0.43 %), no auction.
Files: claude-v8/fam/ (gen.sh, inst/, ab2.sh, pr.py, mk.py, mk2.py, dev*.cpp, res/).

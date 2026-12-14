# Leaderboard refresh, 12 Dec (contest hour ~90). Data: data2/ (standings 3601 rows, 63,676 submissions). Trajectories: traj2_top40.txt.
- rank 1 914.637 (mahiro_zcy, 536 subs), 10 = 913.25, 20 = 912.54, 50 = 911.45, 100 = 909.44, 200 = 907.03, 300 = 904.93.
  >=913: 13 people, >=910: 88, >=907: 201. Our 907.236 ~ rank 195.
- Top 25 at hour 56 gained only +0.5..+1.4 since; the frontier is converging at 913-914.6 (slow crawl like ours).
- **Single-step jumps of +5..+12 into 908-912 keep happening, spread over the whole contest (13.8h .. 87h), no time cluster** -> not a leak; independent people
  find one idea worth ~+8-10 (900-905 -> 911-912) in ONE submission. Examples: AbdoGad 900.07->912.42 (60.5h, 7->20 MB), byteroad1177 901.15->911.48 (63.2h, 3->35 MB),
  tianlong 903.37->912.00 (5->19 MB), ebnfathy 900.67->911.03, Warawreh 873->908 (5 MB), junbo_Jabari 893 (1 MB) -> 912 in 15 h.
- The jump usually comes with memory growing from 3-7 MB to 18-60 MB (tables/candidate structures), CPU unchanged 4.5-4.8 s. 1-6 MB accounts still reach 913 (ilovenolan 914.39 at 6-7 MB, cornna 912.5 at 6 MB).
- Implication: the gap (~+7) is ONE structural idea, not tuning; our beam (160 MB) is a different route that crawls like the field's tail.

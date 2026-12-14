# twin: lean single-solution LS with guided twin exchanges (13 Dec 2026)
Champion reference (k1clk seed 1, clock 2.55; canneal/champ/*.score): t01a 48.4873 t15a 43.7240 s10a 36.1688 s23a 34.7791 c06a 38.9335 t17a 33.2959 (dev6 sum 235.389); lp16 sum 632.922 (s1).
- v0 s1 [TW_X=0]: sum 226.047 vs champ 235.389 (-3.969%) | t01a 47.554(-1.92%) t15a 42.466(-2.88%) s10a 33.299(-7.94%) s23a 31.892(-8.30%) c06a 38.232(-1.80%) t17a 32.604(-2.08%)
  diag: t01a cB0.6124 G90.735 E33.13 md18.8 mx86 5.78M/s | t15a cB0.6987 G89.207 E40.79 md22.9 mx101 5.32M/s | s10a cB0.6431 G78.148 E105.72 md25.0 mx88 5.22M/s | s23a cB0.6747 G76.354 E99.90 md23.2 mx84 5.23M/s | c06a cB0.7037 G78.392 E51.28 md24.5 mx86 5.32M/s | t17a cB0.9539 G88.630 E44.36 md17.9 mx76 5.43M/s
- v0nb s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000]: sum 119.108 vs champ 123.590 (-3.626%) | t01a 47.373(-2.30%) s10a 33.403(-7.65%) c06a 38.333(-1.54%)
  diag: t01a cB0.6212 G91.229 E32.41 md21.8 mx192 8.24M/s | s10a cB0.7097 G80.605 E86.23 md55.1 mx373 7.87M/s | c06a cB0.7284 G81.226 E48.49 md37.6 mx191 8.29M/s
- v0t30 s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3]: sum 119.873 vs champ 123.590 (-3.007%) | t01a 47.512(-2.01%) s10a 33.907(-6.25%) c06a 38.454(-1.23%)
  diag: t01a cB0.6245 G90.928 E28.21 md23.3 mx188 8.01M/s | s10a cB0.7026 G80.823 E83.63 md52.7 mx345 7.76M/s | c06a cB0.7254 G81.059 E47.79 md36.5 mx311 8.01M/s
- v1notw s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_PTW=0 TW_POR=0.6]: sum 119.268 vs champ 123.590 (-3.497%) | t01a 47.518(-2.00%) s10a 33.763(-6.65%) c06a 37.987(-2.43%)
  diag: t01a cB0.6179 G91.273 E32.68 md21.4 mx172 17.24M/s | s10a cB0.7127 G81.076 E82.29 md55.2 mx381 17.03M/s | c06a cB0.7317 G80.423 E48.35 md38.6 mx317 16.78M/s
- v1L8 s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_L=8 TW_GEO=1]: sum 119.734 vs champ 123.590 (-3.120%) | t01a 47.462(-2.11%) s10a 33.837(-6.45%) c06a 38.434(-1.28%)
  diag: t01a cB0.6256 G91.244 E29.34 md22.3 mx95 7.60M/s | s10a cB0.7011 G81.143 E87.38 md51.4 mx309 7.25M/s | c06a cB0.7240 G80.409 E46.28 md35.8 mx262 7.54M/s
- v1long15 s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_SEC=15]: sum 120.824 vs champ 123.590 (-2.238%) | t01a 47.658(-1.71%) s10a 34.550(-4.48%) c06a 38.615(-0.82%)
  diag: t01a cB0.6151 G91.460 E33.28 md20.2 mx158 7.71M/s | s10a cB0.7089 G81.625 E76.00 md53.5 mx259 7.37M/s | c06a cB0.7256 G81.813 E48.46 md35.1 mx387 7.63M/s
- v2cm25 s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_CM0=2.5]: sum 120.402 vs champ 123.590 (-2.579%) | t01a 47.937(-1.13%) s10a 34.007(-5.98%) c06a 38.458(-1.22%)
  diag: t01a cB0.6107 G91.040 E31.07 md18.6 mx128 7.40M/s | s10a cB0.6758 G79.662 E88.41 md41.1 mx236 7.00M/s | c06a cB0.7131 G79.198 E46.76 md29.8 mx208 7.09M/s
- v2cm16 s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_CM0=1.6]: sum 119.778 vs champ 123.590 (-3.084%) | t01a 47.656(-1.71%) s10a 33.864(-6.37%) c06a 38.257(-1.74%)
  diag: t01a cB0.6182 G91.902 E33.33 md20.2 mx144 7.19M/s | s10a cB0.6905 G80.380 E87.59 md47.0 mx353 6.72M/s | c06a cB0.7192 G80.374 E50.83 md33.2 mx308 6.98M/s
- v3a s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=10 TW_T1=1 TW_CM0=2.5]: sum 118.927 vs champ 123.590 (-3.772%) | t01a 47.687(-1.65%) s10a 33.235(-8.11%) c06a 38.005(-2.38%)
  diag: t01a cB0.6033 G90.789 E36.51 md14.9 mx66 6.97M/s | s10a cB0.6581 G78.381 E100.68 md33.2 mx348 6.52M/s | c06a cB0.7082 G77.668 E49.19 md26.8 mx201 6.71M/s
- v3b s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=50 TW_T1=3 TW_CM0=2.5]: sum 119.692 vs champ 123.590 (-3.154%) | t01a 47.757(-1.51%) s10a 33.745(-6.70%) c06a 38.190(-1.91%)
  diag: t01a cB0.6133 G91.051 E31.68 md18.8 mx118 6.80M/s | s10a cB0.6769 G79.448 E90.35 md43.2 mx351 6.36M/s | c06a cB0.7137 G79.389 E50.72 md30.1 mx192 6.43M/s
- v3c s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_CM0=2.5 TW_START=0]: sum 120.082 vs champ 123.590 (-2.838%) | t01a 47.725(-1.57%) s10a 34.066(-5.81%) c06a 38.291(-1.65%)
  diag: t01a cB0.6096 G90.784 E32.92 md16.9 mx93 6.98M/s | s10a cB0.6662 G79.140 E89.06 md39.7 mx346 6.54M/s | c06a cB0.7128 G79.693 E50.99 md29.7 mx160 6.73M/s
- v4o3a s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_CM0=2.5 TW_START=0 TW_PO3=0.5]: sum 119.948 vs champ 123.590 (-2.947%) | t01a 47.562(-1.91%) s10a 34.063(-5.82%) c06a 38.323(-1.57%)
  diag: t01a cB0.6113 G90.838 E33.98 md18.7 mx130 6.71M/s | s10a cB0.6752 G79.482 E86.73 md41.6 mx224 6.29M/s | c06a cB0.7150 G79.498 E48.71 md30.8 mx211 6.44M/s
- v4o3b s1 [TW_BAND0=1000 TW_BAND1=1000 TW_CW=1000 TW_T0=30 TW_T1=3 TW_CM0=2.5 TW_START=0 TW_PO3=0.8]: sum 120.153 vs champ 123.590 (-2.781%) | t01a 47.744(-1.53%) s10a 34.162(-5.55%) c06a 38.248(-1.76%)
  diag: t01a cB0.6136 G91.492 E33.28 md19.6 mx131 7.86M/s | s10a cB0.6766 G79.179 E82.67 md43.2 mx363 7.36M/s | c06a cB0.7137 G79.382 E49.92 md30.7 mx161 7.32M/s
- warm T0=3 t01a points: 48.4873231343
- warm T0=3 c06a points: 38.9335190401
- warm T0=3 s10a points: 36.1688099680
- warm T0=10 t01a points: 48.4873231343
- warm T0=10 c06a points: 38.9335190401
- warm T0=10 s10a points: 36.1688099680
- warm T0=30 t01a points: 48.4873231343
- warm T0=30 s10a points: 36.1688099680
- warm T0=30 c06a points: 38.9335190401
warm T0=3 t01a CUR score 48.4435 cB 0.6076 Gpl 92.079 E 31.07
warm T0=3 s10a CUR score 36.1688 cB 0.6788 Gpl 82.213 E 71.75
warm T0=10 t01a CUR score 47.9576 cB 0.6120 Gpl 91.800 E 32.96
warm T0=10 s10a CUR score 36.1353 cB 0.6789 Gpl 82.194 E 72.05
warm T0=30 s10a CUR score 33.8633 cB 0.7069 Gpl 81.177 E 84.30
warm T0=30 t01a CUR score 47.4291 cB 0.6263 Gpl 91.789 E 31.29
- Warm start from champion order (above, 3.3 s, T0 -> 1): best always = champion (no improvement). Final CURRENT state: T0=3 keeps it (s10a 36.17, t01a 48.44); T0=10 s10a 36.14, t01a 47.96; T0=30 melts to the from-scratch level (s10a 33.86 cB .707 E 84; t01a 47.43). => SA equilibrium at T~30 is ~-4..-6 % on sparse and cooling never returns to the champion basin.
- Polish of a weak beam (champion clock 40 = 0.25 s, s10a 34.95): twin 3 s at T0 3/8/15 -> 35.000/35.027/34.952 (+0.2 % max). Champion full 1.92 s CPU = 36.27. LS has almost no power to move between basins on sparse.
- v5a s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_T1=2 TW_BAND0=1000 TW_BAND1=1000 TW_T0=20]: sum 227.920 vs champ 235.389 (-3.173%) | t01a 47.608(-1.81%) t15a 42.326(-3.20%) s10a 34.058(-5.84%) s23a 32.905(-5.39%) c06a 38.486(-1.15%) t17a 32.537(-2.28%)
  diag: t01a cB0.6081 G90.900 E35.34 md16.7 mx92 7.92M/s | t15a cB0.7028 G88.959 E39.49 md25.7 mx139 7.67M/s | s10a cB0.6722 G79.959 E91.27 md40.7 mx222 7.50M/s | s23a cB0.7072 G78.650 E82.77 md38.8 mx189 7.43M/s | c06a cB0.7117 G80.011 E50.20 md29.8 mx204 7.43M/s | t17a cB0.9606 G88.611 E41.95 md26.3 mx201 7.54M/s
- v5b s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_T1=2 TW_BAND0=60 TW_BAND1=200 TW_T0=20]: sum 227.372 vs champ 235.389 (-3.406%) | t01a 47.815(-1.39%) t15a 42.706(-2.33%) s10a 33.864(-6.37%) s23a 32.257(-7.25%) c06a 38.369(-1.45%) t17a 32.362(-2.80%)
  diag: t01a cB0.6114 G91.407 E33.32 md18.2 mx107 7.48M/s | t15a cB0.7022 G90.512 E41.02 md25.6 mx138 7.41M/s | s10a cB0.6552 G78.656 E94.48 md32.4 mx119 7.19M/s | s23a cB0.6826 G76.846 E93.50 md27.4 mx122 7.19M/s | c06a cB0.7108 G79.031 E48.43 md29.1 mx112 6.65M/s | t17a cB0.9562 G87.154 E41.59 md20.6 mx116 7.42M/s
- v5c s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_T1=2 TW_BAND0=1000 TW_BAND1=1000 TW_T0=20 TW_PTW=0 TW_POR=0.55]: sum 229.338 vs champ 235.389 (-2.570%) | t01a 47.767(-1.49%) t15a 42.696(-2.35%) s10a 34.825(-3.72%) s23a 33.010(-5.09%) c06a 38.568(-0.94%) t17a 32.472(-2.48%)
  diag: t01a cB0.6083 G91.017 E33.99 md16.9 mx130 11.26M/s | t15a cB0.7056 G90.465 E39.23 md27.2 mx126 11.06M/s | s10a cB0.6755 G80.397 E81.22 md42.7 mx238 10.80M/s | s23a cB0.7083 G79.755 E87.56 md41.1 mx379 10.81M/s | c06a cB0.7149 G79.637 E46.10 md31.2 mx385 10.51M/s | t17a cB0.9620 G88.519 E41.92 md27.4 mx339 10.98M/s
- v6a s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2 TW_K=5]: sum 227.602 vs champ 235.389 (-3.308%) | t01a 47.328(-2.39%) t15a 42.167(-3.56%) s10a 34.457(-4.73%) s23a 32.886(-5.44%) c06a 38.257(-1.74%) t17a 32.507(-2.37%)
  diag: t01a cB0.6128 G90.449 E34.29 md19.1 mx140 11.26M/s | t15a cB0.7158 G89.903 E38.35 md31.1 mx160 10.72M/s | s10a cB0.6825 G80.207 E81.84 md44.7 mx347 10.60M/s | s23a cB0.7121 G80.691 E93.33 md41.2 mx237 10.65M/s | c06a cB0.7189 G79.168 E46.38 md33.1 mx223 10.47M/s | t17a cB0.9610 G88.352 E41.31 md26.0 mx238 11.23M/s
- v6b s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2 TW_K=12]: sum 228.366 vs champ 235.389 (-2.983%) | t01a 47.576(-1.88%) t15a 42.552(-2.68%) s10a 34.154(-5.57%) s23a 33.048(-4.98%) c06a 38.584(-0.90%) t17a 32.453(-2.53%)
  diag: t01a cB0.6069 G90.616 E35.26 md16.7 mx86 11.19M/s | t15a cB0.7036 G89.945 E40.04 md26.0 mx154 10.70M/s | s10a cB0.6678 G79.359 E88.33 md39.3 mx221 10.77M/s | s23a cB0.7042 G79.484 E87.35 md39.3 mx225 10.77M/s | c06a cB0.7110 G80.853 E52.53 md29.2 mx185 10.29M/s | t17a cB0.9608 G88.517 E42.81 md26.0 mx281 10.85M/s
- v6c s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=30 TW_T1=1]: sum 227.984 vs champ 235.389 (-3.146%) | t01a 47.651(-1.72%) t15a 42.369(-3.10%) s10a 34.506(-4.60%) s23a 32.829(-5.61%) c06a 38.282(-1.67%) t17a 32.346(-2.85%)
  diag: t01a cB0.6099 G91.318 E35.46 md17.9 mx126 11.05M/s | t15a cB0.7075 G90.015 E40.48 md28.1 mx187 10.87M/s | s10a cB0.6812 G80.966 E86.47 md43.4 mx210 10.58M/s | s23a cB0.7162 G79.152 E82.56 md43.5 mx378 10.75M/s | c06a cB0.7139 G79.054 E48.10 md30.9 mx379 10.52M/s | t17a cB0.9621 G87.880 E41.54 md28.6 mx195 10.91M/s
- champion mirror9 s1 clock 2.55 sum 928.253 (twin/champ/)
- fin_lp16 s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2]: sum 614.395 vs champ 632.922 (-2.927%) | c06a 38.486(-1.15%) c06b 38.320(-1.01%) s10a 34.461(-4.72%) s10b 33.910(-5.61%) s23a 32.811(-5.66%) s23b 32.758(-5.16%) t01a 47.523(-1.99%) t01b 47.709(-1.36%) t03a 34.110(-3.63%) t03b 33.966(-3.91%) t14a 45.181(-2.09%) t14b 45.099(-2.22%) t15a 42.585(-2.61%) t15b 42.440(-2.94%) t17a 32.426(-2.61%) t17b 32.611(-1.92%)
  diag: c06a cB0.7108 G79.857 E50.10 md28.5 mx172 11.16M/s | c06b cB0.7158 G79.505 E48.38 md30.6 mx238 11.12M/s | s10a cB0.6728 G80.381 E87.72 md40.6 mx412 11.22M/s | s10b cB0.6765 G79.401 E87.85 md41.7 mx257 11.22M/s | s23a cB0.7054 G79.137 E88.14 md39.1 mx238 11.38M/s | s23b cB0.7091 G79.372 E88.58 md40.6 mx345 11.47M/s | t01a cB0.6112 G90.875 E34.59 md18.8 mx95 11.24M/s | t01b cB0.6094 G90.867 E33.49 md18.2 mx151 11.64M/s | t03a cB0.8682 G86.220 E55.63 md17.6 mx95 11.45M/s | t03b cB0.8693 G85.549 E54.68 md17.6 mx126 11.42M/s | t14a cB0.6536 G89.869 E35.61 md19.9 mx82 11.76M/s | t14b cB0.6485 G89.284 E37.00 md18.4 mx91 11.59M/s | t15a cB0.7071 G90.441 E39.73 md28.3 mx157 11.21M/s | t15b cB0.7070 G89.914 E39.57 md28.2 mx127 11.06M/s | t17a cB0.9617 G87.436 E38.91 md27.9 mx234 11.21M/s | t17b cB0.9632 G89.579 E42.95 md28.4 mx212 12.00M/s
- fin_m9 s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2]: sum 908.150 vs champ 928.253 (-2.166%) | m9:t01 48.063(-1.49%) m9:t02 43.126(-2.51%) m9:t03 34.300(-3.78%) m9:t04 32.308(-2.42%) m9:t05 29.595(-2.27%) m9:t06 39.629(-2.61%) m9:t07 32.896(-0.64%) m9:t08 40.166(-1.37%) m9:t09 32.848(-3.08%) m9:t10 35.677(-4.63%) m9:t11 47.451(-0.86%) m9:t12 27.265(-2.14%) m9:t13 26.641(-1.38%) m9:t14 45.178(-2.47%) m9:t15 42.815(-2.79%) m9:t16 36.344(-0.65%) m9:t17 32.777(-2.36%) m9:t18 29.489(-3.47%) m9:t19 39.998(-1.15%) m9:t20 26.986(+0.00%) m9:t21 40.752(-1.12%) m9:t22 33.840(-2.98%) m9:t23 34.560(-6.18%) m9:t24 48.640(-0.25%) m9:t25 26.807(-2.24%)
  diag: m9:t01 cB0.6116 G91.634 E31.45 md18.8 mx91 11.26M/s | m9:t02 cB0.7054 G90.252 E34.34 md23.2 mx140 11.24M/s | m9:t03 cB0.8708 G87.167 E54.97 md17.8 mx96 11.13M/s | m9:t04 cB0.9816 G90.313 E40.70 md28.6 mx230 11.66M/s | m9:t05 cB0.9691 G82.633 E61.75 md11.2 mx56 12.13M/s | m9:t06 cB0.7167 G85.668 E54.35 md31.6 mx165 11.18M/s | m9:t07 cB0.8967 G78.077 E31.92 md2.7 mx14 11.35M/s | m9:t08 cB0.8191 G91.215 E16.03 md7.9 mx31 12.14M/s | m9:t09 cB0.9308 G87.035 E45.78 md14.6 mx93 11.88M/s | m9:t10 cB0.6753 G83.330 E87.03 md41.5 mx392 11.43M/s | m9:t11 cB0.6254 G91.555 E31.56 md11.8 mx92 11.81M/s | m9:t12 cB0.9867 G79.258 E83.03 md8.5 mx43 12.09M/s | m9:t13 cB0.6371 G68.574 E227.26 md20.2 mx123 11.10M/s | m9:t14 cB0.6525 G89.605 E35.27 md20.4 mx120 11.96M/s | m9:t15 cB0.7100 G90.330 E35.19 md29.3 mx134 11.57M/s | m9:t16 cB0.8573 G88.202 E38.12 md5.3 mx20 11.88M/s | m9:t17 cB0.9609 G88.682 E38.37 md28.4 mx320 11.42M/s | m9:t18 cB0.9559 G82.883 E72.24 md11.8 mx78 12.18M/s | m9:t19 cB0.7068 G82.763 E44.79 md19.6 mx87 11.06M/s | m9:t20 cB0.9316 G52.444 E11.49 md0.4 mx2 10.01M/s | m9:t21 cB0.8118 G91.938 E15.57 md9.1 mx68 11.73M/s | m9:t22 cB0.9035 G87.239 E45.11 md14.3 mx100 11.38M/s | m9:t23 cB0.7083 G84.426 E92.90 md40.4 mx290 11.12M/s | m9:t24 cB0.6089 G89.392 E20.98 md4.3 mx12 11.09M/s | m9:t25 cB0.9911 G79.246 E89.32 md8.6 mx34 12.26M/s
- fin_small s2 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2]: sum 108.676 vs champ 108.857 (-0.167%) | m9:t20 26.986(+0.00%) m9:t24 48.640(-0.25%) m9:t07 33.050(-0.17%)
  diag: m9:t20 cB0.9316 G52.444 E11.49 md0.4 mx2 11.07M/s | m9:t24 cB0.6070 G90.017 E24.05 md4.3 mx12 12.26M/s | m9:t07 cB0.8967 G78.336 E30.54 md2.7 mx14 12.24M/s
- fin_small s3 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2]: sum 108.519 vs champ 108.857 (-0.310%) | m9:t20 26.986(+0.00%) m9:t24 48.664(-0.20%) m9:t07 32.869(-0.72%)
  diag: m9:t20 cB0.9316 G52.444 E11.49 md0.4 mx2 11.22M/s | m9:t24 cB0.6068 G90.334 E25.00 md4.2 mx12 12.47M/s | m9:t07 cB0.8978 G77.743 E30.54 md2.8 mx14 12.39M/s
t20 s1 champ 26.9862859982 twin 26.9862859982
t20 s2 champ 26.9862859982 twin 26.9862859982
t20 s3 champ 26.9862859982 twin 26.9862859982
t24 s1 champ 48.7634918822 twin 48.6399030988
t24 s2 champ 48.7634918822 twin 48.6399704587
t24 s3 champ 48.7634918822 twin 48.6638522461
t07 s1 champ 33.1076077754 twin 32.8960691826
t07 s2 champ 33.1076077754 twin 33.0497359831
t07 s3 champ 33.1076077754 twin 32.8693384600
- v7mux15 s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2 TW_MUX=1.5]: sum 227.419 vs champ 235.389 (-3.386%) | t01a 47.684(-1.66%) t15a 42.373(-3.09%) s10a 34.369(-4.98%) s23a 32.790(-5.72%) c06a 38.024(-2.34%) t17a 32.178(-3.36%)
  diag: t01a cB0.6110 G89.812 E29.12 md18.4 mx128 11.68M/s | t15a cB0.7101 G88.534 E33.72 md29.5 mx190 11.51M/s | s10a cB0.6708 G77.012 E68.76 md40.6 mx368 11.49M/s | s23a cB0.7148 G77.380 E72.62 md41.7 mx353 11.54M/s | c06a cB0.7191 G76.086 E37.25 md32.8 mx294 11.46M/s | t17a cB0.9634 G85.856 E36.16 md25.7 mx169 11.81M/s
- v7mux25 s1 [TW_CW=1000 TW_PO3=0.8 TW_CM0=2.5 TW_START=0 TW_BAND0=1000 TW_BAND1=1000 TW_PTW=0 TW_POR=0.55 TW_T0=20 TW_T1=2 TW_MUX=2.5]: sum 220.565 vs champ 235.389 (-6.297%) | t01a 46.835(-3.41%) t15a 41.501(-5.08%) s10a 32.710(-9.56%) s23a 31.475(-9.50%) c06a 36.780(-5.53%) t17a 31.265(-6.10%)
  diag: t01a cB0.6173 G87.102 E25.07 md20.1 mx97 11.43M/s | t15a cB0.7158 G84.831 E27.46 md31.1 mx158 11.85M/s | s10a cB0.6845 G72.131 E54.17 md43.6 mx284 11.57M/s | s23a cB0.7104 G71.476 E55.88 md41.1 mx278 11.59M/s | c06a cB0.7270 G71.352 E30.89 md36.4 mx384 11.84M/s | t17a cB0.9656 G81.003 E31.44 md25.7 mx265 11.97M/s
- Gap decomposition fin_lp16 vs champion s1 (decomp.py; % of score, log terms):
  c06a   cost +0.73%  G -1.27%  E -0.61%  total -1.16%
  c06b   cost +0.33%  G -0.36%  E -0.98%  total -1.01%
  s10a   cost +0.60%  G -2.24%  E -3.19%  total -4.84%
  s10b   cost -0.71%  G -3.51%  E -1.54%  total -5.77%
  s23a   cost +0.32%  G -3.39%  E -2.76%  total -5.82%
  s23b   cost -0.07%  G -2.14%  E -3.09%  total -5.30%
  t01a   cost -0.39%  G -0.80%  E -0.82%  total -2.01%
  t01b   cost -0.15%  G -0.48%  E -0.74%  total -1.37%
  t03a   cost +0.07%  G -1.27%  E -2.50%  total -3.70%
  t03b   cost -0.11%  G -1.95%  E -1.93%  total -3.99%
  t14a   cost -0.49%  G -0.54%  E -1.09%  total -2.12%
  t14b   cost +0.48%  G -0.77%  E -1.95%  total -2.24%
  t15a   cost -0.40%  G -0.95%  E -1.29%  total -2.64%
  t15b   cost -0.39%  G -0.68%  E -1.91%  total -2.99%
  t17a   cost -0.31%  G -1.64%  E -0.70%  total -2.65%
  t17b   cost -0.35%  G -0.57%  E -1.02%  total -1.94%
  MEAN   cost -0.05%  G -1.41%  E -1.63%  total -3.10%

## VERDICT (KILL triggered)
Best LS (fin config: Smith-EDF start, cost multiplier 2.5->1, T 20->2 S-pts, no band, no twin, 80 % sequential or-3opt + guided Or-opt + short X M Y + random Or-opt; 3.3 s CPU, 5-8.5 MB RSS, ~11 M proposals/s with 3 jobs on the loaded Mac):
lp16 614.395 vs champion 632.922 (-2.93 %); mirror9 908.150 vs 928.253 (-2.17 %). Families (lp16): dense t01/t14/t15/t17 -1.4..-3.0 %, t03 -3.6..-3.9 %, sparse s10/s23 -4.7..-5.7 %, clustered c06 -1.0..-1.2 %.
Small tests paired seeds 1-3: t20 exact tie (26.986 x3), t24 -0.21..-0.25 %, t07 -0.18..-0.72 %. No family within 0.3 %.
Component accounting (lp16 mean): COST -0.05 % (cost discipline is SOLVED by the cost multiplier: cB matches the champion), G -1.41 %, E -1.63 %, i.e. the whole gap is link value W = S - mu R (~-3 %). Raising the R weight (MUX 1.5/2.5) trades G for E: -3.39 % / -6.30 %. 15 s CPU (no cost mult) still -2.24 % on t01a/s10a/c06a -> not speed.
Twin exchange: best-of-9 guided twin costs ~35 % speed and is -0.6 % vs Or-opt only at equal settings (v5a vs v5c); rank band 30->150 or 60->200 hurts sparse (G 76-79 vs 82) without fixing anything. Warm-start test: the champion basin is stable for T<=10 but T 30 melts it to the from-scratch level; LS polish of a 0.25 s beam output gains only +0.2 %.
Conclusion: the failure is not stranding/cost but ATSP link quality (G and E together) — the LS cannot assemble the champion's chains (champion W/link s10a 70.7 vs LS 65-69).

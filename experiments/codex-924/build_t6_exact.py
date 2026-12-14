from pathlib import Path
H=Path(__file__).resolve().parent;R=H.parents[1]
s=(R/'releases/T6p/submission.cpp').read_text()
a=s.index('if(steer){Xf i=0;i<(int)cur.Zn();i++){int idx=i,nx=-1;')
b=s.index('int bi=-1;',a)
replacement='''if(steer||fbRd<7){for(int i=0;i<(int)cur.size();i++){int idx=i,nx=-1;double v=0,g=0,e=0;for(int k=n-1;k>=0;k--){const int t=ha[(size_t)k*W+idx];if(nx>=0){if(fbRd<7){g+=I.S[(size_t)sm[t]*n+sm[nx]];e+=I.R[(size_t)sm[t]*n+sm[nx]];}else v+=W0[(size_t)t*n+nx];}nx=t;idx=hp[(size_t)k*W+idx];}cur[i].val=fbRd<7?log(std::max(1e-100,I.Q+g))-.002*e:v;}}'''
s=s[:a]+replacement+s[b:]
s=s.replace('// T6 table + scoped target probe','// Experimental T6p + exact final ranking in main beam rounds; calibration unchanged',1)
(H/'t6-exact.cpp').write_text(s);print('source bytes',len(s.encode()));assert len(s.encode())<=65536

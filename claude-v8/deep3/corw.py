import sys,numpy as np
# corw.py TAG : corr of fixed-width completions (out/rw_TAG_W.txt) with 2x completions (out/c_TAG_s1/s2)
tag=sys.argv[1]
c={}
for s in (1,2):
    for l in open(f'out/c_{tag}_s{s}.txt'):
        a=l.split();c.setdefault(int(a[0]),[]).append(float(a[3]))
L=[l for l in open(f'out/dr_{tag}.txt').read().split('\n')[1:] if '|' in l];key={int(l.split()[0]):float(l.split()[1]) for l in L}
for w in (4,16,64,256):
    try: f=open(f'out/rw_{tag}_{w}.txt')
    except: continue
    r={};tt=[]
    for l in f:
        a=l.split()
        if len(a)>=5 and a[2]=='points:': r[int(a[0])]=float(a[3]);tt.append(float(a[4]))
    ids=[i for i in r if i in c];x=np.log([r[i] for i in ids]);y=np.log([np.mean(c[i]) for i in ids])
    top=np.argsort(-x)[:10]
    print(f'{tag} W{w:4d} n{len(ids)} corr {np.corrcoef(x,y)[0,1]:+.3f} mean rw {np.exp(x).mean():.4f} top10-by-rw mean compl {np.exp(y[top]).mean():.4f} vs all {np.exp(y).mean():.4f}  med secs {np.median(tt):.3f}')

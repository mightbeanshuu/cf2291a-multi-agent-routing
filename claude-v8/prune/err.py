import sys
def load(fn):
    rows=[];fin=None
    for l in open(fn):
        if l.startswith('TR '):
            a,b,c,d=l.split('|');f=a.split();kv=dict(x.split('=') for x in f[4:])
            rows.append((int(f[3]),float(kv['cut'])-float(kv['key']),list(map(float,b.split()[1:]))))
        if l.startswith('TRFIN'):
            kv=dict(x.split('=') for x in l.split()[3:] if '=' in x);fin=float(kv['tgtLinks'])-float(kv['tgtCost'])
    return rows,fin
print("  k   | target: H  R  e=H-R  def | beampath: H  R  e  def | e_T-e_B")
A,fa=load(sys.argv[1]);Bb,fb=load(sys.argv[2]);n=len(A)
print(f"final T {fa:.5f}  beam {fb:.5f}")
for q in [0.02,0.05,0.1,0.15,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9]:
    k=int(q*n);_,dA,T=A[k];_,dB,Bp=Bb[k]
    hT=T[2]+T[3]+T[4];rT=fa-T[0]-T[1];hB=Bp[2]+Bp[3]+Bp[4];rB=fb-Bp[0]-Bp[1]
    print(f"{k:4d} | {hT:.4f} {rT:.4f} {hT-rT:+.5f} {dA:+.5f} | {hB:.4f} {rB:.4f} {hB-rB:+.5f} {dB:+.5f} | {hT-rT-(hB-rB):+.5f}")

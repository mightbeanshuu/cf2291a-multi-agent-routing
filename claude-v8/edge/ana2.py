#!/usr/bin/env python3
"""ana2.py TRACE [call] [step]: per-depth window/carry columns for O and F"""
import sys,collections
calls={};SH=collections.defaultdict(dict)
for ln in open(sys.argv[1]):
    w=ln.split()
    if w and w[0]=='CALL':calls[int(w[1])]={w[i]:float(w[i+1]) for i in range(2,len(w)-1,2)}
    elif w and w[0]=='SH':
        head=ln.split('|')[0].split()[4:];d={head[i]:float(head[i+1]) for i in range(0,len(head)-1,2)};d['cl']=[[float(x) for x in seg.split()] for seg in ln.split('|')[1:]];SH[(int(w[1]),int(w[3]))][int(w[2])]=d
sel=int(sys.argv[2]) if len(sys.argv)>2 and int(sys.argv[2])>=0 else max(calls,key=lambda c:calls[c]['W']);step=int(sys.argv[3]) if len(sys.argv)>3 else 20
O=SH[(sel,1)];F=SH[(sel,2)];n=int(calls[sel]['n'])
print('  k | O: links0 reg  car carB nbw minblk cnt(avg over step) nblk(c0) | F: links0 reg car carB nbw minblk cnt nblk | O-F links0, reg')
for k in range(0,n,step):
    def row(D):
        ks=[j for j in range(k,min(n,k+step)) if j in D];d=D[k]
        return '%8.1f %6.1f %4d %3d %3d %4.2f %5.1f %3d'%(d['links0'],d['reg'],d['car'],d['carB'],d['nbw'],sum(D[j]['minblk'] for j in ks)/len(ks),sum(D[j]['cnt'] for j in ks)/len(ks),d['cl'][0][0])
    print('%4d | %s | %s | %7.1f %6.1f'%(k,row(O),row(F),O[k]['links0']-F[k]['links0'],O[k]['reg']-F[k]['reg']))

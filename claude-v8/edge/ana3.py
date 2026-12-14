#!/usr/bin/env python3
"""ana3.py TRACE nO [call] : multi-shadow summary. Shadows 1..nO = oracles (O), the rest = judge-budget orders (F). S-units."""
import sys,collections,statistics as st
calls={};SH=collections.defaultdict(dict)
for ln in open(sys.argv[1]):
    w=ln.split()
    if w and w[0]=='CALL':calls[int(w[1])]={w[i]:float(w[i+1]) for i in range(2,len(w)-1,2)}
    elif w and w[0]=='SH':
        head=ln.split('|')[0].split()[4:];d={head[i]:float(head[i+1]) for i in range(0,len(head)-1,2)};d['cl']=[[float(x) for x in seg.split()] for seg in ln.split('|')[1:]];SH[(int(w[1]),int(w[3]))][int(w[2])]=d
nO=int(sys.argv[2]);sel=int(sys.argv[3]) if len(sys.argv)>3 else max(calls,key=lambda c:calls[c]['W'])
c=calls[sel];ht=c['HT'];n=int(c['n']);D2=c['D2'];print('call',sel,c)
ids=sorted(si for (cc,si) in SH if cc==sel)
def fut(D,k):
    last=max(D);return D[last]['links']+D[last]['link']-D[k]['links'],D[last]['reg']-D[k]['reg']
print('shadow: final links0-reg | depths below cut, first, max cutgap | natural in-beam depths | min bestgap (ahead of beam best) | spread median')
fin={}
for si in ids:
    D=SH[(sel,si)];ks=sorted(D);last=ks[-1];pr=[k for k in ks if D[k]['cutgap']>0]
    fin[si]=D[last]['links0']-D[last]['reg']
    print(' %s%d: %9.1f | %3d %4s %6.1f | %3d | %7.1f at k=%d | %.1f'%('O' if si<=nO else 'F',si,fin[si],len(pr),pr[0] if pr else '-',max([D[k]['cutgap'] for k in pr] or [0]),sum(1 for k in ks if D[k]['inb']),min(D[k]['bestgap'] for k in ks[1:]),min(ks[1:],key=lambda k:D[k]['bestgap']),st.median(D[k]['spread'] for k in ks)))
Os=[si for si in ids if si<=nO];Fs=[si for si in ids if si>nO]
def avg(S,f):return st.mean(f(SH[(sel,si)]) for si in S)
print('\nO minus F (group means) by depth: prefix = steered links - regret ; pred = ht*(Hin+Hout) ; fut = realised future links - future regret (steered) ; H-blind = fut diff - pred diff')
print('    k  prefix    pred     fut  | over-credit O, F (pred - future links)')
for q in (0.05,0.1,0.15,0.25,0.4,0.5,0.6,0.75,0.9):
    k=int(q*n)
    pre=lambda D:D[k]['links']-D[k]['reg'];pred=lambda D:ht*(D[k]['Hin']+D[k]['Hout']);fu=lambda D:fut(D,k)[0]-fut(D,k)[1];ov=lambda D:ht*(D[k]['Hin']+D[k]['Hout'])-fut(D,k)[0]
    print(' %4d %7.1f %7.1f %7.1f  | %7.1f %7.1f'%(k,avg(Os,pre)-avg(Fs,pre),avg(Os,pred)-avg(Fs,pred),avg(Os,fu)-avg(Fs,fu),avg(Os,ov),avg(Fs,ov)))
print('\nclass decomposition, mean over depths in range and over shadows: n agents, over-credit per agent = ht*(credIn+credOut-realIn-realOut)/n ; share of the (F minus O) over-credit gap carried by the class')
names=['blocked','blocker','free']
for lo,hi in [(0,n//4),(n//4,n//2),(n//2,3*n//4),(3*n//4,n-5)]:
    def tot(S,cix,j):  # mean over shadows of mean over depths of sum
        return st.mean(st.mean((SH[(sel,si)][k]['cl'][cix][0] if j==0 else ht*(SH[(sel,si)][k]['cl'][cix][1]+SH[(sel,si)][k]['cl'][cix][2]-SH[(sel,si)][k]['cl'][cix][3]-SH[(sel,si)][k]['cl'][cix][4])) for k in range(lo,hi)) for si in S)
    gap=[tot(Fs,ci,1)-tot(Os,ci,1) for ci in range(3)] if Fs else [0,0,0];G=sum(gap) or 1
    s=' depth %3d-%3d:'%(lo,hi)
    for ci in range(3):
        nOa=tot(Os,ci,0);oO=tot(Os,ci,1);s+=' %s O n=%.1f over/agent=%.2f'%(names[ci],nOa,oO/max(nOa,1e-9))
        if Fs:nF=tot(Fs,ci,0);oF=tot(Fs,ci,1);s+=' F n=%.1f over/agent=%.2f gapshare=%.0f%% (pop %.0f%%);'%(nF,oF/max(nF,1e-9),100*gap[ci]/G,100*nF/sum(tot(Fs,cj,0) for cj in range(3)))
    print(s+' total gap %.1f'%sum(gap))
print('\nwindow/blocking stats (mean over depths, then over shadows) O / F:')
def stat(S,f):return st.mean(st.mean(f(SH[(sel,si)][k]) for k in SH[(sel,si)]) for si in S) if S else float('nan')
for nm,f in (('jump over unplaced lower-rank agents (cnt)',lambda d:d['cnt']),('cnt>=D2 (depth share)',lambda d:float(d['cnt']>=D2)),('cnt>=0.9*D2',lambda d:float(d['cnt']>=.9*D2)),('lowest unplaced agent is blocked (depth share)',lambda d:d['minblk']),('blocked agents among first D2 unplaced',lambda d:d['nbw']),('unplaced in window',lambda d:min(d['nun'],D2)),('blocked unplaced (all)',lambda d:d['cl'][0][0]),('best in-link source is blocked (count)',lambda d:d['inBlk']),('best out-link target is blocked (count)',lambda d:d['outBlk']),('unplaced',lambda d:d['nun'])):
    print('  %-48s %8.3f / %8.3f'%(nm,stat(Os,f),stat(Fs,f)))
print('  max cnt O: %s  F: %s'%([max(d['cnt'] for d in SH[(sel,si)].values()) for si in Os],[max(d['cnt'] for d in SH[(sel,si)].values()) for si in Fs]))

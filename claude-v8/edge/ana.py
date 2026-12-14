#!/usr/bin/env python3
"""ana.py TRACEFILE [call] : summarise SH lines (shadow 1 = oracle O, shadow 2 = beam-quality order F). Units: S-units."""
import sys,re,collections
calls={};SH=collections.defaultdict(dict);BM=collections.defaultdict(list)
for ln in open(sys.argv[1]):
    w=ln.split()
    if not w:continue
    if w[0]=='CALL':calls[int(w[1])]={w[i]:float(w[i+1]) for i in range(2,len(w)-1,2)}
    elif w[0]=='SH':
        c,k,si=int(w[1]),int(w[2]),int(w[3]);head=ln.split('|')[0].split()[4:];d={head[i]:float(head[i+1]) for i in range(0,len(head)-1,2)}
        cl=[[float(x) for x in seg.split()] for seg in ln.split('|')[1:]];d['cl']=cl;SH[(c,si)][k]=d
    elif w[0]=='BM':
        BM[int(w[1])].append((int(w[2]),{w[i]:float(w[i+1]) for i in range(3,len(w)-1,2)}))
for c in sorted(calls):print('CALL',c,calls[c])
sel=int(sys.argv[2]) if len(sys.argv)>2 else max(calls,key=lambda c:calls[c]['W'])
ht=calls[sel]['HT'];O=SH[(sel,1)];F=SH.get((sel,2),{});n=int(calls[sel]['n'])
print('== call',sel,'depths',len(O))
pr=[k for k in sorted(O) if O[k]['cutgap']>0]
print('oracle below cut at %d of %d depths; first %s; in-beam (natural) at %d depths; last natural in-beam depth %s'%(len(pr),len(O),pr[:1],sum(1 for k in O if O[k]['inb']),max([k for k in O if O[k]['inb']] or [-1])))
if F:
    prF=[k for k in sorted(F) if F[k]['cutgap']>0];print('F below cut at %d depths; in-beam at %d'%(len(prF),sum(1 for k in F if F[k]['inb'])))
# runs
runs=[];
for k in pr:
    if runs and runs[-1][1]==k-1:runs[-1][1]=k
    else:runs.append([k,k])
print('pruned runs:',' '.join('%d-%d'%(a,b) if a!=b else str(a) for a,b in runs[:40]))
def fut(D,k):
    # realised future of the shadow from depth k: links (steered units) and regret
    last=max(D);return D[last]['links']+D[last]['link']-D[k]['links'], D[last]['reg']-D[k]['reg']
print('\nper-depth table (every n/15): cutgap>0 means pruned. pred=ht*(Hin+Hout); realised future links FL, future regret FR; over = pred - FL (H ignores FR)')
print('  k | O: cutgap bestgap rank/We  links   reg    pred     FL     FR   over | F: cutgap links  reg  pred   FL   FR  over | O-F: prefix(l-r) pred  FL-FR | spread')
step=max(1,n//15)
for k in sorted(O):
    if k%step and k not in (pr[:1]):continue
    o=O[k];fl,fr=fut(O,k);po=ht*(o['Hin']+o['Hout'])
    s='%4d | %7.1f %7.1f %6d/%-5d %7.1f %6.1f %7.1f %7.1f %5.1f %6.1f'%(k,o['cutgap'],o['bestgap'],o['better'],o['We'],o['links'],o['reg'],po,fl,fr,po-fl)
    if k in F:
        f=F[k];fl2,fr2=fut(F,k);pf=ht*(f['Hin']+f['Hout'])
        s+=' | %7.1f %7.1f %6.1f %7.1f %7.1f %5.1f %6.1f | %7.1f %6.1f %6.1f'%(f['cutgap'],f['links'],f['reg'],pf,fl2,fr2,pf-fl2,(o['links']-o['reg'])-(f['links']-f['reg']),po-pf,(fl-fr)-(fl2-fr2))
    s+=' | %.1f'%o['spread'];print(s)
# class decomposition: over-credit per agent by class, averaged over depths in ranges
print('\nclass decomposition (0 blocked, 1 blocker, 2 free): per unplaced agent, ht*(crIn+crOut) - ht*(realIn+realOut), averaged over depth ranges')
def cls(D,ks):
    out=[]
    for c in range(3):
        cn=sum(D[k]['cl'][c][0] for k in ks);cr=sum(ht*(D[k]['cl'][c][1]+D[k]['cl'][c][2]) for k in ks);re_=sum(ht*(D[k]['cl'][c][3]+D[k]['cl'][c][4]) for k in ks)
        out.append((cn/len(ks),cr/len(ks),re_/len(ks),(cr-re_)/max(cn,1e-9)))
    return out
for lo,hi in [(0,n//4),(n//4,n//2),(n//2,3*n//4),(3*n//4,n-5)]:
    ks=[k for k in O if lo<=k<hi]
    if not ks:continue
    for tag,D in (('O',O),('F',F)):
        if not D:continue
        cc=cls(D,ks);print(' depth %3d-%3d %s: '%(lo,hi,tag)+' ; '.join('c%d n=%.1f cred=%.1f real=%.1f over/agent=%.2f'%(c,*cc[c]) for c in range(3))+' ; total over=%.1f'%sum(x[1]-x[2] for x in cc))
# window stats
print('\nwindow / blocking stats on the oracle path (mean over depths): ')
import statistics as st
for tag,D in (('O',O),('F',F)):
    if not D:continue
    ks=sorted(D);print(' %s: cnt(jump over unplaced) mean %.1f max %d ; D2 %d ; depths with cnt>=D2: %d ; minRank agent blocked at %.1f%% of depths ; blocked in window mean %.1f of %.1f ; carried mean %.1f (blocked %.1f) ; best-in from blocked src %.1f ; best-out to blocked tgt %.1f'%(tag,st.mean(D[k]['cnt'] for k in ks),max(D[k]['cnt'] for k in ks),calls[sel]['D2'],sum(1 for k in ks if D[k]['cnt']>=calls[sel]['D2']),100*st.mean(D[k]['minblk'] for k in ks),st.mean(D[k]['nbw'] for k in ks),st.mean(min(D[k]['nun'],calls[sel]['D2']) for k in ks),st.mean(D[k]['car'] for k in ks),st.mean(D[k]['carB'] for k in ks),st.mean(D[k]['inBlk'] for k in ks),st.mean(D[k]['outBlk'] for k in ks)))
if BM.get(sel):
    print('\nbeam-level (BM) rows:');
    for k,d in BM[sel]:print('  k %d '%k+' '.join('%s %g'%(a,b) for a,b in d.items()))

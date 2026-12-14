# autopsy.py INST ORDER_A TRACE_A [ORDER_B TRACE_B] : where would the beam drop order A?  (B = the beam's own output traced the same way, as reference)
import sys, os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from lib import *
def parse(tr):
    calls={}
    for ln in open(tr):
        a=ln.split()
        if not a or a[0] not in('TR','IN'): continue
        c=int(a[1]); k=int(a[2]); d=calls.setdefault(c,{})
        e=d.setdefault(k,{})
        if a[0]=='TR':
            if a[3]=='NG': e['ng']=1
            elif a[3]=='LOST': e['lost']=1
            else: e['better']=int(a[3]); e['We']=int(a[4]); e['P']=int(a[5]); e['gap']=float(a[6])
        else: e['in']=int(a[3])
    return calls
def main_call(calls):
    return max(calls,key=lambda c:max([e.get('We',0) for e in calls[c].values()]+[0]))
def prof(I,p):
    # per depth d (after placing p[d]): cumulative link value and regret in objective units, beam convention
    n=I.n; alpha=1.0/(I.Q+0.92*100*(n-1)); W=alpha*I.S-0.002*I.R
    L=np.zeros(n); Rg=np.zeros(n); placed=np.zeros(n,bool); rk=I.rk; o=I.o; pin=I.pin; sm=np.array(I.sm)
    accL=0; accR=0
    for k,v in enumerate(p):
        if k: accL+=W[p[k-1],v]
        low=sm[:rk[v]]; un=low[~placed[low]]
        accR+=(o[v]*pin[un]-pin[v]*o[un]).sum()/I.B   # regret vs unplaced lower-rank agents (>=0)
        placed[v]=True; L[k]=accL; Rg[k]=accR
    return L,Rg
if __name__=="__main__":
    I=Inst(sys.argv[1]); A=rd(sys.argv[2]); ca=parse(sys.argv[3]); ma=main_call(ca); n=I.n
    print('calls:',{c:(len(ca[c]),max([e.get('We',0) for e in ca[c].values()]+[0]),sum(1 for e in ca[c].values() if e.get('in')==0),sum(1 for e in ca[c].values() if 'ng' in e)) for c in ca},' (depths, maxWe, IN=0 count, NG count); main =',ma)
    LA,RA=prof(I,A); sa=I.stats(A)
    B=None
    if len(sys.argv)>5:
        B=rd(sys.argv[4]); cb=parse(sys.argv[5]); mb=main_call(cb); LB,RB=prof(I,B); sb=I.stats(B)
        print('A pts %.4f  B pts %.4f  (A-B)/B %+.3f%%   final f: A %.5f B %.5f diff %+.5f (objective units; 1e-3 = 0.1 %%)'%(sa['pts'],sb['pts'],100*(sa['pts']/sb['pts']-1),LA[-1]-RA[-1],LB[-1]-RB[-1],LA[-1]-RA[-1]-LB[-1]+RB[-1]))
    da=ca[ma]; ks=sorted(da)
    print('depth | A: better/We  rank%  gap(1e-3) IN |' + (' dLinks dReg  df=A-B(1e-3) | dScore(1e-3) dH=dScore-df | dFuture(true) | H-bias=dH-dFuture' if B else ''))
    step=max(1,n//30)
    for k in ks:
        e=da[k]
        if not(k%step==0 or e.get('in')==0 and (k<6 or da.get(k-1,{}).get('in',1)==1)): continue
        if 'gap' not in e: print('%4d  %s'%(k,'NG' if 'ng' in e else 'LOST')); continue
        s='%4d | %6d/%-6d %5.1f%% %7.2f  %s |'%(k,e['better'],e['We'],100.0*e['better']/max(1,e['We']),1e3*e['gap'],e.get('in','?'))
        if B and k in cb[mb] and 'gap' in cb[mb][k]:
            # trace depth k = choosing agent at position k (0-based) -> prefix through position k
            df=(LA[k]-RA[k])-(LB[k]-RB[k]); dS=cb[mb][k]['gap']-e['gap']; dH=dS-df
            dF=((LA[-1]-RA[-1])-(LA[k]-RA[k]))-((LB[-1]-RB[-1])-(LB[k]-RB[k]))
            s+=' %+6.2f %+6.2f %+7.2f | %+7.2f %+7.2f | %+7.2f | %+7.2f'%(1e3*(LA[k]-LB[k]),1e3*(RA[k]-RB[k]),1e3*df,1e3*dS,1e3*dH,1e3*dF,1e3*(dH-dF))
        print(s)
    ins=[k for k in ks if da[k].get('in')==0]
    print('main call: depths traced %d, IN=0 at %d depths; first %s; runs: %s'%(len(ks),len(ins),ins[:1],ins[:40]))

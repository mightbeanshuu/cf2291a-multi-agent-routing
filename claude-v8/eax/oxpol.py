# one-point OX children at several split points, each polished by ILS descent (TL tiny) -> exact score
import subprocess,sys,re,os
from sc import sc
R="/Users/mac/Desktop/codeforces-2291A-multi-agent-routing"; D=R+"/claude-v8/eax"
inst,a,b=sys.argv[1],sys.argv[2],sys.argv[3]; tl=sys.argv[4] if len(sys.argv)>4 else "0.01"
d=D+"/par/"+inst.replace("/","_")
A=open(d+"/"+a).read().split(); B=open(d+"/"+b).read().split(); n=len(A)
tmp="/private/tmp/claude-501/s/186097679983/scratchpad/oxp"; os.makedirs(tmp,exist_ok=True)
print(inst,a,sc(inst,d+"/"+a),b,sc(inst,d+"/"+b))
out=[]
for i in range(25,n,25):
    s=set(A[:i]); ch=A[:i]+[x for x in B if x not in s]
    open(tmp+"/c.txt","w").write(" ".join(ch)+"\n")
    raw=sc(inst,tmp+"/c.txt")
    r=subprocess.run([D+"/ils",tl,"1",tmp+"/c.txt"],stdin=open(R+"/benchmarks/"+inst+".in"),capture_output=True,text=True)
    open(tmp+"/p.txt","w").write(r.stdout); pol=sc(inst,tmp+"/p.txt")
    out.append(f"{i}:{raw:.3f}->{pol:.3f}")
print(" ".join(out))

import glob, subprocess, os, re
SC='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer'
insts=['f01','f02','f04','f05','f08','f11','f12','f14','f18','f21','f25','mt01','mt03','mt15']
def score(i,f):
    r=subprocess.run([SC,'inst/%s.in'%i,f],capture_output=True,text=True).stdout
    m=re.search(r'points: ([\d.]+)',r); return float(m.group(1)) if m and 'valid: yes' in r else None
print("| inst | n | judge-emu | clean 1.85 | best found | source | vs judge-emu | vs 1.85 |")
print("|---|---|---|---|---|---|---|---|")
gs=[];g2=[]
for i in insts:
    j=score(i,'champ/%s_j.out'%i); c=score(i,'champ/%s_c1.85.out'%i) if os.path.exists('champ/%s_c1.85.out'%i) else score(i,'champ/%s_1.85.out'%i)
    best=(0,None)
    for f in glob.glob('champ/%s_*.out'%i)+glob.glob('pert/%s_*.out'%i)+glob.glob('bigout/%s_*.out'%i)+glob.glob('out/%s_*.out'%i):
        s=score(i,f)
        if s and s>best[0]: best=(s,f)
    n=open('inst/%s.in'%i).read(20).split()[0]
    gs.append(100*(best[0]/j-1)); g2.append(100*(best[0]/c-1))
    print("| %s | %s | %.4f | %.4f | %.4f | %s | %+.3f %% | %+.3f %% |"%(i,n,j,c,best[0],best[1],gs[-1],g2[-1]))
print("mean gain vs judge-emu %+.3f %%, vs clean 1.85 %+.3f %%"%(sum(gs)/len(gs),sum(g2)/len(g2)))

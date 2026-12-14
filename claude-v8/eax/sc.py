import subprocess,sys,re,os,glob
R="/Users/mac/Desktop/codeforces-2291A-multi-agent-routing"
def sc(inst,o):
    s=subprocess.run([R+"/bin/local_scorer",R+"/benchmarks/"+inst+".in",o],capture_output=True,text=True).stdout
    m=re.search(r"points: ([\d.]+)",s); return float(m.group(1)) if m else 0.0
if __name__=="__main__":
    for inst in open("insts.txt").read().split():
        d="par/"+inst.replace("/","_")
        fs=sorted(glob.glob(d+"/*.out")); res=[(sc(inst,f),os.path.basename(f)) for f in fs]
        links=[]
        for f in fs:
            a=open(f).read().split(); links.append(set(zip(a,a[1:])))
        best=max(res)
        bi=[i for i,r in enumerate(res) if r==best][0]
        ov=[len(links[bi]&l)/len(l) if l else 0 for l in links]
        allc=set.intersection(*links); uni=set.union(*links)
        print(inst, " ".join(f"{n[:-4]}:{s:.3f}/{o:.2f}" for (s,n),o in zip(res,ov)), f"| common={len(allc)} union={len(uni)}")

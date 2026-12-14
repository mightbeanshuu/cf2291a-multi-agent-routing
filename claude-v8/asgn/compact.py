import re
def compact(src):
    L=src.split('\n');out=[];defd=set();inc=set();i=0;depth=0
    while i<len(L):
        x=L[i]
        m=re.match(r'#ifndef (\w+)$',x)
        if m and depth==0:
            j=i+1;body=[]
            while not L[j].startswith('#endif'):body.append(L[j]);j+=1
            if all(b.startswith('#define ') for b in body):
                if m.group(1) not in defd:
                    for b in body:
                        n=b.split()[1]
                        if n not in defd: out.append(b);defd.add(n)
                i=j+1;continue
        if x.startswith('#if'):depth+=1
        if x.startswith('#endif'):depth-=1
        if depth==0 and x.startswith('#define '):
            n=x.split()[1]
            if n in defd or n.startswith('CB') or n=='FBSEC0':i+=1;continue
            defd.add(n)
        if depth==0 and x.startswith('#include'):
            if x in inc:i+=1;continue
            inc.add(x)
        out.append(x);i+=1
    return '\n'.join(out)

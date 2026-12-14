# minify.py SRC OUT "first-line comment": strip // comment lines (except line 1), merge single-define #ifndef blocks, join non-preprocessor lines
import re,sys
src=open(sys.argv[1]).read().split('\n');out=['// '+sys.argv[3]];defined=set();i=1
while i<len(src):
    L=src[i]
    if L.startswith('//'): i+=1;continue
    m=re.match(r'#ifndef (\w+)$',L)
    if m:
        j=i+1;blk=[]
        while src[j]!='#endif': blk.append(src[j]);j+=1
        if all(b.startswith('#define ') for b in blk):
            for b in blk:
                nm=b.split()[1]
                if nm not in defined: defined.add(nm);out.append(b)
            i=j+1;continue
    m=re.match(r'#define (\w+)[ (]',L)
    if m: defined.add(m.group(1))
    out.append(L);i+=1
ls=out;o=[ls[0]]
for L in ls[1:]:
    pv=o[-1]
    if L.startswith('#') or pv.startswith('#') or pv.startswith('//') or not L.strip(): o.append(L);continue
    sep='' if (pv[-1:] in ';{}),' or L[:1] in '{}();,') else ' '
    o[-1]=pv+sep+L
s='\n'.join(o)+'\n'
if len(sys.argv)>4:
    a=s.index('cerr<<"{\\"valid\\":"');b=s.index('}\\n";',a)+5
    s=s[:a]+'cerr<<"{\\"valid\\":"<<(valid?"true":"false")<<",\\"score\\":"<<score(bestE)<<",\\"seconds\\":"<<elapsed()<<"}\\n";'+s[b:]
open(sys.argv[2],'w').write(s);print(len(s.encode()))

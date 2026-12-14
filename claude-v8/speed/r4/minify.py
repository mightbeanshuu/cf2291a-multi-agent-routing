import re,sys
def minify(src, keep_first=True):
    lines=src.split('\n');out=[];buf=''
    first=lines[0] if keep_first else None
    body=lines[1:] if keep_first else lines
    def flush():
        nonlocal buf
        if buf: out.append(buf); buf=''
    tokre=re.compile(r'''("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[A-Za-z_0-9.]+|\s+|.)''',re.S)
    def isw(c): return c.isalnum() or c in '_.'
    for ln in body:
        s=ln.strip()
        if not s: continue
        if s.startswith('#'):
            flush(); out.append(s); continue
        if s.startswith('//'): continue
        # append tokens
        text=buf+(' ' if buf else '')+s
        toks=tokre.findall(text);res=''
        for t in toks:
            if t.isspace():
                res+=' ';continue
            if res.endswith(' '):
                prev=res[-2] if len(res)>=2 else ''
                if not (prev and isw(prev) and isw(t[0])) and not (prev+t[0] in ('++','--','+-','-+','&&','||','<<','>>','//','/*')) and not(prev in '+-' and t[0] in '+-'):
                    res=res[:-1]
            res+=t
        buf=res
    flush()
    return ((first+'\n') if keep_first else '')+'\n'.join(out)+'\n'
if __name__=='__main__':
    s=open(sys.argv[1]).read();m=minify(s);open(sys.argv[2],'w').write(m);print(len(s),'->',len(m))

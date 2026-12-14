from pathlib import Path
import re,hashlib
ROOT=Path(__file__).resolve().parents[2];D=Path(__file__).resolve().parent
# Reuse the reviewed packaging process with a separate source/output name.
s=(D/'pack_candidate.py').read_text()
s=s.replace("fb-dag.h", "fb-iterative.h")
s=s.replace(".replace('static double fbAuction=0;static bool fbDag=false;', 'static double fbAuction=1.5;static bool fbDag=true;')", ".replace('static int fbAuctionIterations=1;', 'static int fbAuctionIterations=4;').replace('static bool fbDag=false;', 'static bool fbDag=true;')")
s=s.replace("(ROOT/'solver-c920.cpp').write_text(src)", """src=src.replace('double Gest=.92*100*(n-1);', 'fbAuction=spIid?1.0:0.0;double Gest=.92*100*(n-1);')
src=src.replace('if(rd>0){fbHG=', 'if(rd>0){fbAuction=1.0;fbHG=')
(ROOT/'solver-c920b.cpp').write_text(src)""")
s=s.replace('v14-c920: v13f plus precedence-aware lookahead and layer-shared connection prices.', 'v14-c920b: precedence-aware lookahead and iterative connection prices in a beam portfolio.')
exec(compile(s,str(D/'pack_candidate.py'),'exec'),{'__file__':str(D/'pack_candidate.py')})

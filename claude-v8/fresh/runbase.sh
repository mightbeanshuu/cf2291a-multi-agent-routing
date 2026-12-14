#!/bin/zsh
# usage: runbase.sh listfile outdir  (runs baseline at 1.85s, 2 at a time)
B=/private/tmp/claude-501/s/186097679983/scratchpad/pf9/base
mkdir -p $2
cat $1 | xargs -P 2 -I{} zsh -c 'f={}; b=$(basename $(dirname $f))_$(basename $f .in); ROUTE_SECONDS=1.85 '$B' < $f > '$2'/$b.out'

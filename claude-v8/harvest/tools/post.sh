# post.sh N SID SCORE "tokens" : record, append SUBMISSIONS row, build h(N+1), wait for rate-limit
S=/private/tmp/claude-501/s/186097679983/scratchpad; R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
OUT=$(zsh $S/rc.sh h$1 $2 "$4"); echo "$OUT"
NEW=$(echo "$OUT" | grep '^NEW:' | sed 's/^NEW: //')
if [ "$NEW" = "none" ]; then X=""; else X=" ($(echo $NEW | sed 's/->[0-9.]*//g; s/ [0-9.]*\( \|$\)/ /g') new best)"; X=" ($NEW new best)"; fi
echo "| $2 | $3 | h$1 exploration$X |" >> $R/SUBMISSIONS.md
cd $R/claude-v8/harvest && zsh nxt.sh $(( $1 + 1 )) 2>&1 | tail -1
until python3 $S/rl.py | grep -q 'wait 0'; do sleep 10; done; echo ready

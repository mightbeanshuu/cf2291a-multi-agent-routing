# rec2.sh N SID SCORE "tokens" BUILD : record + append row; build hBUILD if given (no waiting)
S=/private/tmp/claude-501/s/186097679983/scratchpad; R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
OUT=$(zsh $S/rc.sh h$1 $2 "$4"); echo "$OUT"
NEW=$(echo "$OUT" | grep '^NEW:' | sed 's/^NEW: //')
if [ "$NEW" = "none" ]; then X=""; else X=" ($NEW new best)"; fi
SC=$3; [ "$SC" = auto ] && SC=$(echo "$OUT" | head -1 | awk "{print \$3}"); echo "| $2 | $SC | h$1 exploration$X |" >> $R/SUBMISSIONS.md
[ -n "$5" ] && cd $R/claude-v8/harvest && zsh nxt.sh $5 2>&1 | tail -1
python3 $S/rl.py

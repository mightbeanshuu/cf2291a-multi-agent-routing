#!/bin/bash
# fixed-work run: deterministic. usage runf.sh BIN TAG tests...
export B_WFIX=${B_WFIX:-3000} B_SAIT=${B_SAIT:-1000000} B_WLIT=${B_WLIT:-1000} ROUTE_CLOCK=0.001
exec /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/blind/run.sh "$@"

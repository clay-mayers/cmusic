#!/bin/sh
# Checks that programs in a pipe agree on where the header ends and the
# samples start. Run by check.sh.

cd "$(dirname "$0")/scores" || exit 1
TOP=$(cd ../.. && pwd)
T=$1
PATH=$TOP/frm:$TOP/misc:$TOP/gen:$TOP/cmusic:$PATH; export PATH
CPATH=$TOP/include; export CPATH

ok() { if [ "$2" = "$3" ]; then echo "ok    header: $1"; else echo "FAIL  header: $1: got '$2', expected '$3'"; fi; }
near() { awk -v n="$1" -v a="$2" -v b="$3" 'BEGIN { d = a - b; if (a != "" && d < 0.0001 && d > -0.0001) print "ok    header: " n; else print "FAIL  header: " n ": got \"" a "\", expected " b }'; }
second() { awk '{print $2}'; }
size() { wc -c < "$1" | tr -d ' '; }

cmusic -q toot.sc > "$T/h.raw" 2> /dev/null
[ -s "$T/h.raw" ] || { echo "FAIL  header: cmusic made no output"; exit 1; }
ok "comes first" "$(head -c 4 "$T/h.raw")" HEAD
near "cmusic into peak" "$(peak < "$T/h.raw" | second)" 0.186810
stripheader < "$T/h.raw" > "$T/h.bare"
near "stripheader into peak" "$(peak < "$T/h.bare" | second)" 0.186810
ok "whole samples left" "$(( $(size "$T/h.bare") % 4 ))" 0
gain 1 < "$T/h.raw" > "$T/h.gain"
ok "passed on unchanged" "$(cmp "$T/h.raw" "$T/h.gain" && echo same)" same
gain 1 < "$T/h.bare" > "$T/h.gain"
ok "none added" "$(cmp "$T/h.bare" "$T/h.gain" && echo same)" same
ok "readheader" "$(readheader < "$T/h.raw" | awk '$1 == "FORMAT" {print $2}')" FLOATSAM
if [ -x /bin/csh ]; then
	chan 2 "gain 1" < "$T/h.raw" > "$T/h.chan"
	ok "chan" "$(cmp "$T/h.raw" "$T/h.chan" && echo same)" same
	para 2 "gain .5" < "$T/h.raw" > "$T/h.para"
	ok "para" "$(cmp "$T/h.raw" "$T/h.para" && echo same)" same
fi

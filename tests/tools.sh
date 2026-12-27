#!/bin/sh
# Runs the signal tools listed in tests/tools.txt and compares what they
# write with output from a 32-bit build (tests/ref32/tools, made on 32-bit
# x86 Linux from the original sources). Also checks results that the original
# programs got wrong or crashed on. Run by check.sh, after "make".

cd "$(dirname "$0")/.." || exit 1
TOP=$PWD
DIR=$TOP/tests/ref32/tools
T=$(mktemp -d "${TMPDIR:-/tmp}/cmusic-tools.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT
for d in filter fir frm gen lpc lprev misc noise pvoc show sig srconv zdelay; do
	PATH=$TOP/$d:$PATH
done
export PATH

while IFS='|' read -r name cmd; do
	cmd=$(printf %s "$cmd" | sed "s|DIR|$DIR|g;s|IN\$|$DIR/in.raw|")
	sh -c "$cmd" > "$T/$name" 2> "$T/err" < /dev/null
	if msg=$(python3 tests/compare.py "$DIR/$name.raw.gz" "$T/$name" 2>&1); then
		echo "ok    tool $name: $msg"
	else
		echo "FAIL  tool $name: $msg"
	fi
done < tests/tools.txt

is() {	# label, expected, got
	if [ "$2" = "$3" ]; then echo "ok    tool $1"; else echo "FAIL  tool $1: got '$3', expected '$2'"; fi
}
count() {	# number of samples on stdin, header not counted
	stripheader | wc -c | awk '{ print $1 / 4 }'
}
is "wave, expressions in flags" 100 "$(wave -d.004+.006 -R10000 | count)"
is "fastfir response" 1024 "$(fastfir -f.1 -n51 "$T/f.flt" 2> /dev/null | count)"
is "srconv" 2048 "$(srconv 2 3 "$DIR/fir.flt" < "$DIR/in.raw" | count)"
is "quad" 50 "$(printf '0 1\n1 1\n2 -1\n-1 -2\n' > "$T/p"; quad -L50 -1 "$T/p" | count)"
is "gen0" 50 "$(gen0 -L50 2 < "$DIR/in.raw" | count)"
is "click" "50 0.900000 51 0.900000" "$(printf '0\n%.0s' $(seq 50) > "$T/c"; printf '.9\n0\n0\n' >> "$T/c"; atob < "$T/c" | click .3 | tr '\n' ' ' | sed 's/ $//')"

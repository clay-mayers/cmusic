#!/bin/sh
# Renders tests/scores with the cmusic just built, and again with a copy built
# with memory checks, and compares both with output from a 32-bit build
# (tests/ref32, made on 32-bit x86 Linux from the original sources).
# Run "make" first. Needs python3.

cd "$(dirname "$0")/.." || exit 1
TOP=$PWD
[ -x cmusic/cmusic ] && [ -x gen/gen5 ] || { echo "run make first"; exit 1; }
T=$(mktemp -d "${TMPDIR:-/tmp}/cmusic-check.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT

# cmusic runs gen1, gen5... as programs, and scores include <carl/cmusic.h>
PATH=$TOP/gen:$PATH; export PATH
CPATH=$TOP/include; export CPATH
ASAN_OPTIONS=detect_leaks=0; export ASAN_OPTIONS
UBSAN_OPTIONS=halt_on_error=1; export UBSAN_OPTIONS

mkdir "$T/cmusic"
cp cmusic/*.[ch] cmusic/Makefile "$T/cmusic"
ln -s "$TOP/include" "$TOP/lib" "$T"
STD="-std=c89 -Wno-incompatible-function-pointer-types -Wno-return-mismatch"
[ "$(uname)" = Darwin ] || STD="-std=gnu89 -fcommon"
if ! make -C "$T/cmusic" -j4 cmusic CFLAGS="-g -O1 -w $STD -Wno-error=int-conversion -Wno-implicit-function-declaration -Wno-return-type -Wno-implicit-int -fsanitize=address,undefined -Dbicsf -I../include" > "$T/build.log" 2>&1
then
	tail -20 "$T/build.log"; echo "FAIL  memory-checked build"; exit 1
fi

render() {	# name, label, program
	out=$T/$1.$2
	if ! (cd tests/scores && "$3" "$1.sc") > "$out" 2> "$out.err"; then
		echo "FAIL  $1 ($2): cmusic failed"
		grep -aE 'runtime error|SUMMARY|rror' "$out.err" | head -5
	elif msg=$(python3 tests/compare.py "tests/ref32/$1.raw.gz" "$out" 2>&1); then
		echo "ok    $1 ($2): $msg"
	else
		echo "FAIL  $1 ($2): $msg"
	fi
}

for s in tests/scores/*.sc; do
	n=$(basename "$s" .sc)
	render "$n" normal "$TOP/cmusic/cmusic" > "$T/$n.1.res" &
	render "$n" memcheck "$T/cmusic/cmusic" > "$T/$n.2.res" &
done
wait
cat "$T"/*.res

if cc -w $STD -Wno-implicit-function-declaration -Ibicsf/include -Iinclude tests/sfheader.c lib/libbicsf.a lib/libcarl.a -lm -o "$T/sfheader" &&
	TZ=UTC0 "$T/sfheader" < tests/ref32/maxamp.sfh > "$T/sf.txt" &&
	grep -q 'channel 1: maxamp: 5.000000e-01 loc: 388' "$T/sf.txt" &&
	grep -q 'Dec 27 20:03:47 2026' "$T/sf.txt"
then echo "ok    sound file header written by a 32-bit build"
else echo "FAIL  sound file header written by a 32-bit build"
fi | tee "$T/sf.res"

sh tests/header.sh "$T" | tee "$T/header.res"
sh tests/tools.sh | tee "$T/tools.res"
sh tests/players.sh | tee "$T/players.res"

if grep -q '^FAIL' "$T"/*.res; then echo "check FAILED"; exit 1; fi
echo "check passed"

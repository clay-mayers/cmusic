#!/bin/sh
# Compiles some of the example Players in dgl/Player/d with the Player command
# just built, runs them, and compares the notes they print with those from a
# 32-bit build (tests/ref32/players, made on 32-bit x86 Linux with the
# original library). Also checks a few dgl/misc tools. Run by check.sh.

cd "$(dirname "$0")/.." || exit 1
TOP=$PWD
D=$TOP/dgl/Player/d
T=$(mktemp -d "${TMPDIR:-/tmp}/cmusic-players.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT
PATH=$TOP/dgl/Player/a:$TOP/dgl/Player/b:$TOP/dgl/misc:$TOP/bin:$TOP/gen:$TOP/sig:$PATH
export PATH
CPATH=$TOP/include; export CPATH

one() {	# name, then arguments for the Player
	n=$1; shift
	mkdir "$T/$n"; cd "$T/$n" || return
	in=/dev/null
	case $n in p12) in=$D/notes;; p26) in=$D/score;; esac
	cp "$D/$n.P" .
	if ! Player "$n.P" -o x -L"$TOP/lib" > log 2>&1; then
		echo "FAIL  Player $n: did not compile"; tail -5 log; return
	fi
	if [ $n = v39 ]; then
		./x 0 0 1; ./x 1 1 0; ./x 0 2 1; ./x 0 0 -1; ./x 0 2 -1
	else
		./x "$@" < $in
	fi > out 2> err
	if cmp -s out "$TOP/tests/ref32/players/$n.txt"
	then echo "ok    Player $n"
	else echo "FAIL  Player $n: output differs"; diff out "$TOP/tests/ref32/players/$n.txt" | head -5
	fi
}
for n in p02 p07 p09 p12 p20 p26 v01 v10 v39 v42; do
	one $n > "$T/$n.res" &
done
one v20 1 30 > "$T/v20.res" &
wait
cat "$T"/*.res

is() {	# label, expected, got
	if [ "$2" = "$3" ]; then echo "ok    tool $1"; else echo "FAIL  tool $1: got '$3', expected '$2'"; fi
}
is "xform, looking back in a long input" "0.300000" "$(awk 'BEGIN { for (i = 0; i < 20000; i++) print i % 2 ? ".1" : ".2" }' | xform -if -of 'x+x1' | tail -1 | tr -d ' \t')"
is "yadc" "1024 0xff" "$(printf '2@10\n%%x 255\n' | yadc | tr '\n' ' ' | sed 's/ $//')"
is "sched" "ann 3 hours out of 3" "$(printf 'ann\nmon 9 12 14 17\ntue 8 10\n' | sched mon 9 12 | tr -s '\t' ' ')"

# one note at a time must give the same as a list of notes
mkdir "$T/pitch"; cd "$T/pitch" || exit 1
cat > t.P <<'P'
Player t(0, 1)
{
	printf("%.3f %.3f\n", Pitch("a4"), Pitches("a4"));
	printf("%.3f %.3f\n", Pitch("cs3"), Pitches("cs3"));
	printf("%.0f %.0f\n", Key("a4"), Keys("a4"));
	printf("%.0f %.0f\n", Key("bf5"), Keys("bf5"));
	printf("%.0f %.0f\n", Octave("a4"), Octave("a6"));
	printf("%.0f %.0f %.0f\n", Pitch("r"), Key("r"), Octave("r"));
	printf("%.0f\n", Octave("a"));
	Silent(Self);
	Wait_until(HUGE);
}
P
Player t.P -o x -L"$TOP/lib" > log 2>&1 || tail -5 log
is "Pitch, Key and Octave" "440.000 440.000/138.591 138.591/57 57/70 70/0 2/1 1 1/-1/" "$(./x < /dev/null 2> /dev/null | tr '\n' '/')"

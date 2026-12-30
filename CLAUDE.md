# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

This is the classic CARL computer music system: the `cmusic` synthesis program, and many small signal tools meant to be joined with pipes. It is 1980s K&R C, being made to work on 64-bit macOS and Linux.

## Build

The code must build on both macOS and Linux. Both need `gfortran`, `show` and `sndpath` need curses, and `todac` needs PortAudio.

- **Linux:** the compiler normally finds a PortAudio development package from the distribution by itself, so there is nothing to set.
- **macOS with Homebrew:** Homebrew on Apple silicon installs in `/opt/homebrew`, where the compiler doesn't look. Set this before running `make`:

  ```bash
  export CPPFLAGS="-I$(brew --prefix)/include" LDFLAGS="-L$(brew --prefix)/lib"
  ```

`CPPFLAGS` and `LDFLAGS` work the same way on either system for a PortAudio installed somewhere else. The commands are the same on both:

```bash
make                            # build everything, copy programs to bin/
make just_progs PROGS=cmusic    # build one top-level directory
make clean
```

- **Build from the top level.** The top-level `Makefile` passes `MFLAGS`, whose `CFLAGS` replaces the one in every directory's Makefile and selects C89. Running plain `make` inside most directories fails on implicit `int`. A `-D` that a directory's Makefile relies on must also be in `DEFS` in the top-level `Makefile`.
- **Edits under `lib/` are not picked up by `make`.** `lib/libcarl.a` has no prerequisites, and programs don't depend on it. Run `make clean && make`, or for one program: `rm lib/libcarl.a cmusic/cmusic && make`.
- `WARN` in the top-level `Makefile` silences K&R style warnings but keeps those that find 32/64-bit bugs. Don't add `-w`.
- The `Makefile.m4` files are left over from the original build and aren't used.
- Flags that differ between the systems are chosen with `uname` in the top-level `Makefile`: `-std=c89` for clang on macOS, `-std=gnu89 -fcommon` for gcc on Linux.
- Put no paths specific to one machine or system, such as Homebrew's, in Makefiles. `fortran.mk` asks `gfortran` where its library is.

## Tests

Run `make` first. Needs `python3`. The tests use the programs in the source directories, not the copies in `bin/`.

```bash
make check             # everything
sh tests/tools.sh      # signal tools only
sh tests/players.sh    # Player and dgl/misc only
```

To render and compare one score:

```bash
cd tests/scores
PATH=$PWD/../../gen:$PATH CPATH=$PWD/../../include ../../cmusic/cmusic -q toot.sc > /tmp/toot.raw
python3 ../compare.py ../ref32/toot.raw.gz /tmp/toot.raw
```

`tests/ref32` holds output from the original sources built for 32-bit x86 Linux. It is the definition of correct behaviour, so don't regenerate it from the current build. `make check` renders each score twice, the second time with a copy of cmusic built with address and undefined-behaviour checks. To add a tool test, add a `name|command` line to `tests/tools.txt` and its reference output to `tests/ref32/tools`.

## Architecture

**Samples between programs.** Tools read and write raw 32-bit floats ("floatsams") on stdin and stdout, with an optional text header (`HEAD` … `TAIL`) in front. `lib/libprocom` implements this. `getfloat()`/`putfloat()` read the header on first use and copy it from stdin to stdout. Header and samples must go through the same path (`bufio.c`); mixing in direct reads or writes on the same stream breaks it. Programs that don't understand the header, `todac` among them, need `stripheader` before them: `cmusic x.sc | stripheader | todac`.

**cmusic** (`cmusic/`):
- `cmusic.c` runs the score through `cpp -traditional`, then dispatches each statement to an `mm.*.c` file (`mm.ins.c` for `ins`, `mm.play.c` for `note`, and so on). The macros scores use are in `include/carl/cmusic.h`. On macOS it prefers Homebrew gcc's `cpp`, because Apple's adds spaces that break macros; `CMUSIC_CPP` overrides the choice.
- A statement with a later action time than the current one calls `synthesize()` (`mm.synth.c`) to produce sound up to that time.
- `gen` statements run separate programs from `gen/` with `popen()` and read floats back, so those must be on `PATH`. Scores need `include/` on the `cpp` path (`CPATH`).
- Unit generators are `ug.*.c`. A new one needs its function declared and described in the table in `ug.globs.h`, and its object added to `UGS` in the Makefile. The macros they use (`UGHEAD`, `VAL`, `LOC`, `INC`) are in `ug.defs.h`.
- Note parameters and unit generator state are `union slot` (`m.structs.h`), not `float`, because generators also keep pointers and longs in them.

**Player** (`dgl/Player/`) is a language for writing scores as concurrent C routines:
- `a/` is the `Player` command. It runs `Playery` (`b/`, a yacc translator from `.P` to C), then the C compiler, and links with `libPlayer` (`c/`, the runtime and scheduler). Example programs are in `d/`.
- `ic/` and `id/` are the interactive MIDI version and are not built.
- Edit `c/Player.h`, not `include/carl/Player.h`: the build copies the first over the second.
- `b/y.tab.c` is generated from `Player.y`, but is committed.

**Sound files** (`bicsf/`) has its own `include/`, and several headers there differ from the ones with the same names in `include/carl/`. Sound file headers use fixed-size fields so files written by 32-bit builds can still be read.

## Conventions

- Keep 64-bit fixes separate from modernizing the C, which will be done in its own set of commits. Until then, leave K&R definitions and implicit `int` alone unless they cause a bug.
- Watch for calls to functions with no declaration that return a pointer, `long` or `double`. The result is silently cut to an `int`, and the warning for it is off.

## Known issues

- `srconv`'s default filter path doesn't work; pass a filter file.
- `envanal` can stop with "ran out of pass1 seg storage" on very noisy input; use `-n`.
- Linux only: `typein` (`rusty/`) doesn't build, because `struct sgttyb` isn't defined there. A top-level `make` stops at the first directory that fails, so directories after `rusty` in `PROGS` aren't built; run `make just_progs PROGS="..."` with the ones you need.
- `chan` and `para` run their commands with `/bin/csh`, which macOS has but many Linux systems don't.

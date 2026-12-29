# Source rules

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

The rules are those of the [Hard Hitter Tennis project](https://github.com/lemiur/hard-hitter-tennis-decomp/blob/main/AGENTS.md). The most important ones, and what is different here:

- **What counts:** every instruction and every address is the original's (`python tools/compare.py`), and `build/bin/rules` has no [match] finding. A function that differs, or that matches only with a guess, doesn't stand in `src/`:
  its best version goes to `notes/open/NAME.c`, with what differs, why it stays open and what was tried.
- **Commands:** `python tools/show.py NAME` shows the original, `build/bin/match NAME` compares one function, `build/bin/rules [FILE.c]` checks the source, `python tools/records.py FILE.c` compares the recorded variables and blocks. Before a change counts, `python tools/compare.py` and
  `build/bin/rules` must end with exit code 0, and no function that matched may be lost. If header lines moved, run `python tools/inlines.py` behind `compare.py`.
- **Two releases:** [the American one](https://github.com/lemiur/xgiii-usa-decomp) has the same code in 1,856 of the 1,946 functions (`config/releases.csv`). Such a function has the same source here, and a better one found for one release holds for both. Line numbers and addresses differ.
  A comment stands here only if it is true for this release: 50 pictures a second, 256 or 512 lines, one font for each text, the console's language.
- **XGRA,** a later game of the studio with some of the same libraries, can help, if you have it: `python tools/xgra.py NAME` prints its version. It is one to two years younger, so many functions of the same name differ.
- **Asserts:** those of XGRA's prototype left nothing here, no text and no test. Write nothing in their place. `printf` is a real function; write the calls that the code has (`python tools/texts.py NAME` shows the texts).
- **Names** are the recorded ones, odd spellings included. A local that the compiler did without isn't recorded: take XGRA's name (`config/relatives_locals.csv`), else a plain name in the same style that says `// our name`. An inlined function has no name in the debug
  info: it is XGRA's, or ours and says so.
- **Constants:** look for a recorded enum first; `include/types.h` has hundreds. `include/names.h` has names of the original's, from the asserts of XGRA's prototype, and names of ours. A name of ours needs proof of its meaning and several places that use it. A number without proof
  stays a number. Values of Sony's libraries have Sony's names and stand in `include/library.h`. Write flags as `A | B`. A replacement can change the code where the type changes.
- **Generated files:** `include/types.h`, `functions.h`, `globals.h` and most lists in `config/`. Change `tools/extract.py`, not the files. `config/inlines.csv` comes from `tools/inlines.py`.
- **Nothing from the executable** stands in the project but the texts and tables that are part of its source.
- **Inline functions:** one that several files use stands once, in its header under `src/`. A change in a header can break functions in many files: run `compare.py` afterwards, not only `match NAME`.
- **Globals:** with `-fno-common` each one is defined in one file, without a value where the original has none.
- **The compiler** needs no workarounds. Compile only through `tools/build.py`, `tools/compare.py` or `match`. NOTES.md has the evidence.
- **Macros of our own** are in `include/library.h`, marked as ours, and used only where compiling confirms them. `MAX(a, b)` isn't `MAX(b, a)`. MINF and MAXF stand only where the records list `__a` and `__b`.
- **Dead code (R17):** at `-O2` the comparison doesn't prove a local that is never read, an empty `if`, or a statement without effect. They are left out, even where XGRA has them.
- **Accepted forms (R17)** stand only where the original's code shows them, and a comment never excuses one. `config/accepted.csv` lists each single place with its evidence: a value that nothing reads, an empty macro, and others that `tools/rules.c` explains under "accepted places".
  `rules` compiles most of them without the form, and the entry counts only while the function matches with it and has other instructions without it. NOTES.md, "Accepted forms", has the evidence for all. For a new place, show the original's instructions and what differs without
  the form, and put the function into `notes/open/` until it is accepted. A form whose contents nobody can know isn't accepted, though the function may match with a guess (FrontEndInit). Where a part of an accepted form is a guess, a comment says so.
- **`volatile` (R17):** a global or a member needs a `// volatile: <evidence>` note, which says what the code does. The tables are VOLATILE and VOLATILE_GLOBALS in `tools/extract.py`. A `volatile` local is never allowed.
- **Inline assembly (R18):** only where the original has instructions that C can't give, and only for the stretch that has them, through a macro of `include/library.h` or in an inline function of a header. The functions of VFXVU0.c and some of `xlibvu0.inl` are (nearly) nothing else.
  A function that was assembly as a whole though C could give it is listed in `config/original_asm.csv`.
- **Mistakes of the original** stay in the source, with a `// BUG:` comment where the code proves them.
- **Layout:** four spaces, the function's brace on its own line, other braces on the same line, always braced, at most 150 columns, and a banner with one or two lines that say what the function does. Functions stand in the order of their addresses, which is that of the original's
  lines. The original's layout is unknown.
- **C dialect:** gnu89, declarations at the top of a block. `long` is 64 bits, pointers and `int` are 32.
- **Tools:** new ones in C. `tools/` comes from the Hard Hitter, Go Go Golf and XGRA projects, so parts of it speak of those games, or of settings that aren't needed here.

# What is known about this release

XGIII - Extreme G Racing (Europe) (v1.02), PlayStation 2, SLES-50210, 2001-07-23. The files stand in `X:/Dev/` in its records; `XG3` is the game's own folder. "The American release" is SLUS-20302 of 2001-08-03, which has [a decompilation of its own](https://github.com/lemiur/xgiii-usa-decomp).

## State (2026-12-25)

| | functions | bytes |
|---|---|---|
| the studio's own code | 1,946 | 650,976 |
| the American source, untouched, matches | 1,849 | 568,972 (87.40%) |
| **match** | **1,935** | **639,468 (98.23%)** |
| open | 11 | 11,508 |

- The game's own code (`XG3`, `control`): 1,065 of 1,071 functions (396,976 of 402,300 bytes). The studio's libraries: 870 of 875 (242,492 of 248,676 bytes). 91 of the 97 files with functions are complete, constants included.
- zlib (29 functions, 13,052 bytes) is in `named/`, the programs of the vector units in `vu/`. Left out: everything without debug info of the game's compiler (Sony's libraries, the C library, the compiler's), and two files without functions or variables, whose names aren't recorded
  (their places are 0x13130C, probably TEAM.c, and 0x15C574). QTN.c has only data; its name is ours, as no record has it.
- `build.py --types`: 4,814 of 4,814 size and offset checks pass. `compare.py` ends with exit code 0. `rules`: no [match] finding, 83 advisories.

## The two releases

The debug infos were compared as a whole, and the code of each function with addresses left out: an instruction with an address counts as the same when the same function, variable or constant stands there. `config/releases.csv` has the result for each function.

| | Europe | USA | |
|---|---|---|---|
| source files with functions | 97 | 97 | the same, in the same order |
| functions | 1,946 | 1,948 | 2 only in the American one: FESetFont, FESetEnglishFont (FRONTEND.c). No prototype changed |
| bytes of code | 650,976 | 652,708 | |
| **the same code** | **1,856** | | 579,516 bytes |
| **other code** | **90** | | 71,460 bytes; 42 of them have the same length |
| types | | | sFontClass has 0x44 bytes (0x854 there), sLanguage 8 (12), sLanguageClass 0x14 (0x1C): they lack all about fonts with codes. The enumeration of the menus' special items has FE_SPECIAL_CONFIG_ICON_SQUARE at another place |
| variables | | | the same names. gFontVar has 68 bytes (2,132 there), gLanguageVar 20 (28) |

Five of the 90 differ only by an offset or a number in one of these types, so the American source matches there as it is.

The American release is 11 days younger. Some of the differences are its own later repairs, not changes for Europe; the table says which.

| What differs here | Functions |
|---|---|
| **PAL, a picture of 256 or 512 lines** instead of 240 or 480 (or 448): video modes, sizes, films from the PAL folder | GfxP2_Init, XVideoMode, MainInit, MainLoop, MainPlayWinnerMovie, PlayVideo, readMpeg, setImageTag, GameLevelInit, PauseMenuProcess, GameFlowDisplayPlayerState, GameFlowDisplayDemoStatus, FontRenderChar, FontRender (its two scissors), FrontEndMainInit (bPAL is true) |
| **Menus scaled by 1.066** in height, not by 0.89 | FrontEndInit, FrontEndPauseInit, FrontEndPauseResInit, FERender, FETaskRaceResultTop, FESetMovieSize (films at 1/2, not 1/2.09 and 1/2.1) |
| **The display in the race at other heights** | 17 functions of HUD.c |
| **50 pictures a second:** a step of 40 ms, not 33, when the time jumps; the effects' 1/50; the menu's text scrolls 1.2 times as far per picture; the stick counts as a new hit every 25 calls, not 30 | GameLoop, VfxInit, FrontEndProcess, InputGetAnalogue |
| **The system timer counts 15,625 lines a second,** not 15,750 | SysTimerInit, SysTimerHandler, SysTimerAdd, SysTimerGet, FMInit (its watchdog has 180, not 150) |
| **The console's language:** French, Spanish, German, Italian, else English. The American release always sets English | GameDataSetLanguageFromSCF |
| **No fonts with codes.** The American release can print a text in several fonts at once: a second string says for each character which one, and its functions have branches for Japanese. Here each text has one font | 8 functions of FONT.c, 6 of LANGUAGE.c, FEFontPrintItem, FEFontPrintItemNoColour, FETextDisplayLapTime, FEDisplayNumber, FEInitText, FECreateText, FERenderCupPosition, FETaskButtonConfig, FETaskNameInput, FECheatProcess, FEDisplayMemCardFilename |
| **A name that is too wide for its item loses its last letter** | FETaskNameDisplay, FETaskNameDisplayP1, FETaskNameDisplayP2 |
| **The drive is always set to CD.** The American release asks which kind of disc it is | MainInit, strFileOpen |
| **For one player** the cameras' places behind the bike are written again at the start of each level | CameraLvlInit |
| **Repairs that only the American release has:** the music stops before a replay and behind the menus; the buttons are forgotten before a replay; the volumes come from the settings and from a loaded game (here 230 and 205 at the start); the reverb and a script's channel follow the player's volume; looking back only during a race; the texture memory is reset and the volumes are set when the menus start; the screen is cleared before the video mode changes; a film waits for the end of the picture before and after it, and a button doesn't end it before it has begun; the picture's place on the screen is set with the video mode | GameModeProcess, FrontEndTerm, FrontEndInit, LoadSaveCopyGameSaveBufferToGameData, LoadSaveExtractConfigFromGameSaveBuffer, XGMusicInit, XGSfxInit, ScriptFnSfxReverbVol, XGMusicScriptMix, PlayerControl, MainLoop, PlayVideo, readMpeg, XVideoMode |
| **Only an offset in a structure or an enumeration's number** | FERenderSpecialState, FEProcessAnActivatedSpecial, FEShopInit, FEMemCardSystemInit, FETaskMemCard |

The names of the saved games begin with BESLES-50210 (BASLUS-20302 there), those of Re-Volt 2, whose saves this game looks for, with BESLES-50077 (BASLUS-20153): the first variables of LOADSAVE.c. The texts of the menus and messages come from the disc's files, not from the executable.

**The source needed no form that the American one doesn't have,** but for FrontEndInit, which is open.

## The comments

A comment of the American source stands here only where it is true for this release: those about the timer's lines, the pictures that pass while a file is awaited, the menus' scale, the fonts, the language, the volumes and the calls between two hits of the stick say what this code does.
Times in milliseconds are the same in both.

## The compiler

SN's GCC "2.9-ee-991111b/r4" (`cc1.exe`) with the assembler of Sony's 2.9-ee-991111, `-O2 -g -G8 -ffast-math -fno-common`: the American release's.

- **The debug info:** all 109 of the game's files (zlib's included) have the range of `int` with 44 octal digits, and as the name of the source file that of a temporary `.i` file. SN's 991111b writes both like that; the 94 files of the compiler's and the C library in the same executable have 24 digits and
  the names of their `.c` files, as Sony's releases write them.
- **The code:** 1,849 functions match with the American source as it is. The source, compiled in other ways (measured with 1,930 functions, five fewer than there are):

| compiler, flags | functions that match | bytes |
|---|---|---|
| **SN 2.9-991111b, -O2 -G8 -ffast-math** | **1,930** | **638,000** |
| Sony 2.9-991111, 991111a | 1,922 each | 627,760 |
| Sony 2.9-991111-01 | 1,798 | 489,012 |
| Sony 2.9-990721 | 1,351 | 184,496 |
| SN 2.95.3-136 / 2.95.2-273a / 2.95.3-114 | 628 / 507 / 507 | 38,312 / 30,008 / 30,008 |
| 2.96 | 291 | 7,972 |
| SN 2.9-991111b with -O1 / -O3 / -G0 | 308 / 1,712 / 1,608 | 6,384 / 511,276 / 323,532 |
| ... without -ffast-math | 1,828 | 507,656 |
| ... with the assembler of 990721 / 991111-01 / 991111a | 1,742 / 1,700 / 1,700 | 402,320 / 347,536 / 347,536 |

- **SN's 991111b, not Sony's 991111:** eight functions match only with SN's: DMAAdd, FontRender, FontRenderChar, SkeletonRenderEnv, XSprite, XSprite2, Trigger_LoadTypeCheck, VfxCameraRainRender.
- **-fno-common** changes no function. 156 of the 157 global variables without a value stand in .data and .sdata, among those with one.

## Accepted forms

These forms look odd, or are forbidden by the rules of AGENTS.md, because a match of optimised code doesn't prove them by itself. At the places listed here, and only there, the original's code or its debug info shows that something of the kind stood there. Every function named here matches
with the form, and stands in `src/`. "Without it" is how many of the function's instructions differ without the form, measured with this executable. The American release has the same forms at the same places; the code of these functions is the same in both, but for readMpeg and SysTimerHandler, where other lines differ.

| # | functions | form | without it | evidence in this executable |
|---|---|---|---|---|
| 1 | voBufCreate, voBufReset, voBufIncCount, voBufGetTag, voBufDecCount, videoDecMain | `volatile` for VoBuf.write and VoBuf.count | 5 of 18, 3 of 4, 23 of 32, 2 of 25, 2 of 8, 3 of 28 | videoDecMain waits in a loop that loads `count` each time (1A0DA8 to 1A0DC0); voBufDecCount loads it for the test and again for the `--` (1A1390, 1A139C) |
| 2 | vblankHandler, startDisplay | `volatile` for isCountVblank, vblankCount, oddeven, handler_error (DISP.c) | 27 of 115, 2 of 15 | handler_error is stored at 1A0090 and loaded by the next instruction; oddeven is loaded for each test (1A00CC, 1A0104, 1A0120, 1A0174). Without one of the four alone 2 to 22 differ |
| 3 | the 12 functions of VFXVU0.c; XVu0MulMatrix, XVu0Normalize, XVu0TransposeMatrix, XVu0ScaleVector, XVu0UnitMatrix (xlibvu0.inl), used by XRenderObject and SplitSetupCamera | assembly for vector unit 0 as (nearly) the whole body | C can't give it | the instructions stand on one line of the original for each function (146810 to 146D73; in XRenderObject 17EA8C to 17EAAF, 17FAE4 to 17FC0F) |
| 4 | XVu0CopyVector, XVu0CopyMatrix (xlibvu0.inl) | assembly in the original, though C could give it (`config/original_asm.csv`) | 40 and 99 of 1,988 in XRenderObject | four `lq` in a row, then four `sq`, always with the same registers and on one line (17EAD0 to 17EAEF, 17EB04 to 17EB23; the vector 17FC24 to 17FC4F) |
| 5 | setD3_CHCR, setD4_CHCR, voBufIncCount | DISABLE_INTERRUPTS() and ENABLE_INTERRUPTS() (library.h; the names are ours) | C can't give it | `di; sync.p; mfc0; nop` in a loop with a block and a recorded variable `stat` (1A13F8, 1A1468), and `ei` (1A1454, 1A14C4) |
| 6 | handler_endimage, vblankHandler, handler, SysTimerHandler, NowLoadingHandler | ExitHandler() (library.h, Sony's name), `sync.l; ei` | C can't give it | the two instructions at the end of each interrupt handler (1A0218, 1A00BC and 1A01D0, 19A004, 17C1C8, 1955A8) |
| 7 | 49 functions in 25 files; eight of them with MINF or MAXF | our macros MIN, MAX, ABS, MINF, MAXF (library.h) | 0 for the first three, which only stand for the same C | the repetition. MINF and MAXF, which are assembly, stand where the records list `__a` and `__b` |
| 8 | UAssert, UAssertText | `__asm__("break 1")` | 11 of 14 each | the instruction stands behind printf (132CA8, 132CE0), and C has no word for it. Nothing calls the two functions |
| 9 | ColX_PointersFixup | POINTER_FIXUP, a macro in COLX.c | 71 of 180 | the same three statements stand here eight times, each time on one line of the original (180 to 184, 189, 190, 195), without the block of an inline function, and each access goes through a pointer of another type than the member's. XGRA has a macro of this name in the same file |
| 10 | OC_InterObjectDetect, SfxPlay | an empty macro, LOST_MACRO (library.h; the name is ours), once in each | 12 of 141, 69 of 300 | OC_InterObjectDetect: six lines without code (2028 to 2034), and no instruction moves across them. SfxPlay: line 2154 has a record without code (178A20), and the constant 1 on both sides of it is loaded anew each time |
| 11 | *a value that nothing reads:* | | | |
| | SfxStopVoice | the local wPlayId | 20 of 25 | the member's address is worked out in front of the tests (179F58), which nothing else needs so early |
| | FEProcessEntryPointsOnceBuilt | the local racesLeft | 148 of 782 | from line 10336 on the address of gGameDataVar is in a second register, a copy of the first (118EA8), which the compiler makes only behind the end of a block, and there is no jump |
| | SfxBatchPreProcess | `wVol = wRightVolume * tempMasterVol / 255;` | 7 of 621 | one division is left, but two checks for a divisor of 0: line 1450 has a record of its own (177ED8) |
| | WorldRender | `pWorldShape = pWorld->pLayeredShapes;` | 235 of 9,450 | 1916A4 to 1916AC have a record for line 695, and only this one of five loops loads the array's address in front of it and again at its end (1916B8, 1916D0) |
| | VfxHandler_Particle | `pPart = pVfx->pParticles;` | 13 of 177 | the member is loaded in front of the loop (13763C) and again at its end (1378A0). The two functions beside it have the statement there |
| | VfxRenderLightList | a random number, twice | 54 of 766 (the first), 14 (the second), 70 (both) | the 1.0 that is subtracted from each random number is loaded behind a call whose result nothing uses (13E608, 13E7A8). What the number was for isn't known |
| | PlayerWepControl | `pTarget = ...` in front of the loop | 48 of 436 | lockedOnToHim is loaded there (12CA5C) and again at the loop's end (12CD64). **Which bike it was isn't certain:** pPlWep->target gives the same code |
| | WeaponAffectPods | `open = 1;` behind a first roll of the dice | 35 of 141, also with `open = 1;` and no question | nothing uses the first RandomGetRange (14EDFC), but `li s3,1` stands on its line (5288) |
| | AINodeDetect | `targetNodeFound = 1;` and `eNodeDetectType = NODE_DETECT_NONE;` in the players' half | 29 of 459 each, 73 without both | left over from the half for computer riders, of which this one is a copy; the lines of both agree (1930 and 1936, 2044 and 2050) |
| | setLoadImageTagsGeneral | `p += 4;` as the last statement | 109 of 175 | the same two statements stand together for each of the ten tags before it, and the last setDMAscTag has a call of its own where the compiler would jump to it. The function's relative in Dakar 2 and in XGRA's prototype, setLoadImageTagsYX, ends with the same two statements, and the prototype isn't optimised |
| | XGSfxTriggerStop | `handle2 = -1;` behind the second call | 6 of 46 | the debug info lists handle2, and a jump of its own follows the call (154598, 1545A0, line 2745) |
| | CameraDrawMode | `char buff[255];` | 3 of 3 | the debug info lists it, and the function has room for it on the stack and does nothing else (103ED0) |
| | FEPreProcessSpecials | the local cheat | 12 of 1,149 | the debug info lists it, and it is loaded, compared with 3 and raised by 1 without an effect (lines 6930 to 6932). **The two values that it gets at the end are a guess** |
| 12 | XGSfxPlay3D | an `if` without effect | 54 of 409; 9 to 17 without one of its three conditions, 14 with an empty body | line 780 compares three numbers with 0 (151ED0 to 151EF0), and nothing follows from it. **What it did is a guess,** after the case above it: one assignment is enough, and another one gives the same code |
| 13 | readMpeg | a flag that is never set: `while (isPaused \|\| (writerest > 4 && ...))` | 44 of 169 | the compiler doesn't work out `writerest > 4` ahead, which it does whenever each way leads to that test. WarJetz, another game whose player is Sony's too, records isPaused in the same loop |
| 14 | FEPreProcessSpecials | a jump into another case, `goto addOnTop` | 27 to 30 of 1,149 | the original jumps from two cases to the first copy of the statements of a third. With a copy in each case the compiler keeps the last one |
| 15 | CardInit | a `switch` with empty cases: `switch (sceMcInit())` with sceMcIniSucceed (0) and sceMcIniErrKernel (-101) | 5 of 10 | the original calls sceMcInit and returns behind it (16F1C4, 16F1CC, 16F1D0), where the compiler would jump to it. MemCardInit, the function's relative in Dakar 2 and in both releases of XGRA, has this switch, with a debug message in each of four cases, and the lines have room for it: the call is on line 102, the next function begins on 128. **Which cases there were can't be seen:** -101 alone and all four match, too; the plain call, 0 alone, or 0 and `default` don't |

`config/accepted.csv` has the places of 8 to 15. For 10 and most of 11 `rules` compiles each with and without the form: an entry counts only while the function matches with it and has other instructions without it. For the others, and for the locals of CameraDrawMode and
FEPreProcessSpecials, it only looks whether the words stand there. For 1 and 2 the declaration needs a `// volatile:` note.

## The open functions

The numbers are the instructions that differ from the original with the version in `notes/open/`, which says what was tried. The American release has the same code in all of them but FrontEndInit, and the same differences; a solution found for one release holds for both.

| function | differ | why it is open |
|---|---|---|
| FETaskVolumeBGM (FRONTEND.c) | 3 of 157 | it matches when gXGMusicVar.cdState is `volatile`, and so do all other functions that use it. But nothing shows that it was: no interrupt handler and no callback changes cdState, only functions of XGMUSIC.c do, all called from the game's loop |
| FECurrentCupMovie (FRONTEND.c) | 0 of 14 | it matches only with an `if` whose arms nobody can know, so they would be invented. Without it all 14 differ |
| FrontEndInit (FRONTEND.c) | 16 of 321 | only in this release: six addresses have other places on the stack. The original had an assignment there that left no code. `verticalScale = 0.89f;` in front of `verticalScale = 1.066f;` matches, but so does `demoTimer = 30000;` in front of `demoTimer = 0;`, and nothing shows which one it was |
| XGSfxTriggerPlay (XGSFX.c) | 1 of 455 | the two operands of one sum. With the right order ten other instructions get another register |
| ScriptSet (SCRIPT.c) | 14 of 189 | two registers change places. In all four functions of SCRIPT.c one variable must have had one more use that left no code |
| ScriptCopybackParameters (SCRIPT.c) | 31 of 213 | the same |
| ScriptEvalIntegerExpression (SCRIPT.c) | 75 of 420 | the same with three registers |
| ScriptEvalFloatExpression (SCRIPT.c) | 78 of 384 | the same with three registers |
| AICycleAntiBlocking (AI.c) | 28 of 240 | two registers change places |
| NowLoadingStart (NOWLOADING.c) | 41 of 340 | something without code stood at the corners of the picture, and behind it the compiler didn't know any more that a local is 0 |
| PlayerWepFreeAll (PLAYERWEP.c) | 58 of 144 | the original loads several values again that the compiler keeps in registers here |

## Mistakes of the original

`// BUG:` marks them in `src/` (`grep -rn "BUG:" src`). They are read from the code, not seen in the running game.
Both releases have all of them: the American one, though younger, repairs none.

- **AI.c:** two searches for a node that nothing calls don't get further than one step (AINodeLocate) or never end (AINodeLocateNextBranch).
- **CAMERA.c** starts a change of a value from the wrong place when another one is on its way (CameraAddLerp), gives up both the bike and the view when it gets both (CameraSetMode), and turns the shaking on where it should turn it off (CameraStopShakeyFollowSpline).
- **CHEAT.c** gives a cheat's message to the first player always, but its time to the one who typed it, and reads one entry behind a buffer.
- **COLX.c, OC.c, plane.h:** functions that find the closest point of a line and the place of a collision return something else than their names say (ColX_ClosestPointOnLine, ColX_SphereCollideWithPolyList, and ColX_RaySphereCollide2, which nothing calls); PlaneTransform is right only for planes through the origin.
- **CONSOLE.c** lets a long line run into the next one.
- **CONTROL.c** limits the speed of the front wheel twice and never that of the back wheel (UpdateVelocity).
- **CYCLE.c** takes most of the shield from a bike that only brushes along a wall, and nothing from one that hits it straight on (BikeWorldCollisionHandler).
- **FM.c** closes only one of its open files, makes its buffer too small and can take the end of a file from a sector that it hasn't read.
- **FRONTEND.c** has two texts of the settings the wrong way round, tests the wrong value when it looks for buttons without a function, takes the value in front of a list for the first place, lets a number behind the last language through and only looks at the film of the
  first item in the shop.
- **GAMEDATA.c, GAMEFLOW.c, GMTIMER.c:** the tracks and speed classes that a cheat unlocks are set back a few lines below; the bikes that are alive count as finished; a timer without room for it writes over the number of timers.
- **HUD.c** draws the weapons' pictures with a value that isn't set while a leech takes energy.
- **LOADSAVE.c** asks the first pad twice and never the second. **PAUSEM.c** has the wrong list in the championship's menu. **PLAYER.c** clears one player too many.
- **MEM.c, MEMFRAG.c, RES.c:** the memory manager loses up to 48 bytes and miscounts after a failed change of size, a pool's limit limits nothing, a block is freed through a wrong pointer, and a file that was closed is read again.
- **MPEG.c** waits in a loop for a value that it loads once (MpegFreeMovie).
- **PLAYERWEP.c, WEAPON.c, XGSFX.c** ask whether an array has an address instead of whether the display is on, six times.
- **REPLAY.c** saves a replay with a function that reads, and loads one with a limit ten times too high.
- **SCF.c** leaves its file open when there is no memory. **SYSTIMER.c** removes the timers in front of the one it was asked for.
- **SCRIPTFN.c** compares with the record of the next track and the time of the next lap, forbids the camera's shaking where it should allow it, and takes a kind of shaking that the table doesn't have.
- **SFX.c, XGSFX.c, XGMUSIC.c:** the surround mode mixes up the two voices of a sound, one voice is spared by the wrong number, a panning is always in the middle, and two fades get their length as the present time.
- **SPLIT.c** uses the depth range of the call before. **XCAMERA.c** loses the angle of the space in which it clips. **X.c, TEXMGR.c, SKELANIM.c, XDMA.c, RDR_SHAPE.c, GFX_P2.c:** loops that never move on, a table taken for pixels, memory that isn't freed or freed in the wrong way.
  Four of these eight places are in functions that nothing calls.
- **TRIGGER.c** adds the start of the memory for a trigger's variables twice, so its scripts use other memory (TriggerInitScript).
- **VFX.c** keeps effects at weapons that are gone, warps both players' views from the first one's place, puts vertical coordinates over horizontal ones, reads eight bytes too much for each light and allows more lights than there is room for.
- **WEAPON.c, WEAPONAI.c:** a weapon is read after it was freed, one test ends the walk through the list, the last weapon of a list is never rated, and only one of two angles counts when a rider chooses a target.

## Not checked

- **The game was never run.** Comments that say what something is for, the names of ours and the mistakes of the original come from reading the code; most of them were written for the American release or XGRA.
- **What the records show and `src/` lacks.** `python tools/records.py` compares the recorded variables and blocks: 1,840 of the 1,935 functions agree, and it lists the other 95. In 83 of them only blocks differ, mostly one empty block that ours lacks: a local that the
  compiler removed, or an inline function without effect. In 12 a variable differs, so their source isn't quite the original's, although the code is the same. Ours has a local that isn't recorded in ColX_SphereCollideWithPolyList and
  ColX_SphereCollideWithNodePolys (s), OC_Trigger_Box_Camera_Collide (pMat), MemGetLargestFree (pFooter), GetFreeVoice (wLRPan, wFBPan), SetDolbyVolume (wFBPan), viBufAddDMA (back), STXConstructDaemon (paletteMap), GameCalcPlayerStartGridTurbos (startGridBoost) and
  BikeWorldCollisionHandler (vibration). A recorded one leaves no record in ours in BikeWorldCollisionHandler (obliqueness), ScriptProcess (dist) and WeaponControlRockets (pDst, pV1, i). The American source has the same 95.
- The `structure:` and `layout:` notes of `match` on matching functions were not settled one by one.
- The prototypes of Sony's functions in `include/library.h` are from general knowledge and XGRA. The calls confirm how many parameters there are and which are floats, nothing more.
- **XTimeBarStart and XTimeBarEnd** do nothing in this version. That they are called is recorded; the numbers of the bars are ours.
- `match` compares a text only up to its first zero byte. `compare.py` sees the rest (its CONSTANTS lines), once all functions of a file are there.

## Tests of the tools (2026-12-25)

- **The self-test** (its examples aren't in this repository): both comparison programs accept the 23 right answers and report all planted mistakes (53 and 54); the rule checker gives the 248 findings of its examples; 43 mistakes planted in a copy of this project, all as expected.
- **Addresses** (with a test script that isn't in this repository): each of the 15,471 addresses in the matching functions was changed in the original, one at a time. `compare.py` noticed all but 92, and in each of these the same four bytes stand at the other address.
- **Planted mistakes** (`build/bin/mutate -s src -n 1 -r 50210`): of 1,298 changes 1,232 compile, and `match` noticed all but 3, which change no instruction: two arrays that grow within their padding (FontPrintf, CameraDrawMode; the debug info has their sizes) and a bit that is set anyway (DMAFontSetClampMode).
- **A clean copy** without `build/`, with only this release's executable in `orig/`, followed the steps of README.md: `extract.py` wrote the same generated files, 4,814 of 4,814 layout checks passed, `compare.py` gave 1,935 of 1,946 with exit code 0 and the same functions, and `rules` no [match] finding.

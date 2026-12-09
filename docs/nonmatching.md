# Not matched yet

One line per function that stays assembly after honest tries.

- util/rnd.c newrnd2: the body matches but the program holds the seed address in a register with addiu from the global pointer, and the compiler folds it into ld 0(gp). Tried a pointer, a one word array, an extern, a struct in sdata, volatile, other flags.
- mem/mem.c memCheck, memMake, memReset, memAlloc, memAllocAlign64 and memFree: register allocation and instruction scheduling differ from the program. Their function bodies stay in asm/fn includes.
- window/window.c windowSet and windowGfx: callee saved register order and instruction scheduling differ from the program. Their function bodies stay in asm/fn includes.
- fx/weather.c weatherCalcWindAtTime and weatherTick: double helper scheduling and float clamp branch polarity differ from the program. Their function bodies stay in asm/fn includes.
- fx/blastring.c blastringNew and blastringGfx: store scheduling and loop frame layout differ from the program. Their function bodies stay in asm/fn includes.
- mapmaker/mm_tiles.c mmAllocTile, mmMakeTileRotations and mmLoadTiles: register choice and loop scheduling differ from the program. Their function bodies stay in asm/fn includes.
- util/sceecd.c cd_read, SCEECdSearchFile, IsFileInDir and makeInt: 64 bit gp pointer addition and byte shift ordering differ from the program. Their function bodies stay in asm/fn includes.
- util/profile.c profileTick, profileSimpleTimeBar, profileTimeEnd and profileTimeBar: instruction scheduling and float loop ordering differ from the program. Their function bodies stay in asm/fn includes.
- mapmaker/mmfile.c mmfileGetInfo, mmfileGetItemCount, mmfileGetFreeBlock and mmfileEntryNew: register allocation and struct loop scheduling differ from the program. Their function bodies stay in asm/fn includes.
- util/quaternion.c rot2fquat, quaternionToMatrix, quaternionSlerp, quaternionSlerp2 and quaternionNormalise: VU0 inline assembly, sqrt.s instruction encoding and float register allocation differ from the program. Their function bodies stay in asm/fn includes.
- fx/roomlight.c roomlightRestart, vtxlistcolour, obInstLight and roomlightTick: MMI vector operations, double helper scheduling and loop register reuse differ from the program. Their function bodies stay in asm/fn includes.
- file/preload.c preloadInsert, preloadExec and preloadPass2Insert: branch likely delay slot selection and switch scheduling differ from the program. Their function bodies stay in asm/fn includes.
- mapmaker/mm_objs.c mmClearObjects, mmFreeSingleObject, mmPlaceObject, mmNewTile, mmAllocItem, mmFreeItem, mmNewItem, objFindItem, mmItemCount and mmItemGroupName: pointer base scheduling and switch branch layout differ from the program. Their function bodies stay in asm/fn includes.
- fx/imageproc.c ipSetScreenAsTexture, ipViewZB, ipInvertScreen, ipFishEye and ipGfx: float constant hoisting and loop branch scheduling differ from the program. Their function bodies stay in asm/fn includes.
- file/file.c fileLoadCD, packfileLoad, packfileSeek, fileSize and fileLoadTo: register allocation and branch scheduling differ from the program. Their function bodies stay in asm/fn includes.
- front/gui.c guiPreload, guiDrawButton, guiDrawImage, hsv2col, guiHGradient, guiVGradient, guiTriGradient and guiDrawFormattedText: float register allocation and branch scheduling differ from the program. Their function bodies stay in asm/fn includes.
- fx/zbtest.c sjeStoreImage, zbtestReset, flareGfx, torchGfx, zbtestGfx, zbtestAddPoint, zbtestDrawGlow and zbtestGetVisibleBias: VU0 sequences, gp la expansion and loop register allocation differ from the program. Their function bodies stay in asm/fn includes.
- gun/cartridge.c cartridgesEnd, addCartridge and cartridgesTick: vector loop unrolling and switch register allocation differ from the program. Their function bodies stay in asm/fn includes.
- em/image.c MakeCSM1Palette, FindRawData, OpenXPM, RGBGetRow and OpenRGB: loop induction variable elimination and struct parsing differ from the program. Their function bodies stay in asm/fn includes.
- menu/debugmenu.c cyclepropview, getpropview, debugmenuGfx and debugmenuEnd: range folding, shared rodata string placement and branch delay hoisting differ from the program. Their function bodies stay in asm/fn includes.
- menu/menu.c focusnext, focusprev, menuitemCalcPos, menuStart, menuTick and menuGfx: conditional move lowering, switch register allocation and loop scheduling differ from the program. Their function bodies stay in asm/fn includes.
- front/front.c gvGetStringValue, gvSetValue, frontGetPageSize, frontControlsTick, frontMouseTick, frontFocusTick, frontTick, frontGfx and frontPageSet: string literal sdata alignment, store scheduling and loop register allocation differ from the program. Their function bodies stay in asm/fn includes.
- game/unlock.c levelAvail, botsetAvail, challengeAvail and unlockedEx: jump table rodata layout and switch register allocation differ from the program. Their function bodies stay in asm/fn includes.
- cam/cam.c camTick: large camera state switch and float constant pool scheduling differ from the program. Its function body stays in asm/fn includes.
- fx/starfield.c setStar, starfieldRestart, specialParticlesGfx and starfieldGfx: branch delay scheduling and VU0 rendering loops differ from the program. Their function bodies stay in asm/fn includes.
- front/textbox.c stringeditDraw and stringeditTick: loop unrolling and glyph table scheduling differ from the program. Their function bodies stay in asm/fn includes.
- game/challenge.c challengeIsBestScore, challengeFormatScore, challengeGetScoreCondition, GetChallengeTimeLeft, challengeGetDisplayScore, challengeGetDisplayFailed, DisplayChallengeDebug, challengeMessagesTick and challengeTick: switch jump tables, loop strength reduction and sdata string placement differ from the program. Their function bodies stay in asm/fn includes.
- front/frontred.c frontredReset and frontredGfx: loop induction variable unrolling and register allocation differ from the program. Their function bodies stay in asm/fn includes.
- timer/timers.c: timerTick matches as C but timerNew and timerRelease differ in address register reuse (the program repeats the array address in three registers and takes the last slot as base minus 24). Many tries with inline helpers and pointers. Unit stays asm.
- libm sf_fabs, s_finite and sf_isnan: the compiler copies the float through a second register or schedules dsra32 later than the program does. Tried the newlib union macros and plain casts. Units stay asm.
- libc stdio sscanf: the data pointer takes a1 in the compiler and a2 in the program, and the copy of the format string moves later. Tried many store orders. Unit stays asm.
- libc string strcasecmp and stdlib mbtowc_r: the compiler picks other branch forms and sign extension than the program. Units stay asm.
- libm fabs, copysign, isnan, isinf, finite and the float forms fabsf, isnanf, finitef, copysignf: the compiler orders the dsra32 or mfc1 steps and the register copies differently than the program. Tried the newlib union macros in several shapes. Units stay asm.

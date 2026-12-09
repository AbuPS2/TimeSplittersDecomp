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
- timer/timers.c: timerTick matches as C but timerNew and timerRelease differ in address register reuse (the program repeats the array address in three registers and takes the last slot as base minus 24). Many tries with inline helpers and pointers. Unit stays asm.
- libm sf_fabs, s_finite and sf_isnan: the compiler copies the float through a second register or schedules dsra32 later than the program does. Tried the newlib union macros and plain casts. Units stay asm.
- libc stdio sscanf: the data pointer takes a1 in the compiler and a2 in the program, and the copy of the format string moves later. Tried many store orders. Unit stays asm.
- libc string strcasecmp and stdlib mbtowc_r: the compiler picks other branch forms and sign extension than the program. Units stay asm.
- libm fabs, copysign, isnan, isinf, finite and the float forms fabsf, isnanf, finitef, copysignf: the compiler orders the dsra32 or mfc1 steps and the register copies differently than the program. Tried the newlib union macros in several shapes. Units stay asm.

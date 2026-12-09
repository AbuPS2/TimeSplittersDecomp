/* TimeSplitters (USA) v2.00, anim/anim.c. */

__asm__(".include \"asm/data/anim/anim.c.0/data.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/rodata.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/lit4.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/sdata.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/sbss.s\"");
__asm__(".include \"asm/data/anim/anim.c.0/bss.s\"");

__asm__(".include \"asm/fn/animUpdate.s\"");
__asm__(".include \"asm/fn/calMatrices.s\"");
__asm__(".include \"asm/fn/calPropMatrices.s\"");
__asm__(".include \"asm/fn/loadAnimation.s\"");
__asm__(".include \"asm/fn/setAnimProp.s\"");
__asm__(".include \"asm/fn/getAnimation.s\"");
__asm__(".include \"asm/fn/calGlobalMatrices.s\"");
__asm__(".include \"asm/fn/calDoubleFillets.s\"");
__asm__(".include \"asm/fn/calDoubleFilletTrans.s\"");
__asm__(".include \"asm/fn/getKeyFrames.s\"");
__asm__(".include \"asm/fn/setAnim.s\"");
__asm__(".include \"asm/fn/extractAnimData.s\"");
__asm__(".include \"asm/fn/extractAnimRoot.s\"");
__asm__(".include \"asm/fn/extractAnimRootData.s\"");
__asm__(".include \"asm/fn/anim_LoadMatrix.s\"");
__asm__(".include \"asm/fn/anim_SetMatrixArray.s\"");
__asm__(".include \"asm/fn/anim_SetModelview.s\"");
__asm__(".include \"asm/fn/anim_PopModelview.s\"");
__asm__(".include \"asm/fn/anim_GetModelview.s\"");
__asm__(".include \"asm/fn/curAnim.s\"");
__asm__(".include \"asm/fn/curAnimBases.s\"");
__asm__(".include \"asm/fn/curAnimSlot1.s\"");
__asm__(".include \"asm/fn/curAnimSlot2.s\"");
__asm__(".include \"asm/fn/curAnimComplete.s\"");
__asm__(".include \"asm/fn/curAnimSpeed.s\"");
__asm__(".include \"asm/fn/animHitReact.s\"");
__asm__(".include \"asm/fn/animHitReactUpdate.s\"");
__asm__(".include \"asm/fn/loadSkeleton.s\"");
void animRestart(void) {
}

__asm__(".include \"asm/fn/animReset.s\"");
__asm__(".include \"asm/fn/animMake.s\"");
__asm__(".include \"asm/fn/animTest.s\"");

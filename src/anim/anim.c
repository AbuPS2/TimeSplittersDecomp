/* TimeSplitters (USA) v2.00, anim/anim.c. */

typedef struct {
    int unk0[3];
    int prop;
} AnimEntry;

typedef struct {
    unsigned char pad0[140];
    float speed;
    unsigned char pad90[8];
    int complete0;
    int unk9c;
    int flag;
    unsigned char padA4[52];
    int complete1;
} CurAnim;

extern void *animMTXarray;
extern int animMTX_stackpos;
extern int animMTX_offset;
extern float animMTX[][16];
extern AnimEntry *pAnimations[];

void anim_SetModelview(void *mtx, int mode);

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
void setAnimProp(int idx, int prop) {
    pAnimations[idx]->prop = prop;
}

AnimEntry *getAnimation(int idx) {
    return pAnimations[idx];
}
__asm__(".include \"asm/fn/calGlobalMatrices.s\"");
__asm__(".include \"asm/fn/calDoubleFillets.s\"");
__asm__(".include \"asm/fn/calDoubleFilletTrans.s\"");
__asm__(".include \"asm/fn/getKeyFrames.s\"");
__asm__(".include \"asm/fn/setAnim.s\"");
__asm__(".include \"asm/fn/extractAnimData.s\"");
__asm__(".include \"asm/fn/extractAnimRoot.s\"");
__asm__(".include \"asm/fn/extractAnimRootData.s\"");
void anim_LoadMatrix(int idx) {
    anim_SetModelview((char *)animMTXarray + (idx << 6), 2);
}

void anim_SetMatrixArray(void *arr) {
    animMTXarray = arr;
}

__asm__(".include \"asm/fn/anim_SetModelview.s\"");
void anim_PopModelview(void) {
    animMTX_stackpos--;
    animMTX_offset = 0;
}

float *anim_GetModelview(void) {
    return animMTX[animMTX_stackpos + animMTX_offset];
}
__asm__(".include \"asm/fn/curAnim.s\"");
__asm__(".include \"asm/fn/curAnimBases.s\"");
__asm__(".include \"asm/fn/curAnimSlot1.s\"");
__asm__(".include \"asm/fn/curAnimSlot2.s\"");
int curAnimComplete(CurAnim *a) {
    if (!a->flag) {
        return a->complete0;
    }
    return a->complete1;
}
void curAnimSpeed(CurAnim *a, float speed) {
    if (a->speed < 0.0f) {
        a->speed = 0.0f;
    }
    a->speed = speed;
}
__asm__(".include \"asm/fn/animHitReact.s\"");
__asm__(".include \"asm/fn/animHitReactUpdate.s\"");
__asm__(".include \"asm/fn/loadSkeleton.s\"");
void animRestart(void) {
}

__asm__(".include \"asm/fn/animReset.s\"");
__asm__(".include \"asm/fn/animMake.s\"");
__asm__(".include \"asm/fn/animTest.s\"");

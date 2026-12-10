/* TimeSplitters (USA) v2.00, ob/ob.c. */

typedef struct { unsigned char pad[296]; int s0, s1, s2, s3; float f312; int c1, c2, c3; } ObInst;

typedef struct {
    int unk0;
    unsigned char pad4[20];
    int unk18;
    int unk1c;
} ObInstDel;

extern int numbglights;
extern int num_instances;
extern int num_deleted_instances;
extern int doclip;
extern void *s_pLastHitInst;
extern int s_LastHitPart__003aeaa0;
extern int s_LastHitChunk;
extern int s_LastHitPoly;

void bglightRestart(void);

__asm__(".include \"asm/data/ob/ob.c.0/data.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/rodata.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/lit4.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/sdata.s\"");
__asm__(".include \"asm/data/ob/ob.c.0/bss.s\"");

__asm__(".include \"asm/fn/v3Normalize.s\"");
__asm__(".include \"asm/fn/v3NormalizeFaster.s\"");
void bglightRestart(void) {
}

void bglightReset(void) {
    numbglights = 0;
    bglightRestart();
}
__asm__(".include \"asm/fn/bglightAdd.s\"");
__asm__(".include \"asm/fn/bglightGet.s\"");
__asm__(".include \"asm/fn/obinstCalcAmbientLight.s\"");
__asm__(".include \"asm/fn/bgBulletGetClosest.s\"");
__asm__(".include \"asm/fn/obInstLightUpdate.s\"");
void obRestart(void) {
    num_instances = 0;
    num_deleted_instances = 0;
}
__asm__(".include \"asm/fn/obReset.s\"");
__asm__(".include \"asm/fn/obMergePolys.s\"");
__asm__(".include \"asm/fn/obMergeChunkPolys.s\"");
__asm__(".include \"asm/fn/obCalcChunkBounds.s\"");
__asm__(".include \"asm/fn/obCalcPartBounds.s\"");
__asm__(".include \"asm/fn/obCalcBounds.s\"");
__asm__(".include \"asm/fn/obRelocate.s\"");
__asm__(".include \"asm/fn/obPreloadTextures.s\"");
void obLoadSetClip(int clip) {
    doclip = clip;
}
__asm__(".include \"asm/fn/texinfoRelocate.s\"");
__asm__(".include \"asm/fn/obResetTextures.s\"");
__asm__(".include \"asm/fn/obLoadTextures.s\"");
__asm__(".include \"asm/fn/obFreeTextures.s\"");
__asm__(".include \"asm/fn/obLoad.s\"");
__asm__(".include \"asm/fn/partPrecalcVifData.s\"");
__asm__(".include \"asm/fn/partPrecalcDmaData.s\"");
__asm__(".include \"asm/fn/obPrecalcGfxData.s\"");
__asm__(".include \"asm/fn/obPrecalcDbufGfxData.s\"");
__asm__(".include \"asm/fn/partSetTextureOffset.s\"");
__asm__(".include \"asm/fn/obSetTexList.s\"");
__asm__(".include \"asm/fn/partTransform.s\"");
__asm__(".include \"asm/fn/obTransform.s\"");
__asm__(".include \"asm/fn/partColour.s\"");
__asm__(".include \"asm/fn/obColour.s\"");
__asm__(".include \"asm/fn/obInstNew.s\"");
__asm__(".include \"asm/fn/obInstResetOverride.s\"");
__asm__(".include \"asm/fn/obBindSkeleton.s\"");
void obInstDelete(ObInstDel *inst) {
    inst->unk1c = 0;
    inst->unk0 = 0;
    num_deleted_instances++;
    inst->unk18 = 0;
}
__asm__(".include \"asm/fn/obInstSetAnim.s\"");
__asm__(".include \"asm/fn/partGfx.s\"");
__asm__(".include \"asm/fn/obInstGfx.s\"");
__asm__(".include \"asm/fn/getBoneMatrixNum.s\"");
__asm__(".include \"asm/fn/relocateParts.s\"");
__asm__(".include \"asm/fn/matrixAlign.s\"");
__asm__(".include \"asm/fn/partRelocate.s\"");
__asm__(".include \"asm/fn/transformPart.s\"");
__asm__(".include \"asm/fn/transformHead.s\"");
__asm__(".include \"asm/fn/LinePointDistanceSquared.s\"");
__asm__(".include \"asm/fn/obConfirmLastHitInst.s\"");
void obSetLastHitInst(void *inst, int part, int chunk, int poly) {
    s_pLastHitInst = inst;
    s_LastHitPart__003aeaa0 = part;
    s_LastHitChunk = chunk;
    s_LastHitPoly = poly;
}
__asm__(".include \"asm/fn/obGetLastHitInst.s\"");
__asm__(".include \"asm/fn/obInstLineTest.s\"");
void obInstSetOverrideStates(ObInst *o, int a, int b, int c, unsigned char d) {
    o->s0 = a;
    o->s1 = b;
    o->s2 = c;
    o->s3 = d;
}

void obInstSetOverrideCol(ObInst *o, float f, int a, int b, int c) {
    o->f312 = f;
    o->c1 = a;
    o->c2 = b;
    o->c3 = c;
}

__asm__(".include \"asm/fn/testspecialfillets.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

/* TimeSplitters (USA) v2.00, fx/decal.c. */

typedef unsigned char u8;

typedef struct {
    int unk0[2];
    int type;
    int room;
} PropRoom;

extern int restart;
extern u8 *s_Decals;
extern int s_MovingPropRoom;

typedef struct {
    int id;
    float f;
    char *name;
} DecalTex;

extern DecalTex s_DecalTextures[];
void preloadAddTexName(char *name, int flag);

__asm__(".include \"asm/data/fx/decal.c.0/data.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/rodata.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/lit4.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/sdata.s\"");
__asm__(".include \"asm/data/fx/decal.c.0/bss.s\"");

void decalPreload(void) {
    int i;
    for (i = 0; i < 12; i++) {
        preloadAddTexName(s_DecalTextures[i].name, 0);
    }
}
__asm__(".include \"asm/fn/decalRestart.s\"");
__asm__(".include \"asm/fn/decalReset.s\"");
void decalEnd(void) {
    if (!restart) {
        s_Decals = 0;
    }
}
__asm__(".include \"asm/fn/decalClipToPoly.s\"");

int decalGetRoomFromProp(PropRoom *p) {
    return (p->type == 256) ? s_MovingPropRoom : p->room;
}

#ifndef VERSION_US110
__asm__(".include \"asm/fn/decalAddToDrawList.s\"");
__asm__(".include \"asm/fn/decalRemoveFromDrawList.s\"");
#endif
__asm__(".include \"asm/fn/decalAddNewDecal.s\"");
__asm__(".include \"asm/fn/decalNewDecalMain.s\"");
__asm__(".include \"asm/fn/decalNewDecal.s\"");
__asm__(".include \"asm/fn/decalGetBulletTexScaleCol.s\"");
__asm__(".include \"asm/fn/decalNewGlassDecal.s\"");
__asm__(".include \"asm/fn/decalRemoveDecal.s\"");
__asm__(".include \"asm/fn/decalRemoveDecalsFromProp.s\"");

void decalSetAlphaScale(int idx, float alpha) {
#ifdef VERSION_US110
    *(float *)(s_Decals + idx * 212 + 204) = alpha;
#else
    *(float *)(s_Decals + idx * 240 + 220) = alpha;
#endif
}

__asm__(".include \"asm/fn/decalTick.s\"");
__asm__(".include \"asm/fn/decalDraw.s\"");
__asm__(".include \"asm/fn/decalGfx.s\"");
__asm__(".include \"asm/fn/decalGfxMoving.s\"");

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");

/* TimeSplitters (USA) v2.00, prop/special.c. */

typedef struct {
    int numparts;
} SpecialObModel;

typedef struct {
    SpecialObModel *model;
    float *mtx;
} SpecialOb;

typedef struct {
    unsigned char pad0[32];
    SpecialOb *ob;
    float unk24[3];
    float unk30[3];
    unsigned char pad3c[12];
    float rx;
    float ry;
    unsigned char pad50[8];
    float rz;
    unsigned char pad5c[48];
    int mode;
    unsigned char pad90[208];
    int *data;
} SpecialProp;

extern int restart;
extern int lvlevelnum;
extern char *watertexnames[];
extern void *levelspecials;
extern int numspecials;
extern int tmpSpecialDataUsed[50];
extern float updateframesf;
extern int gameframe;
extern float g_SinTable[2048];

void preloadAddTexName(char *name, int flag);
void matrixScaleSet(float *mtx, float sx, float sy, float sz);

void *memAlloc(int size, int align);
void *memset(void *s, int c, unsigned int n);
void propDelete(SpecialProp *p);

__asm__(".include \"asm/data/prop/special.c.0/data.s\"");
__asm__(".include \"asm/data/prop/special.c.0/rodata.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.0000_00ac.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0000_00a8.s\"");
#endif
__asm__(".include \"asm/data/prop/special.c.0/sdata.s\"");
__asm__(".include \"asm/data/prop/special.c.0/sbss.s\"");

void specialPreload(void) {
    int i;
    if (lvlevelnum == 2 || lvlevelnum == 21 || lvlevelnum == 24) {
        for (i = 0; i < 16; i++) {
            preloadAddTexName(watertexnames[i], 0);
        }
    }
}
void specialRestart(void) {
    int i;
    for (i = 49; i >= 0; i--) {
        tmpSpecialDataUsed[i] = 0;
    }
    numspecials = 0;
}

void specialReset(void) {
    levelspecials = memAlloc(3712, 1);
    memset(levelspecials, 0, 3712);
    specialRestart();
}
void specialEnd(void) {
    if (!restart) {
        levelspecials = 0;
    }
}
__asm__(".include \"asm/fn/specialPropNew.s\"");
void specialPropDelete(SpecialProp *p) {
    if (p == 0) {
        return;
    }
    if (p->data != 0 && p->data[0] != -1) {
        tmpSpecialDataUsed[p->data[0]] = 0;
    }
    propDelete(p);
}
__asm__(".include \"asm/fn/vtxlistWaterxyzPre.s\"");
__asm__(".include \"asm/fn/vtxlistWaterxyz.s\"");
__asm__(".include \"asm/fn/vtxlistWaterst.s\"");
__asm__(".include \"asm/fn/waterPropNew.s\"");
__asm__(".include \"asm/fn/waterPropTick.s\"");
__asm__(".include \"asm/fn/streamersPropTick.s\"");
__asm__(".include \"asm/fn/reflectionsPropTick.s\"");
void scannerPropTick(SpecialProp *p) {
    p->mode = 2;
    p->rx += updateframesf * 0.5f;
    if (p->rx >= 360.0f) {
        p->rx -= 360.0f;
    }
}

void fanPropTick(SpecialProp *p) {
    p->ry += updateframesf * 5.0f;
    if (p->ry >= 360.0f) {
        p->ry -= 360.0f;
    }
}

void fanshadowPropTick(SpecialProp *p) {
    p->ry += updateframesf * 5.0f;
    if (p->ry >= 360.0f) {
        p->ry -= 360.0f;
    }
}

void fanscifiPropTick(SpecialProp *p) {
    p->rx -= updateframesf * 2.5f;
    if (p->rx < 0.0f) {
        p->rx += 360.0f;
    }
}

void fanChinesePropTick(SpecialProp *p) {
    p->ry -= updateframesf * 7.0f;
    if (p->ry <= 0.0f) {
        p->ry += 360.0f;
    }
}

void mallfan1PropTick(SpecialProp *p) {
    p->rz -= updateframesf * 4.0f;
    if (p->rz <= 0.0f) {
        p->rz += 360.0f;
    }
}

void mallfan2PropTick(SpecialProp *p) {
    p->rz -= updateframesf * 10.0f;
    if (p->rz <= 0.0f) {
        p->rz += 360.0f;
    }
}
__asm__(".include \"asm/fn/calculateClockTime.s\"");
__asm__(".include \"asm/fn/clockPropTick.s\"");
__asm__(".include \"asm/fn/mallclockPropTick.s\"");
__asm__(".include \"asm/fn/getSwingDirectionMultiplier.s\"");
__asm__(".include \"asm/fn/pubsignDamage.s\"");
__asm__(".include \"asm/fn/boatsignDamage.s\"");
__asm__(".include \"asm/fn/gongDamage.s\"");
__asm__(".include \"asm/fn/bannerDamage.s\"");
__asm__(".include \"asm/fn/lanternDamage.s\"");
__asm__(".include \"asm/fn/chandelierDamage.s\"");
__asm__(".include \"asm/fn/pubsignPropTick.s\"");
__asm__(".include \"asm/fn/boatsignPropTick.s\"");
__asm__(".include \"asm/fn/gongPropTick.s\"");
__asm__(".include \"asm/fn/bannerPropTick.s\"");
__asm__(".include \"asm/fn/lanternPropTick.s\"");
__asm__(".include \"asm/fn/chandelierPropTick.s\"");
__asm__(".include \"asm/fn/swingProp.s\"");
void polePropTick(SpecialProp *p) {
    p->ry += updateframesf * 1.5f;
    if (p->ry >= 360.0f) {
        p->ry -= 360.0f;
    }
}
__asm__(".include \"asm/fn/electricityPropTick.s\"");
void outerwheelsPropTick(SpecialProp *p) {
    p->unk30[1] = p->unk24[1] + 0.16f + g_SinTable[(int)(gameframe * 0.1f * 325.94931f + 0.5f) & 2047] * 0.2f;
}
void innerwheelsPropTick(SpecialProp *p) {
    float y = p->unk24[1];
    float t = gameframe * 2.5f;
    float ay = y;
    float sign = 1.0f;
    if (y < 0.0f) {
        ay = -y;
        sign = -1.0f;
    }
    p->unk30[1] = y + g_SinTable[(int)((ay * 3.5f + t * 0.05f) * 325.94931f + 0.5f) & 2047] * 0.2f * sign;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.00c8_00e8.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.00c4_00e4.s\"");
#endif
__asm__(".include \"asm/fn/spaceship1PropTick.s\"");
void spaceship2PropTick(SpecialProp *p) {
    p->unk30[0] = p->unk24[0] + g_SinTable[(int)(gameframe * 0.005f * 325.94931f + 0.5f) & 2047] * 3.0f;
    p->unk30[1] = p->unk24[1] + g_SinTable[(int)(gameframe * 0.003f * 325.94931f + 0.5f) & 2047];
    p->unk30[2] = p->unk24[2] + g_SinTable[(int)(gameframe * 0.01f * 325.94931f + 0.5f) & 2047] * 10.0f;
}
void spaceship3PropTick(SpecialProp *p) {
    p->unk30[1] = p->unk24[1] + g_SinTable[(int)(gameframe * 0.15f * 325.94931f + 0.5f) & 2047] * 0.15f;
}
void bigshipPropTick(SpecialProp *p) {
    p->unk30[1] = p->unk24[1] + g_SinTable[(int)(gameframe * 0.008f * 325.94931f + 0.5f) & 2047] * 0.15f;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.010c_0144.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0108_0140.s\"");
#endif
__asm__(".include \"asm/fn/greenthingPropTick.s\"");
__asm__(".include \"asm/fn/waterfallPropTick.s\"");
__asm__(".include \"asm/fn/hologramPropTick.s\"");
__asm__(".include \"asm/fn/laserPropTick.s\"");
__asm__(".include \"asm/fn/liftPropTick.s\"");
__asm__(".include \"asm/fn/planetspawnPropTick.s\"");

void planetspawn2PropTick(void) {
}

void rotatespawnPropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->data;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx + i * 16, *(float *)((unsigned char *)d + 44), *(float *)((unsigned char *)d + 44), *(float *)((unsigned char *)d + 44));
    }
    p->rx += updateframesf * 8.0f;
    p->ry += updateframesf * 8.0f;
}
void blastspawnPropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->data;
    p->ry += updateframesf * 10.0f;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx + i * 16, *(float *)((unsigned char *)d + 48), *(float *)((unsigned char *)d + 44), *(float *)((unsigned char *)d + 48));
    }
}
__asm__(".include \"asm/fn/ringspawnPropTick.s\"");
void splitterdomePropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->data;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx + i * 16, 1.0f, *(float *)((unsigned char *)d + 44), 1.0f);
    }
    p->ry -= updateframesf * 2.0f;
}
__asm__(".include \"asm/fn/tombtorchPropTick.s\"");
__asm__(".include \"asm/fn/specialPropTick.s\"");

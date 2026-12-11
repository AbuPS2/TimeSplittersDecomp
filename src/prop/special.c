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
    float baseX;
    float baseY;
    float baseZ;
    float x;
    float y;
    float z;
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
extern int updateframesi;
extern float updateframesf;
extern int gameframe;
extern float g_SinTable[2048];

void preloadAddTexName(char *name, int flag);
void matrixScaleSet(float *mtx, float sx, float sy, float sz);
void matrixRotX(float *mtx, float radians);
void sceVu0UnitMatrix(float *mtx);
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit);

void *memAlloc(int size, int align);
void *memset(void *s, int c, unsigned int n);
void propDelete(SpecialProp *p);

__asm__(".include \"asm/data/prop/special.c.0/data.s\"");
__asm__(".include \"asm/data/prop/special.c.0/rodata.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.0000_00bc.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0000_00b8.s\"");
#endif

/* Anchor the existing literals to .sdata so GNU as emits GP-relative loads. */
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
#if defined(VERSION_US_1_1)
        ".set specialLiterals, . - 0x2a24\n"
#elif defined(VERSION_EU)
        ".set specialLiterals, . - 0x41f0\n"
#else
        ".set specialLiterals, . - 0x2b10\n"
#endif
        ".set boatSignDamping, specialLiterals + 0x60\n"
        ".set boatSignPi, specialLiterals + 0x64\n"
        ".set gongDamping, specialLiterals + 0x68\n"
        ".set gongPi, specialLiterals + 0x6c\n"
        ".set clockPi, specialLiterals + 0x50\n"
#ifdef VERSION_US_1_1
        ".set motionLiterals, specialLiterals + 4\n"
#else
        ".set motionLiterals, specialLiterals\n"
#endif
        ".set outerWheelRate, motionLiterals + 0xa8\n"
        ".set outerWheelPhaseScale, motionLiterals + 0xac\n"
        ".set outerWheelHeight, motionLiterals + 0xb0\n"
        ".set outerWheelAmplitude, motionLiterals + 0xb4\n"
        ".set spaceship3Rate, motionLiterals + 0xf4\n"
        ".set spaceship3PhaseScale, motionLiterals + 0xf8\n"
        ".set bigshipRate, motionLiterals + 0xfc\n"
        ".set bigshipPhaseScale, motionLiterals + 0x100\n"
        ".set bigshipAmplitude, motionLiterals + 0x104\n"
        ".set ringSpawnWidth, motionLiterals + 0x138\n"
        ".popsection");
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
extern const float clockPi; /* specialLiterals + 0x50 */
extern float clockRadHours, clockRadMinutes, clockRadSeconds;
extern int clockHours, clockMinutes, clockSeconds, clockChimed;

void getHoursMinutesSeconds(int *hours, int *minutes, int *seconds);
void matrixRotZ(float *mtx, float radians);
int soundStartRange(int sound, float *pos, int range, float dist);

void calculateClockTime(void) {
    int hours, minutes, seconds;
    float hoursDegrees, minutesDegrees, secondsDegrees;

    getHoursMinutesSeconds(&hours, &minutes, &seconds);
    hoursDegrees = (float)hours / 12.0f * 360.0f;
    minutesDegrees = (float)minutes / 60.0f * 360.0f;
    secondsDegrees = (float)seconds / 60.0f * 360.0f;
    clockHours = hours;
    clockMinutes = minutes;
    clockSeconds = seconds;
    clockRadHours = hoursDegrees * clockPi / 180.0f;
    clockRadSeconds = secondsDegrees * clockPi / 180.0f;
    clockRadMinutes = minutesDegrees * clockPi / 180.0f;
}

__asm__(".include \"asm/fn/clockPropTick.s\"");

static void mallclockPropTick(SpecialProp *p) {
    if (updateframesi != 0) {
        calculateClockTime();
    }
    sceVu0UnitMatrix(p->ob->mtx);
    matrixRotZ(p->ob->mtx + 16, clockRadHours);
    matrixRotZ(p->ob->mtx + 32, clockRadMinutes);
    matrixRotZ(p->ob->mtx + 48, clockRadSeconds);
    if (updateframesi != 0 && clockChimed != clockSeconds) {
        clockChimed = clockSeconds;
        soundStartRange(30, &p->x, 0, 8.0f);
    }
}
__asm__(".include \"asm/fn/getSwingDirectionMultiplier.s\"");
__asm__(".include \"asm/fn/pubsignDamage.s\"");
__asm__(".include \"asm/fn/boatsignDamage.s\"");
__asm__(".include \"asm/fn/gongDamage.s\"");
__asm__(".include \"asm/fn/bannerDamage.s\"");
__asm__(".include \"asm/fn/lanternDamage.s\"");
__asm__(".include \"asm/fn/chandelierDamage.s\"");
__asm__(".include \"asm/fn/pubsignPropTick.s\"");
extern const float boatSignDamping, boatSignPi;
extern const float gongDamping, gongPi;

void boatsignPropTick(SpecialProp *p) {
    int frame;
    float *data;

    sceVu0UnitMatrix(p->ob->mtx);
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, boatSignDamping, 90.0f);
    }
    data = (float *)p->data;
    matrixRotX(p->ob->mtx + 16, data[2] * boatSignPi / 180.0f);
}

void gongPropTick(SpecialProp *p) {
    int frame;
    float *data;

    sceVu0UnitMatrix(p->ob->mtx);
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.5f, gongDamping, 20.0f);
    }
    data = (float *)p->data;
    matrixRotX(p->ob->mtx + 16, data[2] * gongPi / 180.0f);
}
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
extern const float outerWheelRate;
extern const float outerWheelPhaseScale;
extern const float outerWheelHeight;
extern const float outerWheelAmplitude;
extern const float spaceship3Rate;
extern const float spaceship3PhaseScale;
extern const float bigshipRate;
extern const float bigshipPhaseScale;
extern const float bigshipAmplitude;

void outerwheelsPropTick(SpecialProp *p) {
    float phase = (float)gameframe * outerWheelRate * outerWheelPhaseScale;
    float base = p->baseY + outerWheelHeight;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = base + g_SinTable[index] * outerWheelAmplitude;
}
void innerwheelsPropTick(SpecialProp *p) {
    float y = p->baseY;
    float t = gameframe * 2.5f;
    float ay = y;
    float sign = 1.0f;
    if (y < 0.0f) {
        ay = -y;
        sign = -1.0f;
    }
    p->y = y + g_SinTable[(int)((ay * 3.5f + t * 0.05f) * 325.94931f + 0.5f) & 2047] * 0.2f * sign;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.00c8_00e8.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.00c4_00e4.s\"");
#endif
__asm__(".include \"asm/fn/spaceship1PropTick.s\"");
void spaceship2PropTick(SpecialProp *p) {
    p->x = p->baseX + g_SinTable[(int)(gameframe * 0.005f * 325.94931f + 0.5f) & 2047] * 3.0f;
    p->y = p->baseY + g_SinTable[(int)(gameframe * 0.003f * 325.94931f + 0.5f) & 2047];
    p->z = p->baseZ + g_SinTable[(int)(gameframe * 0.01f * 325.94931f + 0.5f) & 2047] * 10.0f;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.00f8_010c.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.00f4_0108.s\"");
#endif
void spaceship3PropTick(SpecialProp *p) {
    float phase = (float)gameframe * spaceship3Rate * spaceship3PhaseScale;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = p->baseY + g_SinTable[index] * spaceship3Rate;
}

void bigshipPropTick(SpecialProp *p) {
    float phase = (float)gameframe * bigshipRate * bigshipPhaseScale;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = p->baseY + g_SinTable[index] * bigshipAmplitude;
}

typedef struct {
    unsigned char pad0[48];
    float *unk30;
    unsigned char pad34[28];
} SpecialObPart;

void allocateOverrideChunk(SpecialProp *p, int part, int a, int b);
float *getOverrideChunk(SpecialProp *p, int part, int a, int b, int *count);
float sqrtf(float x);

/* The program tests getOverrideChunk's result in $2 and only then copies it to
   the loop pointer, so the result has its own variable. */
void greenthingPropTick(SpecialProp *p) {
    SpecialObModel *m = p->ob->model;
    SpecialObPart *parts = (SpecialObPart *)m - m->numparts;
    int count;
    int i;
    float *src;
    float *dst;
    float *chunk;
    allocateOverrideChunk(p, 0, 1, 1);
    chunk = getOverrideChunk(p, 0, 1, 1, &count);
    if (chunk) {
        dst = chunk;
        src = parts->unk30;
        for (i = 0; i < count; i++) {
            float x = src[0];
            float z = src[2];
            float r = sqrtf(x * x + z * z);
            dst[0] = x;
            dst[1] = src[1] - (2.6f - r) * ((g_SinTable[(int)((r + r + gameframe * 0.1f) * 325.94931f + 0.5f) & 2047] + 0.5f) * 0.07f);
            dst[2] = z;
            src += 3;
            dst += 3;
        }
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.011c_0144.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0118_0140.s\"");
#endif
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
extern const float ringSpawnWidth;

void ringspawnPropTick(SpecialProp *p) {
    int i = 0;
    float *data = (float *)p->data;
    if (p->ob->model->numparts > 0) {
        float width = ringSpawnWidth;
        for (i = 0; i < p->ob->model->numparts; i++) {
            matrixScaleSet(p->ob->mtx + i * 16, width, data[11], width);
        }
    }
    p->ry += updateframesf * 6.0f;
}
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

/* TimeSplitters (USA) v2.00, prop/special.c. */

typedef struct {
    int numparts;
} SpecialObModel;

typedef struct {
    SpecialObModel *model;
    float *mtx;
} SpecialOb;

typedef struct {
    unsigned char pad0[4];
    int id;
    unsigned char pad8[4];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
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
int soundStart(int sound, float *pos);

__asm__(".include \"asm/data/prop/special.c.0/data.s\"");
__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set swingAxisX, . + 0x438\n"
        ".set swingAxisY, . + 0x448\n"
        ".set bannerDamageAngle, . + 0x458\n"
        ".set swingAxisZ, . + 0x468\n"
        ".popsection");
__asm__(".include \"asm/data/prop/special.c.0/rodata.0000_04b0.s\"");
__asm__(".include \"asm/data/prop/special.c.0/lit4.0000_0010.s\"");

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
        ".set pubSignDamping, specialLiterals + 0x58\n"
        ".set pubSignPi, specialLiterals + 0x5c\n"
        ".set boatSignPi, specialLiterals + 0x64\n"
        ".set gongDamping, specialLiterals + 0x68\n"
        ".set gongPi, specialLiterals + 0x6c\n"
        ".set bannerReverseWind, specialLiterals + 0x70\n"
        ".set bannerWind, specialLiterals + 0x74\n"
        ".set bannerDamping, specialLiterals + 0x78\n"
        ".set bannerPi, specialLiterals + 0x7c\n"
        ".set clockPi, specialLiterals + 0x50\n"
#ifdef VERSION_US_1_1
        ".set motionLiterals, specialLiterals + 4\n"
#else
        ".set motionLiterals, specialLiterals\n"
#endif
        ".set lanternDamping, motionLiterals + 0x80\n"
        ".set lanternPi, motionLiterals + 0x84\n"
        ".set lanternWind, specialLiterals + 0x80\n"
        ".set chandelierWind, motionLiterals + 0x88\n"
        ".set chandelierStiffness, motionLiterals + 0x8c\n"
        ".set chandelierDamping, motionLiterals + 0x90\n"
        ".set chandelierPi, motionLiterals + 0x94\n"
        ".set outerWheelRate, motionLiterals + 0xa8\n"
        ".set outerWheelPhaseScale, motionLiterals + 0xac\n"
        ".set outerWheelHeight, motionLiterals + 0xb0\n"
        ".set outerWheelAmplitude, motionLiterals + 0xb4\n"
        ".set innerWheelRate, motionLiterals + 0xb8\n"
        ".set innerWheelAmplitude, motionLiterals + 0xbc\n"
        ".set innerWheelPhaseScale, motionLiterals + 0xc0\n"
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
extern float waterOffsets, waterOffsett;
/* The compatibility pass adds a delay after mfc1 that this cast does not need. */
__asm__(".macro nop\n.endm");
void vtxlistWaterst(const float source[][4], float destination[][4], int count) {
    float phase = (float)gameframe * 0.022f * 325.94931f;
    float s = waterOffsets + g_SinTable[(int)(phase + 0.5f) & 2047] * 0.06f;
    float nextS;
    float nextT;

    if (count > 0) {
        float weight = 1.0f;
        do {
            (*destination)[0] = (*source)[0] + s;
            (*destination)[1] = (*source)[1] + waterOffsett;
            (*destination)[2] = weight;
            (*destination)[3] = weight;
            source++;
            destination++;
        } while (--count != 0);
    }
    nextS = waterOffsets - updateframesf * 0.001f;
    nextT = waterOffsett - updateframesf * 0.0016f;
    waterOffsets = nextS;
    waterOffsett = nextT;
    if (nextS <= -1.0f) {
        waterOffsets = nextS + 1.0f;
    }
    if (nextT <= -1.0f) {
        waterOffsett = nextT + 1.0f;
    }
}
__asm__(".purgem nop");
/* getSwingDirectionMultiplier emits the pi at 0x54. */
__asm__(".include \"asm/data/prop/special.c.0/lit4.0024_0054.s\"");

typedef struct {
    unsigned char pad0[20];
    int texture;
} WaterPreloadTexture;

typedef struct {
    int texture;
    int flags;
    int width;
    int height;
} WaterTextureInfo;

extern WaterTextureInfo watertexinfo[16];
SpecialProp *propNew(int id, float x, float y, float z, float angle);
void allocateOverridePointers(SpecialProp *p);
WaterPreloadTexture *preloadGetTexName(const char *name);
void vtxlistWaterxyzPre(int index, SpecialProp *p);

SpecialProp *waterPropNew(int id, float x, float y, float z, float angle) {
    SpecialProp *p = propNew(id, x, y, z, angle);
    char **name;
    WaterTextureInfo *info;
    int remaining;

    p->flags |= 0x40000000;
    switch (id) {
    case 315:
        p->room = 209;
        break;
    case 316:
        p->room = 209;
        break;
    case 317:
        p->room = 210;
        break;
    }
    allocateOverridePointers(p);
    waterOffsets = 0.0f;
    waterOffsett = 0.0f;
    name = watertexnames;
    info = watertexinfo;
    for (remaining = 0; remaining < 16; remaining++) {
        info[remaining].texture = preloadGetTexName(name[remaining])->texture;
        info[remaining].flags = 0;
        info[remaining].width = 0;
        info[remaining].height = 0;
    }
    vtxlistWaterxyzPre(0, p);
    vtxlistWaterxyzPre(1, p);
    return p;
}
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

void clockPropTick(SpecialProp *p) {
    if (updateframesi != 0) {
        calculateClockTime();
    }
    sceVu0UnitMatrix(p->ob->mtx);
    matrixRotX(p->ob->mtx + 16, clockRadHours);
    matrixRotX(p->ob->mtx + 32, clockRadMinutes);
    matrixRotX(p->ob->mtx + 48, clockRadSeconds);
    if (updateframesi != 0) {
        if (clockMinutes == 0 && clockSeconds == 0) {
            if (clockChimed == 0) {
                clockChimed = 1;
                soundStart(28, &p->x);
            }
        } else {
            clockChimed = 0;
        }
    }
}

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
typedef struct {
    float x, y, z;
} SwingVector;

extern const SwingVector swingAxisX, swingAxisY, swingAxisZ;
float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle);
void matrixRotZXY(float *m, float x, float y, float z);
void matrixVecRot(float *m, float *v);
float acosf(float x);
float sqrtf(float x);

float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle) {
    float m[16];
    float v[3];
    float len;
    float deg;
    float result = 0.0f;

    len = sqrtf(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
    v[0] = direction[0] / len;
    v[1] = direction[1] / len;
    v[2] = direction[2] / len;
    matrixRotZXY(m, angle->x * 3.1415927f / 180.0f, angle->y * 3.1415927f / 180.0f, angle->z * 3.1415927f / 180.0f);
    matrixVecRot(m, v);
    deg = acosf(axis->x * v[0] + axis->y * v[1] + axis->z * v[2]) * 180.0f / 3.1415927f;
    if (deg < 0.0f) {
        deg += 360.0f;
    }
    if (deg < 90.0f) {
        result = -((90.0f - deg) / 90.0f);
    }
    if (deg >= 90.0f && deg < 180.0f) {
        result = (deg - 90.0f) / 90.0f;
    }
    if (deg >= 180.0f && deg < 270.0f) {
        result = (90.0f - (deg - 180.0f)) / 90.0f;
    }
    if (deg >= 270.0f) {
        result = -((deg - 270.0f) / 90.0f);
    }
    return result;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.0058_00e8.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0058_00e4.s\"");
#endif

void pubsignDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 24.0f;
    soundStart(34, &p->x);
}

void boatsignDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 18.0f;
}

void gongDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 9.0f;
    soundStart(14, &p->x);
}

extern const SwingVector bannerDamageAngle;

void bannerDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    float *data = (float *)p->data;
    SwingVector axis = swingAxisY;
    SwingVector angle = bannerDamageAngle;
    float directionMultiplier = getSwingDirectionMultiplier(direction, &axis, &angle);
    /* Preserve the float register assignment under ee-gcc. */
    register float current __asm__ ("$f12") = data[5];
    register float impulse __asm__ ("$f0");

    if (p->ry >= 180.0f) {
        impulse = current + (-directionMultiplier * damage * 18.0f);
        data[5] = impulse;
        return;
    }
    impulse = current + (directionMultiplier * damage * 18.0f);
    data[5] = impulse;
}

void lanternDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axisX = swingAxisX;
    SwingVector axisZ = swingAxisZ;
    SwingVector angle;
    float *data;
    float scale;

    memset(&angle, 0, sizeof(angle));
    scale = 18.0f;
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axisX, &angle) * damage * scale;
    data[7] += getSwingDirectionMultiplier(direction, &axisZ, &angle) * damage * scale;
}

void chandelierDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axisX = swingAxisX;
    SwingVector axisZ = swingAxisZ;
    SwingVector angle;
    float *data;
    float scale;

    memset(&angle, 0, sizeof(angle));
#ifdef VERSION_US_1_1
    scale = 24.0f;
#else
    scale = 10.0f;
#endif
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axisX, &angle) * damage * scale;
    data[7] += getSwingDirectionMultiplier(direction, &axisZ, &angle) * damage * scale;
}
extern const float pubSignDamping, pubSignPi;
float weatherCalcWindStrengthInDir(float *pos, int room, float *direction);

void pubsignPropTick(SpecialProp *p) {
#ifndef VERSION_US_1_1
    float *data = (float *)p->data;
    SwingVector direction = swingAxisY;
#endif
    int frame;

    sceVu0UnitMatrix(p->ob->mtx);
#ifndef VERSION_US_1_1
    data[5] += weatherCalcWindStrengthInDir(&p->x, p->room, &direction.x) * 0.25f * updateframesf;
#endif
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, pubSignDamping, 0.0f);
    }
    matrixRotX(p->ob->mtx + 16, ((float *)p->data)[2] * pubSignPi / 180.0f);
}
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
extern const float bannerReverseWind, bannerWind, bannerDamping, bannerPi;

void bannerPropTick(SpecialProp *p) {
    float *data = (float *)p->data;
#ifdef VERSION_US_1_1
    SwingVector axis = swingAxisX;
    float stiffness = 3.0f;
#else
    SwingVector axis = swingAxisY;
    float stiffness = 2.0f;
#endif
    float wind = weatherCalcWindStrengthInDir(&p->x, p->room, &axis.x);
    float current = data[5];
    float impulse;
    int frame;

    if (p->ry >= 180.0f) {
        impulse = -wind * bannerReverseWind * updateframesf;
    } else {
        impulse = wind * bannerWind * updateframesf;
    }
    data[5] = current + impulse;
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, stiffness, bannerDamping, 70.0f);
    }
    matrixRotX(p->ob->mtx, ((float *)p->data)[2] * bannerPi / 180.0f);
}
extern const volatile float lanternDamping;
extern const float lanternPi, lanternWind;
void weatherGetWindAtPosition(float *position, int room, float wind[3]);
void matrixRotZXY(float *matrix, float x, float y, float z);

void lanternPropTick(SpecialProp *p) {
    float wind[3];
    float *data = (float *)p->data;
    register int frame __asm__("$18") = 0;
    float windScale;
    const float *angles;

    __asm__ ("" : "+r" (frame));
    weatherGetWindAtPosition(&p->x, p->room, wind);
#ifdef VERSION_US_1_1
    windScale = lanternWind;
#else
    windScale = 0.25f;
#endif
    data[5] += wind[0] * windScale * updateframesf;
    data[6] += wind[1] * windScale * updateframesf;
    data[7] += wind[2] * windScale * updateframesf;
    if (updateframesi > 0) {
        register float stiffness __asm__("$f22") = 3.0f;
        register float damping __asm__("$f21") = lanternDamping;
        register float limit __asm__("$f20") = 80.0f;
        register int moreFrames __asm__("$2");

        __asm__ ("" : "+f" (stiffness), "+f" (damping), "+f" (limit));
        do {
            swingProp(p, 0, stiffness, damping, limit);
            swingProp(p, 2, stiffness, damping, limit);
            moreFrames = ++frame < updateframesi;
            __asm__ ("" : "+r" (moreFrames));
        } while (moreFrames);
    }
    angles = (const float *)p->data;
    matrixRotZXY(p->ob->mtx, angles[2] * lanternPi / 180.0f, 0.0f,
            angles[4] * lanternPi / 180.0f);
}
extern const float chandelierWind, chandelierStiffness, chandelierDamping, chandelierPi;

void chandelierPropTick(SpecialProp *p) {
    float wind[3];
    float *data = (float *)p->data;
    float windScale;
    float frameDelta;
    register int frame __asm__("$18") = 0;
    const float *angles;

    __asm__ ("" : "+r" (frame));
    weatherGetWindAtPosition(&p->x, p->room, wind);
    windScale = chandelierWind;
    frameDelta = updateframesf;
    data[5] += wind[0] * windScale * frameDelta;
    data[6] += wind[1] * windScale * frameDelta;
    data[7] += wind[2] * windScale * frameDelta;
    if (updateframesi > 0) {
        register float stiffness __asm__("$f22") = chandelierStiffness;
        register float damping __asm__("$f21") = chandelierDamping;
        register float limit __asm__("$f20") = 80.0f;
        register int moreFrames __asm__("$2");

        __asm__ ("" : "+f" (stiffness), "+f" (damping), "+f" (limit));
        do {
            swingProp(p, 0, stiffness, damping, limit);
            swingProp(p, 2, stiffness, damping, limit);
            moreFrames = ++frame < updateframesi;
            __asm__ ("" : "+r" (moreFrames));
        } while (moreFrames);
    }
    angles = (const float *)p->data;
    matrixRotZXY(p->ob->mtx, angles[2] * chandelierPi / 180.0f, 0.0f,
            angles[4] * chandelierPi / 180.0f);
}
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

/* The compatibility pass adds a delay after mfc1 that these R5900 casts do not need. */
__asm__(".macro nop\n.endm");

void outerwheelsPropTick(SpecialProp *p) {
    float phase = (float)gameframe * outerWheelRate * outerWheelPhaseScale;
    float base = p->baseY + outerWheelHeight;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = base + g_SinTable[index] * outerWheelAmplitude;
}
extern const float innerWheelRate, innerWheelAmplitude, innerWheelPhaseScale;

void innerwheelsPropTick(SpecialProp *p) {
    float base = p->baseY;
    float height = base;
    float direction = 1.0f;
    float frame = gameframe * 2.5f;
    float phase;
    int index;

    if (base < 0.0f) {
        height = -base;
        direction = -1.0f;
    }
    phase = height * 3.5f + frame * innerWheelRate;
    index = (int)(phase * innerWheelPhaseScale + 0.5f) & 2047;
    p->y = base + g_SinTable[index] * innerWheelAmplitude * direction;
}
__asm__(".purgem nop");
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
__asm__(".macro nop\n.endm");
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
__asm__(".purgem nop");
typedef struct {
    unsigned char pad0[48];
    float *unk30;
    unsigned char pad34[28];
} SpecialObPart;

void allocateOverrideChunk(SpecialProp *p, int part, int stream, int buffer);
float (*getOverrideChunk(SpecialProp *p, int part, int stream, int buffer, int *count))[4];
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
    chunk = (float *)getOverrideChunk(p, 0, 1, 1, &count);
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
__asm__(".include \"asm/data/prop/special.c.0/lit4.011c_0140.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0118_013c.s\"");
#endif
__asm__(".include \"asm/fn/waterfallPropTick.s\"");
__asm__(".include \"asm/fn/hologramPropTick.s\"");
__asm__(".include \"asm/fn/laserPropTick.s\"");
__asm__(".include \"asm/fn/liftPropTick.s\"");
__asm__(".include \"asm/fn/planetspawnPropTick.s\"");

void planetspawn2PropTick(SpecialProp *p) {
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
typedef struct {
    unsigned char pad0[52];
    const float (*vertices)[4];
    unsigned char pad38[24];
} SpecialModelPart;

void allocateOverrideChunk(SpecialProp *p, int part, int stream, int buffer);
float (*getOverrideChunk(SpecialProp *p, int part, int stream, int buffer, int *count))[4];
void tombtorchPropTick(SpecialProp *p) {
    float *data = (float *)p->data;
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts + 1;
    float (*destination)[4];
    int count;
    float nextScroll;

    allocateOverrideChunk(p, 1, 1, 2);
    destination = getOverrideChunk(p, 1, 1, 2, &count);
    if (destination != 0) {
        const float (*source)[4] = part->vertices;
        int remaining = count;
        if (remaining > 0) {
            do {
                (*destination)[0] = (*source)[0];
                (*destination)[1] = (*source)[1] + data[10];
                (*destination)[2] = (*source)[2];
                (*destination)[3] = (*source)[3];
                source++;
                destination++;
            } while (--remaining != 0);
        }
    }
    nextScroll = data[10] - updateframesf * 0.06f;
    data[10] = nextScroll;
    if (nextScroll < 0.0f) {
        data[10] = nextScroll + 1.0f;
    }
    p->ry += 0.5f;
}
void electricityPropTick(SpecialProp *p);
void spaceship1PropTick(SpecialProp *p);
void hologramPropTick(SpecialProp *p);
void laserPropTick(SpecialProp *p);
void liftPropTick(SpecialProp *p);

void greenthingPropTick(SpecialProp *p);
void waterfallPropTick(SpecialProp *p, int mode);
void reflectionsPropTick(SpecialProp *p);
void streamersPropTick(SpecialProp *p);
void planetspawnPropTick(SpecialProp *p);
void specialPropTick(SpecialProp *p) {
    switch (p->id) {
    case 246:
        scannerPropTick(p);
        break;
    case 247:
        clockPropTick(p);
        break;
    case 271:
        mallclockPropTick(p);
        break;
    case 248:
        pubsignPropTick(p);
        break;
    case 250:
        gongPropTick(p);
        break;
    case 249:
        boatsignPropTick(p);
        break;
    case 251:
        fanPropTick(p);
        break;
    case 252:
        fanshadowPropTick(p);
        break;
    case 253:
        fanscifiPropTick(p);
        break;
    case 289:
        mallfan1PropTick(p);
        break;
    case 290:
        mallfan2PropTick(p);
        break;
    case 273:
        fanChinesePropTick(p);
        break;
    case 254:
        bannerPropTick(p);
        break;
    case 256:
        lanternPropTick(p);
        break;
    case 270:
        chandelierPropTick(p);
        break;
    case 255:
        streamersPropTick(p);
        break;
    case 319:
        reflectionsPropTick(p);
        break;
    case 259:
        outerwheelsPropTick(p);
        break;
    case 260:
    case 261:
    case 262:
    case 263:
        innerwheelsPropTick(p);
        break;
    case 264:
        polePropTick(p);
        break;
    case 258:
        electricityPropTick(p);
        break;
    case 265:
        spaceship1PropTick(p);
        break;
    case 266:
        spaceship2PropTick(p);
        break;
    case 267:
        spaceship3PropTick(p);
        break;
    case 268:
        greenthingPropTick(p);
        break;
    case 269:
        bigshipPropTick(p);
        break;
    case 276:
        waterfallPropTick(p, 0);
        break;
    case 277:
        waterfallPropTick(p, 1);
        break;
    case 274:
        hologramPropTick(p);
        break;
    case 275:
        laserPropTick(p);
        break;
    case 278:
        liftPropTick(p);
        break;
    case 294:
        planetspawnPropTick(p);
        break;
    case 295:
        planetspawn2PropTick(p);
        break;
    case 296:
    case 297:
    case 298:
    case 299:
        rotatespawnPropTick(p);
        break;
    case 300:
    case 301:
    case 302:
    case 303:
        blastspawnPropTick(p);
        break;
    case 304:
    case 305:
    case 306:
    case 307:
        ringspawnPropTick(p);
        break;
    case 308:
        splitterdomePropTick(p);
        break;
    case 283:
        tombtorchPropTick(p);
        break;
    }
}

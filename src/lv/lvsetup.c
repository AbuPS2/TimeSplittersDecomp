/* TimeSplitters (USA) v2.00, lv/lvsetup.c. */

extern int lvlevelnum;
extern int curgameparms[];
extern int setup_prison[];
int lvGetGunComboNums(int a0);
void *lvGetARCADESetup(int level);
void *lvGetSTORYSetup(int level);
int lvGetPropNum(int propid);
int padNumFromExtref(int extref);
int lvGetRandomPad(int a0, int a1);
int lvGetPseudoRandomPadExtref(void);
int getPropType(int type);
void *specialPropNew(int num, float x, float y, float z, float angle, int extref);
void *waterPropNew(int num, float x, float y, float z, float angle);
void *propNew(int num, float x, float y, float z, float angle);
void enemyAddToPropList(void *p);

__asm__(".include \"asm/data/lv/lvsetup.c.0/data.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/rodata.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/lit4.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/sdata.s\"");
__asm__(".include \"asm/data/lv/lvsetup.c.0/bss.s\"");

__asm__(".include \"asm/fn/lvTileSetLevelPreload.s\"");
__asm__(".include \"asm/fn/lvAllocTileSetSetup.s\"");
__asm__(".include \"asm/fn/lvCreateTileSetSetup.s\"");
__asm__(".include \"asm/fn/lvGetLevelChrTypeNums.s\"");
__asm__(".include \"asm/fn/lvGetChrTypeNumFromSetup.s\"");
__asm__(".include \"asm/fn/lvGetGunComboNums.s\"");

int lvIsValidGunCombo(int combo, int a1) {
    int *p = (int *)lvGetGunComboNums(combo);
    int i;
    for (i = 0; i < 5; i++) {
        if (p[i] == combo) {
            return 1;
        }
    }
    return 0;
}

__asm__(".include \"asm/fn/lvGetARCADESetup.s\"");
__asm__(".include \"asm/fn/lvGetSTORYSetup.s\"");
void *lvGetLevelSetup(int level) {
    void *ret = 0;
    switch (level) {
    case 1:
        ret = setup_prison;
        break;
    case 3:
    case 4:
    case 7:
        break;
    default:
        if (curgameparms[18] == 7) {
            ret = lvGetSTORYSetup(level);
        } else {
            ret = lvGetARCADESetup(level);
        }
        break;
    }
    return ret;
}
__asm__(".include \"asm/fn/lvGetPropNum.s\"");
__asm__(".include \"asm/fn/lvGetRandomLastStandNPC.s\"");
__asm__(".include \"asm/fn/lvGetRandomPad.s\"");

int lvGetRandomPlayerSpawn(int a0) {
    return lvGetRandomPad(a0, 2);
}

int lvGetRandomAiSpawn(int a0) {
    return lvGetRandomPad(a0, 1);
}

__asm__(".include \"asm/fn/lvGetRandomPadExtref.s\"");
__asm__(".include \"asm/fn/lvGetPseudoRandomPadExtref.s\"");

int lvGetPadExtrefFromData(int data) {
    if (data < 0) {
        data = lvGetPseudoRandomPadExtref();
    }
    return data;
}

typedef struct {
    int unk0;
    int propid;
    float x;
    float y;
    float z;
    float angle;
    int extref;
    unsigned char pad1c[16];
    int padnum;
} LvSetupProp;

typedef struct {
    int unk0;
    int extref;
    int unk8;
    int padnum;
} LvSetupExtref;

typedef struct {
    unsigned char pad0[16];
    LvSetupProp *props;
    int numprops;
    unsigned char pad18[8];
    LvSetupExtref *extrefs;
    int numextrefs;
} LvSetup;

void lvLevelSetPadNumbers(void) {
    LvSetup *s = (LvSetup *)lvGetLevelSetup(lvlevelnum);
    int i;
    if (s != 0) {
        for (i = 0; i < s->numprops; i++) {
            LvSetupProp *p = &s->props[i];
            if (lvGetPropNum(p->propid) >= 0) {
                p->padnum = padNumFromExtref(p->extref);
            }
        }
        for (i = 0; i < s->numextrefs; i++) {
            LvSetupExtref *e = &s->extrefs[i];
            e->padnum = padNumFromExtref(e->extref);
        }
    }
}
void setupProp(LvSetupProp *p) {
    switch (getPropType(p->propid)) {
    case 128:
        specialPropNew(p->propid, p->x, p->y, p->z, p->angle, p->extref);
        break;
    case 1024:
        waterPropNew(p->propid, p->x, p->y, p->z, p->angle);
        break;
    default:
        enemyAddToPropList(propNew(p->propid, p->x, p->y, p->z, p->angle));
        break;
    }
}
__asm__(".include \"asm/fn/lvCheckCreateFlags.s\"");

int lvCheckCreateFlagsChallenge(unsigned int flags) {
    unsigned int f = flags & 0x200;
    return f != 0;
}

__asm__(".include \"asm/fn/lvLevelSetupPreload.s\"");
__asm__(".include \"asm/fn/lvLevelSetup.s\"");
int lvGetOverseerState(void) {
    if (lvlevelnum == 2 || lvlevelnum == 23) {
        return 1;
    }
    return 0;
}

float lvGetOverseerBackSleepTime(void) {
    switch (lvlevelnum) {
    case 23:
        return 6.0f;
    case 2:
        return 1.5f;
    }
    return 0.0f;
}
__asm__(".include \"asm/fn/lvInitStoryState.s\"");

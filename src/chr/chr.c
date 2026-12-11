/* TimeSplitters (USA) v2.00, chr/chr.c. */

typedef unsigned char u8;

typedef struct {
#ifdef VERSION_US_1_1
    u8 pad[44];
#else
    u8 pad[40];
#endif
    float scale;
} ChrDef;

extern int restart;
extern int lvlevelnum;
typedef struct {
    unsigned char pad0[24];
    int team;
    int unk1c;
    short losses[2296];
} ChrLossEntry;

typedef struct {
    unsigned char pad0[16];
    int homeTeam;
} ChrFlag;

typedef struct {
    unsigned char pad0[352];
    ChrLossEntry *chr;
} ChrTeamProp;

typedef struct {
    unsigned char pad0[352];
    ChrFlag *flag;
} ChrFlagProp;

extern int chrinfo;
extern int curgameparms[];
extern int teamflag[5];
extern int lvnumplayers;
extern int numactivechars;
extern ChrDef chrs[];
#ifdef VERSION_EU
extern int s_LastHitPart__003c9c94;
extern int s_PossibleLastHitPart__003c9c98;
#define chr_s_LastHitPart s_LastHitPart__003c9c94
#define chr_s_PossibleLastHitPart s_PossibleLastHitPart__003c9c98
#elif defined(VERSION_US_1_1)
extern int s_LastHitPart__003a40f8;
extern int s_PossibleLastHitPart__003a40fc;
#define chr_s_LastHitPart s_LastHitPart__003a40f8
#define chr_s_PossibleLastHitPart s_PossibleLastHitPart__003a40fc
#else
extern int s_LastHitPart__003afa2c;
extern int s_PossibleLastHitPart__003afa30;
#define chr_s_LastHitPart s_LastHitPart__003afa2c
#define chr_s_PossibleLastHitPart s_PossibleLastHitPart__003afa30
#endif

void *memset(void *dst, int c, unsigned int n);
void *memAlloc(int size, int align);

typedef struct {
    unsigned char pad0[108];
    int owner;
} ChrMine;

typedef struct {
    unsigned char pad0[8];
    int unk8;
    unsigned char padc[260 - 12];
    int combo;
    int unk108;
    int lefttype;
    unsigned char pad110[332 - 272];
    void *leftprop;
    unsigned char pad150[376 - 336];
    int righttype;
    unsigned char pad17c[440 - 380];
    void *rightprop;
    unsigned char pad1bc[484 - 444];
    void *bagprop;
    int clip[33];
    unsigned char pad26c[2704 - 620];
    unsigned int flags;
    unsigned char pada94[3020 - 2708];
    void *prop;
    unsigned char padbd0[4544 - 3024];
    ChrMine *mines[20];
} ChrGunClear;

void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp);
void propDrop(void *prop, ChrGunClear *chr, void *hand);

__asm__(".include \"asm/data/chr/chr.c.0/data.s\"");
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0000_05c0.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0000_0160.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0000_0140.s\"");
#endif
__asm__(".include \"asm/data/chr/chr.c.0/lit4.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/sdata.s\"");

void chrReset(void);
void chrRestart(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    memset((void *)chrinfo, 0, n * 4624);
}
void chrReset(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    chrinfo = (int)memAlloc(n * 4624, 1);
    chrRestart();
}
void chrEnd(void) {
    if (!restart) {
        chrinfo = 0;
    }
}

void chrConfirmLastHitPart(void) {
    chr_s_LastHitPart = chr_s_PossibleLastHitPart;
}

int chrGetLastHitPart(void) {
    return chr_s_LastHitPart;
}

void chrSetLastHitPart(int part) {
    chr_s_LastHitPart = part;
}

__asm__(".include \"asm/fn/chrAddFloorMoveToPos.s\"");
__asm__(".include \"asm/fn/FindBestBonePos.s\"");
__asm__(".include \"asm/fn/FindPartCenterPos.s\"");
__asm__(".include \"asm/fn/InitialiseChrBoundingBoxData.s\"");
__asm__(".include \"asm/fn/chrLineTestChr.s\"");
__asm__(".include \"asm/fn/chrSwipeTestChr.s\"");
__asm__(".include \"asm/fn/chrNew.s\"");
__asm__(".include \"asm/fn/chrRespawn.s\"");
__asm__(".include \"asm/fn/chrGetChrHeadPropUse.s\"");
extern unsigned int allowedcheats;
extern unsigned int selectedcheats;
extern unsigned int unlockedcheats;
int chrGetChrHeadPropUse(int body, int head);

int chrGetChrHeadProp(int body, int head) {
    int prop;

    if ((allowedcheats & selectedcheats & unlockedcheats & 0x4000) != 0) {
        prop = chrGetChrHeadPropUse(body, head);
    } else {
        switch (head) {
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 60:
        case 61:
        case 64:
            prop = chrGetChrHeadPropUse(body, head);
            break;
        default:
            prop = -1;
            break;
        }
    }
    return prop;
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.0624_0630.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01c4_01d0.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01a4_01b0.s\"");
#endif
typedef struct {
    int pad0;
    int colour;
} ChrTeamData;
extern ChrTeamData teamdata[];
extern int charcolours[];
/* The character's player slot, its colour and its team, which counts from 1 (teamdata - 1 is indexed by it). */
typedef struct {
    int id;
    u8 pad4[16];
    int colour;
    int team;
} ChrTeam;
void chrSelectTeam(ChrTeam *chr) {
    int id = chr->id;
    if (lvlevelnum == 25) {
        chr->team = 5;
        chr->colour = teamdata[4].colour;
        return;
    }
    switch (curgameparms[18]) {
    case 7:
        chr->team = 5;
        chr->colour = teamdata[4].colour;
        break;
    case 6:
        chr->team = 5;
        chr->colour = teamdata[4].colour;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (curgameparms[20] & 1) {
            chr->team = ((u8 *)curgameparms)[id + 35];
            chr->colour = (teamdata - 1)[chr->team].colour;
        } else {
            chr->team = id + 1;
            chr->colour = charcolours[id % 14];
        }
        break;
    }
}
__asm__(".include \"asm/fn/chrPreload.s\"");

void chrResetAmmo(u8 *chr) {
    memset(chr + 620, 0, 60);
}

void chrClearGuns(ChrGunClear *chr) {
    int i;
    ChrMine **mines;
    if (chr->unk8 == 2 || chr->unk8 == 3) {
        return;
    }
    if (chr->bagprop != 0) {
        updateTeamFlags(chr->prop, chr->bagprop, 0);
        propDrop(chr->bagprop, chr, 0);
        chr->bagprop = 0;
    }
    if (chr->rightprop != 0) {
        propDrop(chr->rightprop, chr, &chr->righttype);
        chr->rightprop = 0;
    }
    if (chr->leftprop != 0) {
        propDrop(chr->leftprop, chr, &chr->lefttype);
        chr->leftprop = 0;
    }
    chr->combo = 0;
    chr->unk108 = 0;
    chr->righttype = -1;
    chr->lefttype = -1;
    mines = chr->mines;
    for (i = 32; i >= 0; i--) {
        chr->clip[i] = 0;
    }
    chr->flags &= ~6U;
    for (i = 0; i < 20; i++) {
        if (mines[i] != 0) {
            mines[i]->owner = -1;
        }
        mines[i] = 0;
    }
}
__asm__(".include \"asm/fn/chrSelectDeathAnim.s\"");
void updateTeamFlags(ChrTeamProp *prop, ChrFlagProp *bagprop, int pickedUp) {
    int team = prop->chr->team;
    int homeTeam = bagprop->flag->homeTeam;
    int i;

    if (pickedUp == 0) {
        if (team != homeTeam) {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] &= ~1;
                } else {
                    teamflag[i] &= ~4;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] &= ~2;
                } else {
                    teamflag[i] &= ~8;
                }
            }
        }
    } else if (pickedUp == 1) {
        if (team != homeTeam) {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] |= 1;
                } else {
                    teamflag[i] |= 4;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == team) {
                    teamflag[i] |= 2;
                } else {
                    teamflag[i] |= 8;
                }
            }
        }
    }
}
int chrCountKills(ChrLossEntry *c) {
    int sum = 0;
    int i;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        if (((ChrLossEntry *)chrinfo)[i].team != c->team) {
            sum += c->losses[i];
        }
    }
    if (curgameparms[20] & 0x10) {
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            sum -= ((ChrLossEntry *)chrinfo)[i].losses[*(int *)c];
        }
    }
    return sum;
}
int chrCountLosses(int *c) {
    int total = lvnumplayers + numactivechars;
    int sum = 0;
    int i;
    for (i = 0; i < total; i++) {
        sum += ((ChrLossEntry *)chrinfo)[i].losses[*c];
    }
    return sum;
}
typedef struct {
    unsigned char pad0[24];
    int team;
    unsigned char pad1C[220];
    int score;
    unsigned char padFC[4372];
} ChrScoreEntry;

int teamGetScore(int team) {
    int score = 0;
    int i;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        ChrScoreEntry *entries = (ChrScoreEntry *)chrinfo;

        if (entries[i].team == team) {
            switch (curgameparms[18]) {
            case 3:
                score += chrCountKills(&((ChrLossEntry *)entries)[i]);
                break;
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
                score += entries[i].score;
                break;
            }
        }
    }
    return score;
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.064c_0670.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01ec_0210.s\"");
#else
__asm__(".include \"asm/data/chr/chr.c.0/rodata.01cc_01f0.s\"");
#endif
__asm__(".include \"asm/fn/chrGetScore.s\"");
float chrGetScale(int type) {
    return chrs[type].scale;
}

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");

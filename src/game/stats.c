/* TimeSplitters (USA) v2.00, game/stats.c. */

typedef struct {
    float vals[69];
    float gunstats[33][5];
    float charstats[14][6];
    int unk4f8;
    int pad4fc[20];
    int unk54c;
    int unk550;
    float unk554;
} PlayerStats;

typedef struct {
    unsigned char pad0[72];
    int gametype;
    int pad4c;
    int flags;
} StatsGameParms;

typedef struct {
    int unk00[16];
    int unk40[34];
    unsigned char padc8[136];
    int unk150;
    int unk154;
    int unk158;
    unsigned char unk15c[48];
} LifeStats;

extern PlayerStats matchstats[14];
extern StatsGameParms curgameparms;
extern int lvnumplayers;
extern int numactivechars;
extern int awards[4][3];
void StatsReset(void);
void StatsResetStruct(PlayerStats *s);
void StatsAdd(int stat, int chr, float val);
float StatsGet(int stat, int player);

__asm__(".include \"asm/data/game/stats.c.0/data.s\"");
#ifdef VERSION_US110
__asm__(".include \"asm/data/game/stats.c.0/rodata.s\"");
#endif
__asm__(".include \"asm/data/game/stats.c.0/lit4.s\"");
#ifndef VERSION_US
__asm__(".include \"asm/data/game/stats.c.0/sdata.s\"");
#endif

void StatsReset(void) {
    int i;
    for (i = 0; i < 14; i++) {
        StatsResetStruct(&matchstats[i]);
        matchstats[i].unk4f8 = 0;
        matchstats[i].unk54c = 0;
        matchstats[i].unk554 = -100.0f;
        matchstats[i].unk550 = 0;
    }
}
__asm__(".include \"asm/fn/StatsResetStruct.s\"");
void StatsRestart(void) {
    StatsReset();
}

__asm__(".include \"asm/fn/StatsTick.s\"");
__asm__(".include \"asm/fn/StatsKillMade.s\"");
#ifdef VERSION_US110
__asm__(".include \"asm/fn/StatsBodyPartHit.s\"");
#else
void StatsBodyPartHit(int *chr_from, int *chr_to, int part) {
    switch (part) {
    case 0:
    case 1:
    case 2:
        if (chr_from) {
            StatsAdd(15, *chr_from, 1.0f);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (chr_from) {
            StatsAdd(16, *chr_from, 1.0f);
        }
        break;
    case 11:
        if (chr_from) {
            StatsAdd(13, *chr_from, 1.0f);
        }
        StatsAdd(27, *chr_to, 1.0f);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        if (chr_from) {
            StatsAdd(17, *chr_from, 1.0f);
        }
        break;
    }
}
__asm__("\t.pushsection .rodata,\"a\",@progbits\n\t.p2align 4\n\t.popsection\n");
#endif
int StatsGetMax(int stat, int count) {
    int bestidx = -1;
    float best = -1.0f;
    int i;
    for (i = 0; i < count; i++) {
        if (StatsGet(stat, i) > best) {
            bestidx = i;
            best = StatsGet(stat, i);
        }
    }
    return bestidx;
}
__asm__(".include \"asm/fn/StatsGetMin.s\"");
__asm__(".include \"asm/fn/StatsGetAverage.s\"");
__asm__(".include \"asm/fn/StatsCalc.s\"");
__asm__(".include \"asm/fn/StatsCalcMedals.s\"");

__asm__(".include \"asm/fn/StatsSet.s\"");
__asm__(".include \"asm/fn/StatsAdd.s\"");
__asm__(".include \"asm/fn/StatsGet.s\"");
__asm__(".include \"asm/fn/StatsGetGun.s\"");
__asm__(".include \"asm/fn/StatsGetChar.s\"");
__asm__(".include \"asm/fn/StatsSetGun.s\"");
__asm__(".include \"asm/fn/StatsAddGun.s\"");
__asm__(".include \"asm/fn/StatsSetChar.s\"");
__asm__(".include \"asm/fn/StatsAddChar.s\"");

__asm__(".include \"asm/fn/StatsLifeReset.s\"");
__asm__(".include \"asm/fn/StatsAddToLife.s\"");
__asm__(".include \"asm/fn/StatsGetOverallLifestats.s\"");
int StatsGetAward(int player, int slot) {
    if (player < 4 && slot < 3) {
        return awards[player][slot];
    }
    return 0;
}

int StatsGetNumAwards(int player) {
    int n = 0;
    int i;
    if (player < 4) {
        for (i = 0; i < 3; i++) {
            if (awards[player][i]) {
                n++;
            }
        }
    }
    return n;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

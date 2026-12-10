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

#define STATS_VALID_CHR(c) ((c) < 14 && ((curgameparms.gametype != 6 && curgameparms.gametype != 7 && !(curgameparms.flags & 0x20)) ? ((c) < lvnumplayers + numactivechars) : ((c) < 4)))

void StatsSet(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] = val;
    }
}

void StatsAdd(int stat, int chr, float val) {
    if (STATS_VALID_CHR(chr)) {
        matchstats[chr].vals[stat] += val;
    }
}

__asm__(".include \"asm/fn/StatsGet.s\"");
__asm__(".include \"asm/fn/StatsGetGun.s\"");
__asm__(".include \"asm/fn/StatsGetChar.s\"");

void StatsSetGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] = val;
    }
}

void StatsAddGun(int stat, int chr, int gun, float val) {
    if (STATS_VALID_CHR(chr) && gun < 33) {
        matchstats[chr].gunstats[gun][stat] += val;
    }
}

void StatsSetChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] = val;
    }
}

void StatsAddChar(int stat, int chr, int chr2, float val) {
    if (STATS_VALID_CHR(chr) && STATS_VALID_CHR(chr2)) {
        matchstats[chr].charstats[chr2][stat] += val;
    }
}

void StatsLifeReset(LifeStats *stats) {
    int i;
    stats->unk00[0] = 0;
    stats->unk00[1] = 0;
    stats->unk00[2] = 0;
    stats->unk00[3] = 0;
    stats->unk00[4] = 0;
    stats->unk00[5] = 0;
    stats->unk00[6] = 0;
    stats->unk00[7] = 0;
    stats->unk00[8] = 0;
    stats->unk00[9] = 0;
    stats->unk00[10] = 0;
    stats->unk00[11] = 0;
    stats->unk00[12] = 0;
    stats->unk00[13] = 0;
    stats->unk00[14] = 0;
    stats->unk00[15] = 0;
    for (i = 0; i < 34; i++) {
        stats->unk40[i] = 0;
    }
    stats->unk150 = 0;
    stats->unk154 = 0;
    stats->unk158 = 0;
    for (i = 0; i < 48; i++) {
        stats->unk15c[i] = 0;
    }
}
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

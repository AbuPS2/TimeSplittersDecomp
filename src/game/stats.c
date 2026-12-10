/* TimeSplitters (USA) v2.00, game/stats.c. */

extern int awards[4][3];
void StatsReset(void);

__asm__(".include \"asm/data/game/stats.c.0/data.s\"");
__asm__(".include \"asm/data/game/stats.c.0/rodata.s\"");
__asm__(".include \"asm/data/game/stats.c.0/lit4.s\"");
#ifndef VERSION_US
__asm__(".include \"asm/data/game/stats.c.0/sdata.s\"");
#endif

__asm__(".include \"asm/fn/StatsReset.s\"");
__asm__(".include \"asm/fn/StatsResetStruct.s\"");
void StatsRestart(void) {
    StatsReset();
}

__asm__(".include \"asm/fn/StatsTick.s\"");
__asm__(".include \"asm/fn/StatsKillMade.s\"");
__asm__(".include \"asm/fn/StatsBodyPartHit.s\"");
__asm__(".include \"asm/fn/StatsGetMax.s\"");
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

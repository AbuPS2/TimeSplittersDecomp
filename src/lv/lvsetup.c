/* TimeSplitters (USA) v2.00, lv/lvsetup.c. */

extern int lvlevelnum;
extern int curgameparms[];
extern int setup_prison[];
int lvGetGunComboNums(int a0);
void *lvGetARCADESetup(int level);
void *lvGetSTORYSetup(int level);
int lvGetRandomPad(int a0, int a1);
int lvGetPseudoRandomPadExtref(void);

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

__asm__(".include \"asm/fn/lvLevelSetPadNumbers.s\"");
__asm__(".include \"asm/fn/setupProp.s\"");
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

__asm__(".include \"asm/fn/lvGetOverseerBackSleepTime.s\"");
__asm__(".include \"asm/fn/lvInitStoryState.s\"");

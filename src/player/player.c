/* TimeSplitters (USA) v2.00, player/player.c. */

extern int autoaimskipframes;
extern int nexttestfrom;
extern int nexttestto;

void *memAlloc(int size, int flags);
void playerRestart(void);

__asm__(".include \"asm/data/player/player.c.0/data.s\"");
__asm__(".include \"asm/data/player/player.c.0/rodata.s\"");
__asm__(".include \"asm/data/player/player.c.0/lit4.s\"");
__asm__(".include \"asm/data/player/player.c.0/sdata.s\"");
#ifndef VERSION_US110
__asm__(".include \"asm/data/player/player.c.0/sbss.s\"");
#endif
__asm__(".include \"asm/data/player/player.c.0/bss.s\"");

void playerprintpos(void) {
}
__asm__(".include \"asm/fn/playerSetWindow.s\"");
__asm__(".include \"asm/fn/playerSetStartGun.s\"");
__asm__(".include \"asm/fn/playerSetStartPos.s\"");
__asm__(".include \"asm/fn/playerPreload.s\"");
__asm__(".include \"asm/fn/playerSetControls.s\"");
typedef struct {
    unsigned char pad0[292];
    int unk124;
    unsigned char pad128[340 - 296];
    int unk154;
    unsigned char pad158[820 - 344];
    void *unk334;
    unsigned char pad338[1820 - 824];
} PlayerPos;

extern PlayerPos *players;
extern int lvnumplayers;
void playerSetStartPos(void *p);

__asm__(".include \"asm/fn/playerRestart.s\"");
void playerReset(void) {
    int i;
    players = memAlloc((lvnumplayers * 1820 + 15) & 0xfffffff0, 1);
    for (i = 0; i < lvnumplayers; i++) {
        PlayerPos *p = &players[i];
        p->unk334 = memAlloc(1296, 1);
    }
    playerRestart();
}
__asm__(".include \"asm/fn/playerClearGuns.s\"");

void playerDirtyPosReset(void) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        PlayerPos *p = &players[i];
        playerSetStartPos(p);
        p->unk124 = 1;
        p->unk154 = 1;
    }
}
__asm__(".include \"asm/fn/playerRespawn.s\"");
__asm__(".include \"asm/fn/playerDeathMessage.s\"");
__asm__(".include \"asm/fn/playerDie.s\"");
__asm__(".include \"asm/fn/playerOnGroundDie.s\"");
__asm__(".include \"asm/fn/playerMessage.s\"");
void playerAutoAimRestart(void) {
#ifndef VERSION_US110
    autoaimskipframes = 0;
#endif
    nexttestfrom = 0;
    nexttestto = 0;
}
__asm__(".include \"asm/fn/playerAutoAimCalc.s\"");
__asm__(".include \"asm/fn/playerAutoAimTick.s\"");
__asm__(".include \"asm/fn/playerDeathView.s\"");
__asm__(".include \"asm/fn/playerTick.s\"");
void playerFrustrumGfx(void) {
}

void playerHitPosGfx(void) {
}

__asm__(".include \"asm/fn/testanims.s\"");
__asm__(".include \"asm/fn/playerselectanim.s\"");
void playerEnd(void) {
}

float anglediff(float a, float b) {
    float d = b - a;
    if (d < -180.0f) {
        return d + 360.0f;
    }
    if (d > 180.0f) {
        return d - 360.0f;
    }
    return d;
}
__asm__(".include \"asm/fn/debugtesthits.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

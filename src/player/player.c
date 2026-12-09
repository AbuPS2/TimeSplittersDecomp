/* TimeSplitters (USA) v2.00, player/player.c. */

__asm__(".include \"asm/data/player/player.c.0/data.s\"");
__asm__(".include \"asm/data/player/player.c.0/rodata.s\"");
__asm__(".include \"asm/data/player/player.c.0/lit4.s\"");
__asm__(".include \"asm/data/player/player.c.0/sdata.s\"");
__asm__(".include \"asm/data/player/player.c.0/sbss.s\"");
__asm__(".include \"asm/data/player/player.c.0/bss.s\"");

__asm__(".include \"asm/fn/playerprintpos.s\"");
__asm__(".include \"asm/fn/playerSetWindow.s\"");
__asm__(".include \"asm/fn/playerSetStartGun.s\"");
__asm__(".include \"asm/fn/playerSetStartPos.s\"");
__asm__(".include \"asm/fn/playerPreload.s\"");
__asm__(".include \"asm/fn/playerSetControls.s\"");
__asm__(".include \"asm/fn/playerRestart.s\"");
__asm__(".include \"asm/fn/playerReset.s\"");
__asm__(".include \"asm/fn/playerClearGuns.s\"");
__asm__(".include \"asm/fn/playerDirtyPosReset.s\"");
__asm__(".include \"asm/fn/playerRespawn.s\"");
__asm__(".include \"asm/fn/playerDeathMessage.s\"");
__asm__(".include \"asm/fn/playerDie.s\"");
__asm__(".include \"asm/fn/playerOnGroundDie.s\"");
__asm__(".include \"asm/fn/playerMessage.s\"");
__asm__(".include \"asm/fn/playerAutoAimRestart.s\"");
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

__asm__(".include \"asm/fn/anglediff.s\"");
__asm__(".include \"asm/fn/debugtesthits.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

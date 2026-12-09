/* TimeSplitters (USA) v2.00, boss/boss.c. */

__asm__(".include \"asm/data/boss/boss.c.0/data.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/rodata.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/sdata.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/sbss.s\"");
__asm__(".include \"asm/data/boss/boss.c.0/bss.s\"");

__asm__(".include \"asm/fn/bossCheckParm.s\"");
__asm__(".include \"asm/fn/bossIsNextParm.s\"");
__asm__(".include \"asm/fn/bossGetNextParm.s\"");
__asm__(".include \"asm/fn/bossMakeAll.s\"");
__asm__(".include \"asm/fn/sjeGsSetDefDBuff.s\"");
__asm__(".include \"asm/fn/sjeGsSetHalfOffset.s\"");
__asm__(".include \"asm/fn/sjeGsSwapDBuff.s\"");
__asm__(".include \"asm/fn/bossMake.s\"");
__asm__(".include \"asm/fn/bossDmaFromSpr.s\"");
void bossTurtleCpu(void) {
}

void bossTurtleGs(void) {
}

__asm__(".include \"asm/fn/bossMainLoop.s\"");
void bossScreenDump(void) {
}

__asm__(".include \"asm/fn/cpuMain.s\"");
__asm__(".include \"asm/fn/lockupalarm.s\"");
__asm__(".include \"asm/fn/gsMain.s\"");
__asm__(".include \"asm/fn/vblIntHandler.s\"");
__asm__(".include \"asm/fn/gsIntHandler.s\"");
__asm__(".include \"asm/fn/checkstring.s\"");
__asm__(".include \"asm/fn/main.s\"");
__asm__(".include \"asm/fn/clearvram.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

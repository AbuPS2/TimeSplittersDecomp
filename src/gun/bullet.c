/* TimeSplitters (USA) v2.00, gun/bullet.c. */

extern void *bullets;
void *memAlloc(int size, int align);
void bulletRestart(void);

__asm__(".include \"asm/data/gun/bullet.c.0/data.s\"");
__asm__(".include \"asm/data/gun/bullet.c.0/rodata.s\"");
__asm__(".include \"asm/data/gun/bullet.c.0/lit4.s\"");
__asm__(".include \"asm/data/gun/bullet.c.0/sbss.s\"");

__asm__(".include \"asm/fn/bulletRestart.s\"");
void bulletReset(void) {
    bullets = memAlloc(13808, 1);
    bulletRestart();
}
__asm__(".include \"asm/fn/disconnect.s\"");

__asm__(".include \"asm/fn/bulletGetGroupType.s\"");
__asm__(".include \"asm/fn/bulletTypeExplosive.s\"");

__asm__(".include \"asm/fn/addhead.s\"");
__asm__(".include \"asm/fn/addtail.s\"");
__asm__(".include \"asm/fn/bulletNew.s\"");
__asm__(".include \"asm/fn/bulletFree.s\"");
__asm__(".include \"asm/fn/updateProximityProps.s\"");
__asm__(".include \"asm/fn/bulletInitialiseStraightLineTest.s\"");
__asm__(".include \"asm/fn/bulletStraightLineTest.s\"");
__asm__(".include \"asm/fn/bulletNonStraightLineTest.s\"");
__asm__(".include \"asm/fn/bulletExplodeMines.s\"");
__asm__(".include \"asm/fn/bulletGetMinesAttachedToProp.s\"");
__asm__(".include \"asm/fn/bulletExplodeRemoteMine.s\"");
__asm__(".include \"asm/fn/ricochetsfx.s\"");
__asm__(".include \"asm/fn/bulletTick.s\"");
void bulletGfx(void) {
    int i;
    for (i = 0; i < 20; i++) {
    }
}

void bulletEnd(void) {
}

__asm__(".include \"asm/fn/bulletGetBulletColour.s\"");
__asm__(".include \"asm/fn/bulletGetClosest.s\"");
__asm__(".include \"asm/fn/bulletProcessGlasshits.s\"");
__asm__(".include \"asm/fn/bulletMakeAttachedMinesInvisible.s\"");

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");

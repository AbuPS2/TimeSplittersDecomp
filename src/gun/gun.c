/* TimeSplitters (USA) v2.00, gun/gun.c. */

typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} GunFlashOb;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
} GunFlashInfo;

typedef struct {
    unsigned char pad0[64];
    GunFlashInfo *info;
} GunFlashChr;

typedef struct { unsigned char pad[484]; int x484; } GunHand;
void gunRestart(void);

__asm__(".include \"asm/data/gun/gun.c.0/data.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/rodata.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/lit4.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/sdata.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/bss.s\"");

__asm__(".include \"asm/fn/gunSetAmmoToMax.s\"");
__asm__(".include \"asm/fn/gunPreload.s\"");
void gunRestart(void) {
}

void gunReset(void) {
    gunRestart();
}

__asm__(".include \"asm/fn/getnextcombo.s\"");
__asm__(".include \"asm/fn/getmostpowerfulcombo.s\"");
__asm__(".include \"asm/fn/getprevcombo.s\"");
__asm__(".include \"asm/fn/changeToComboWithAmmo.s\"");
__asm__(".include \"asm/fn/gunReloadCore.s\"");
__asm__(".include \"asm/fn/gunReload.s\"");
__asm__(".include \"asm/fn/gunFireSfx.s\"");
__asm__(".include \"asm/fn/fireCartridges.s\"");
void chrMuzzleFlash(GunFlashChr *c) {
    c->info->ob->flags |= 1;
}
__asm__(".include \"asm/fn/playerFireShots.s\"");
__asm__(".include \"asm/fn/gunPlayerFire.s\"");
__asm__(".include \"asm/fn/gunChrFire.s\"");
__asm__(".include \"asm/fn/gunRemoteFire.s\"");
__asm__(".include \"asm/fn/npcThrowGrenade.s\"");
__asm__(".include \"asm/fn/gunGetBulletType.s\"");
__asm__(".include \"asm/fn/gunFire.s\"");
__asm__(".include \"asm/fn/resetPlayerGunReload.s\"");
__asm__(".include \"asm/fn/resetPlayerGun.s\"");
__asm__(".include \"asm/fn/gunUpdateParts.s\"");
__asm__(".include \"asm/fn/updateShotgunReload.s\"");
__asm__(".include \"asm/fn/updateFuse.s\"");
__asm__(".include \"asm/fn/gunSetPlayerZoom.s\"");
__asm__(".include \"asm/fn/gunUpdate.s\"");
__asm__(".include \"asm/fn/gunCreatePlayerGun.s\"");
__asm__(".include \"asm/fn/gunIsLeftGunVisible.s\"");
__asm__(".include \"asm/fn/gunDetonateRemoteMines.s\"");
__asm__(".include \"asm/fn/gunChrMuzzleOff.s\"");
__asm__(".include \"asm/fn/gunChrUpdate.s\"");
__asm__(".include \"asm/fn/gunTick.s\"");
__asm__(".include \"asm/fn/chrgunTick.s\"");
__asm__(".include \"asm/fn/gunGfx.s\"");
void gunEnd(void) {
}

__asm__(".include \"asm/fn/gunAddAmmo.s\"");
__asm__(".include \"asm/fn/gunGetGunAmmo.s\"");
__asm__(".include \"asm/fn/gunShouldSwitchTo.s\"");
__asm__(".include \"asm/fn/gunPickedUpAmmo.s\"");
__asm__(".include \"asm/fn/gunShouldSwitchToOnPickup.s\"");
void gunDebugPrintStats(void) {
}

__asm__(".include \"asm/fn/gunShouldKeepWithNoAmmo.s\"");
__asm__(".include \"asm/fn/gunCanDetonateMines.s\"");
int gunLeftHandAble(GunHand *g) {
    return g->x484 == 0;
}

__asm__(".include \"asm/fn/gunRightHandAble.s\"");
__asm__(".include \"asm/fn/gunLeftHandActive.s\"");
__asm__(".include \"asm/fn/gunRightHandActive.s\"");
__asm__(".include \"asm/fn/gunBothHandsActive.s\"");
__asm__(".include \"asm/fn/gunIsPunching.s\"");
__asm__(".include \"asm/fn/gunDoesAutoAim.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

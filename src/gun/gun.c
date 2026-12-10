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
    unsigned char pad44[40];
} GunFlashChr;

typedef struct {
    unsigned char pad0[268];
    GunFlashChr left;
    GunFlashChr right;
    unsigned char pad1bc[4544 - 484];
    int mines[20];
} GunChr;

typedef struct {
    unsigned char pad0[352];
    GunChr *chr;
} GunProp;

typedef struct {
    short unk0;
    short left;
    short right;
    short unk6;
} GunCombo;

typedef struct {
    unsigned char pad0[260];
    int type;
    unsigned char pad108[484 - 264];
    int x484;
} GunHand;

extern unsigned int curgameparms[];
extern GunCombo guncombos[];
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
void gunChrMuzzleOff(GunProp *p, int hand) {
    GunChr *chr = p->chr;
    GunFlashChr *gh = hand ? &chr->left : &chr->right;
    if (gh->info != 0) {
        gh->info->ob->flags &= ~3;
    }
}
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

int gunShouldKeepWithNoAmmo(GunChr *chr, int type) {
    int i;
    if (type == 19) {
        for (i = 0; i < 20; i++) {
            if (chr->mines[i] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

int gunCanDetonateMines(GunChr *chr) {
    int i;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            return 1;
        }
    }
    return 0;
}

int gunLeftHandAble(GunHand *g) {
    return g->x484 == 0;
}

int gunRightHandAble(GunHand *g);
int gunLeftHandActive(GunHand *g);
int gunRightHandActive(GunHand *g);

__asm__(".include \"asm/fn/gunRightHandAble.s\"");
__asm__(".include \"asm/fn/gunLeftHandActive.s\"");
__asm__(".include \"asm/fn/gunRightHandActive.s\"");

int gunBothHandsActive(GunHand *g) {
    int left = gunLeftHandActive(g);
    int right = gunRightHandActive(g);
    return left && right;
}

__asm__(".include \"asm/fn/gunIsPunching.s\"");

int gunDoesAutoAim(GunHand *g) {
    if (g != 0 && (g->type == 6 || g->type == 17)) {
        return 0;
    }
    return 1;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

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
    int type;
    int clip[15];
    GunFlashInfo *info;
    unsigned char pad44[40];
} GunFlashChr;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int unk108;
    GunFlashChr left;
    GunFlashChr right;
    unsigned char pad1e4[620 - 484];
    int ammo[34];
    unsigned char pad2f4[4544 - 756];
    int mines[20];
} GunChr;

typedef struct {
    unsigned char pad0[268];
    float fov1;
    float fov2;
} GunZoomPlayer;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[352 - 36];
    GunChr *chr;
} GunProp;

typedef struct {
#ifdef VERSION_US110
    int unk0;
    int left;
    int right;
    int unk6;
#else
    short unk0;
    short left;
    short right;
    short unk6;
#endif
} GunCombo;

typedef struct {
    int chr;
    unsigned char pad4[168];
    int *unkac;
    unsigned char padb0[260 - 176];
    int type;
    unsigned char pad108[484 - 264];
    int x484;
} GunHand;

typedef struct {
    unsigned char pad0[612];
    GunProp *prop;
    unsigned char pad268[756 - 616];
    int unk2f4;
    unsigned char pad2f8[1820 - 760];
} GunPlayer;

typedef struct {
    unsigned char pad0[384];
    GunProp *prop;
} GunCurrentPlayer;

typedef struct {
    unsigned char pad0[3020];
    void *gun;
    unsigned char padbd0[4624 - 3024];
} GunChrEntry;

typedef struct {
    int max;
    int pad4;
} AmmoInfo;

typedef struct {
    unsigned char pad0[16];
    int ammotype;
    int clipsize;
    unsigned char pad18[20];
    float fov1;
    float fov2;
    int bullettype;
    unsigned char pad38[400 - 56];
} GunInfo;

extern GunInfo guns[];
extern AmmoInfo ammoinfo[];
extern int numactivechars;
extern GunCurrentPlayer *currentplayer;
extern GunChrEntry *chrinfo;

extern int lvnumplayers;
extern GunPlayer *players;
extern unsigned int curgameparms[];
extern GunCombo guncombos[];
void gunRestart(void);
int getmostpowerfulcombo(GunHand *g);
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
int gunShouldSwitchTo(GunHand *g, int idx);
int gunLeftHandAble(GunHand *g);
int gunGetGunAmmo(GunChr *chr, int ammotype);
void enemyGunUpdate(void *gun);
void bulletExplodeRemoteMine(int mine);
void soundStart(int sfx, int a1);
void changeToComboWithAmmo(GunHand *g);

__asm__(".include \"asm/data/gun/gun.c.0/data.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/rodata.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/lit4.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/sdata.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/bss.s\"");

void gunSetAmmoToMax(GunChr *chr, int combo) {
    if (guncombos[combo].left >= 0 && guncombos[combo].left < 30) {
        int ammotype = guns[guncombos[combo].left].ammotype;
        chr->ammo[ammotype] = ammoinfo[ammotype].max;
    }
    if (guncombos[combo].right >= 0 && guncombos[combo].right < 30) {
        int ammotype = guns[guncombos[combo].right].ammotype;
        chr->ammo[ammotype] = ammoinfo[ammotype].max;
    }
}
__asm__(".include \"asm/fn/gunPreload.s\"");
void gunRestart(void) {
}

void gunReset(void) {
    gunRestart();
}

__asm__(".include \"asm/fn/getnextcombo.s\"");
int getmostpowerfulcombo(GunHand *g) {
    int best = 0;
    int bestscore = 100;
    int i;
    for (i = 0; i < 33; i++) {
        if (guncombos[i].unk0 < bestscore && gunShouldSwitchTo(g, i)) {
            bestscore = guncombos[i].unk0;
            best = i;
        }
    }
    return best;
}
__asm__(".include \"asm/fn/getprevcombo.s\"");
void changeToComboWithAmmo(GunHand *g) {
    if (!gunShouldKeepWithNoAmmo((GunChr *)g, g->type)) {
        if (getmostpowerfulcombo(g) != g->type) {
            g->type = getmostpowerfulcombo(g);
        } else {
            g->type = 0;
        }
    }
}
int gunReloadCore(GunChr *chr, GunFlashChr *hand) {
    int ammotype = guns[hand->type].ammotype;
    int total = chr->ammo[ammotype];
    int clipsize;
    if (total == 0) {
        return 0;
    }
    clipsize = guns[hand->type].clipsize;
    if (clipsize <= 0) {
        return 0;
    } else {
        int cur = hand->clip[ammotype];
        int add = clipsize - cur;
        if (total < add) {
            add = total;
        }
        hand->clip[ammotype] = cur + add;
        chr->ammo[ammotype] -= add;
        return add;
    }
}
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
int gunGetBulletType(GunHand *g) {
    return guns[g->unkac[0]].bullettype;
}
__asm__(".include \"asm/fn/gunFire.s\"");
__asm__(".include \"asm/fn/resetPlayerGunReload.s\"");
__asm__(".include \"asm/fn/resetPlayerGun.s\"");
__asm__(".include \"asm/fn/gunUpdateParts.s\"");
__asm__(".include \"asm/fn/updateShotgunReload.s\"");
__asm__(".include \"asm/fn/updateFuse.s\"");
void gunSetPlayerZoom(GunZoomPlayer *chr, int id) {
    GunInfo *g = &guns[id];
    chr->fov1 = g->fov1;
    chr->fov2 = g->fov2;
}
__asm__(".include \"asm/fn/gunUpdate.s\"");
__asm__(".include \"asm/fn/gunCreatePlayerGun.s\"");
__asm__(".include \"asm/fn/gunIsLeftGunVisible.s\"");

void gunDetonateRemoteMines(GunChr *chr) {
    int i;
    int det = 0;
    for (i = 0; i < 20; i++) {
        if (chr->mines[i] != 0) {
            bulletExplodeRemoteMine(chr->mines[i]);
            chr->mines[i] = 0;
            det = 1;
        }
    }
    if (det) {
        soundStart(195, 0);
    }
    if (chr->ammo[11] <= 0) {
        changeToComboWithAmmo((GunHand *)chr);
    }
}
void gunChrMuzzleOff(GunProp *p, int hand) {
    GunChr *chr = p->chr;
    GunFlashChr *gh = hand ? &chr->left : &chr->right;
    if (gh->info != 0) {
        gh->info->ob->flags &= ~3;
    }
}
__asm__(".include \"asm/fn/gunChrUpdate.s\"");
__asm__(".include \"asm/fn/gunTick.s\"");
void chrgunTick(void) {
    int i;
    for (i = lvnumplayers; i < lvnumplayers + numactivechars; i++) {
        enemyGunUpdate(chrinfo[i].gun);
    }
}
__asm__(".include \"asm/fn/gunGfx.s\"");
void gunEnd(void) {
}

void gunAddAmmo(GunChr *chr, int ammotype, int amount) {
    int in_gun = gunGetGunAmmo(chr, ammotype);
    int max_ammo;
    chr->ammo[ammotype] += amount;
    max_ammo = ammoinfo[ammotype].max;
    if (chr->ammo[ammotype] + in_gun > max_ammo) {
        chr->ammo[ammotype] = max_ammo - in_gun;
    }
}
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

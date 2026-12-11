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
    unsigned char pad0[24];
    int *prefs;
} GunSwitchPlayer;

typedef struct {
    unsigned char pad0[356];
    GunSwitchPlayer *player;
} GunSwitchProp;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int unk108;
    GunFlashChr left;
    GunFlashChr right;
    unsigned char pad1e4[620 - 484];
    int ammo[34];
    unsigned char pad2f4[3020 - 756];
    GunSwitchProp *prop;
    unsigned char padbd0[4544 - 3024];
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
#ifdef VERSION_US_1_1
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
    int index;
    unsigned char pad4[256];
    float viewFov;
    unsigned char pad108[120];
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
    unsigned char pad0[44];
    int shot;
    int alternateShot;
    int echo;
    unsigned char pad38[80];
} GunHandInfo;

typedef struct {
    unsigned char pad0[52];
    GunHandInfo left;
    GunHandInfo right;
    unsigned char pad144[76];
} GunSoundInfo;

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
extern GunSoundInfo gunSoundInfo[] __asm__("guns");
extern AmmoInfo ammoinfo[];
extern int numactivechars;
extern GunCurrentPlayer *currentplayer;
extern GunChrEntry *chrinfo;

extern int lvnumplayers;
extern GunPlayer *players;
extern unsigned int curgameparms[];
extern unsigned int unlockedcheats;
extern unsigned int selectedcheats;
extern unsigned int allowedcheats;
extern int updateframesi;
extern GunCombo guncombos[];
void gunRestart(void);
int getmostpowerfulcombo(GunHand *g);
int gunShouldKeepWithNoAmmo(GunChr *chr, int type);
int gunShouldSwitchTo(GunHand *g, int idx);
int gunLeftHandAble(GunHand *g);
int gunGetGunAmmo(GunChr *chr, int ammotype);
void enemyGunUpdate(void *gun);
void bulletExplodeRemoteMine(int mine);
int soundStart(int sfx, float *position);
int soundDelayStartEx(int sfx, float *pos, int volume, int delay);
void changeToComboWithAmmo(GunHand *g);

__asm__(".include \"asm/data/gun/gun.c.0/data.s\"");
__asm__(".include \"asm/data/gun/gun.c.0/rodata.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0000_007c.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0000_0080.s\"");
#endif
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
void gunFireSfx(GunFlashChr *hand, int right, float *position) {
    GunHandInfo *info;
    int shot;
    int echo;

    if (right == 0) {
        info = &gunSoundInfo[hand->type].left;
    } else {
        info = &gunSoundInfo[hand->type].right;
    }
    shot = (allowedcheats & selectedcheats & unlockedcheats & 0x20)
        ? info->alternateShot : info->shot;
    echo = info->echo;
    if (updateframesi > 0) {
        if (shot >= 0) {
            soundStart(shot, position);
        }
        if (echo >= 0) {
            soundDelayStartEx(echo, position, 40, 0);
        }
    }
}
__asm__(".include \"asm/fn/fireCartridges.s\"");
void chrMuzzleFlash(GunFlashChr *c) {
    c->info->ob->flags |= 1;
}
__asm__(".include \"asm/fn/playerFireShots.s\"");
__asm__(".include \"asm/fn/gunPlayerFire.s\"");
__asm__(".include \"asm/fn/gunChrFire.s\"");
__asm__(".include \"asm/fn/gunRemoteFire.s\"");
typedef struct {
    unsigned char pad0[24];
    int mtxidx;
} GunThrowPart;

typedef struct {
    unsigned char pad0[4];
    float (*mtxs)[16];
    unsigned char pad8[84];
    GunThrowPart *part;
} GunThrowOb;

typedef struct {
    unsigned char pad0[16];
    int flags;
    unsigned char pad14[12];
    GunThrowOb *ob;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[16];
    float ry;
    unsigned char pad50[352 - 80];
    int *chr;
} GunThrowProp;

typedef struct {
    int type;
    unsigned char pad4[68];
    float pos[3];
    unsigned char pad54[28];
} GunShot;

void matrixTransRotY(float *m, float tx, float ty, float tz, float ry);
void sceVu0MulMatrix(float *dst, float *m1, float *m2);
void gunFire(GunThrowProp *p, GunShot *shot, int a, int b, float *dir, int c, int d, int e);
float sqrtf(float x);

void npcThrowGrenade(GunThrowProp *p, float *dir, GunThrowProp *target) {
    GunShot shot;
    float res[16];
    float rot[16];
    int *chr = p->chr;
    float dx;
    float dy;
    float dz;
    float scale;
    shot.type = 13;
    if (!(p->flags & 0x80) && (p->flags & 0x0f000000)) {
        matrixTransRotY(rot, p->pos[0], p->pos[1], p->pos[2], p->ry * 3.1415927f / 180.0f);
        sceVu0MulMatrix(res, rot, p->ob->mtxs[p->ob->part->mtxidx]);
        shot.pos[0] = res[12];
        shot.pos[1] = res[13];
        shot.pos[2] = res[14];
        dx = target->pos[0] - res[12];
        dy = target->pos[1] - res[13];
        dz = target->pos[2] - res[14];
        scale = (sqrtf(dx * dx + dy * dy + dz * dz) - 6.5f) / 62.0f + 0.2f;
        dir[0] *= scale;
        dir[1] *= scale;
        dir[2] *= scale;
        gunFire(p, &shot, 0, 0, dir, 2, *chr, 1);
    }
}
#if defined(VERSION_US_1_1)
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0084_01b0.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0088_01cc.s\"");
#else
__asm__(".include \"asm/data/gun/gun.c.0/lit4.0088_01b8.s\"");
#endif
int gunGetBulletType(GunHand *g) {
    return guns[g->unkac[0]].bullettype;
}
__asm__(".include \"asm/fn/gunFire.s\"");
typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[36];
    int unk48;
    int unk4c;
    unsigned char pad50[8];
    int unk58;
} ResetGunSub;

typedef struct {
    int unk0;
    int unk4;
    unsigned char pad8[4];
    ResetGunSub *unkc;
    unsigned char pad10[44];
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    unsigned char pad68[12];
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    unsigned char pada8[16];
    int unkb8;
    int unkbc;
} ResetGun;

typedef struct {
    unsigned char pad0[68];
    int unk44;
} ResetGunOwner;

void resetPlayerGunReload(ResetGun *g, GunFlashChr *c) {
    int type = c->type;
    g->unk80 = 0;
    g->unk84 = 0;
    if (type == 11 || type == 13) {
        g->unk54 = 0;
        g->unk58 = 0;
    }
    g->unkb8 = 0;
    if (c->type == 11 || c->type == 13) {
        int clip = c->clip[guns[c->type].ammotype];
        int i;
        if (clip > 0) {
            g->unkc->ob->flags = 2;
        }
        for (i = 0; i < clip - 1; i++) {
            g->unkc->ob->flags |= (256 >> i);
        }
    }
    g->unka4 = 0;
    g->unk98 = -1;
    g->unka0 = 0;
}

void resetPlayerGun(ResetGun *g, ResetGunOwner *p) {
    ResetGunSub *sub;
    g->unk4 = 0;
    sub = g->unkc;
    g->unk44 = 0;
    g->unk48 = 0;
    g->unk4c = 0;
    g->unk3c = 0;
    g->unk40 = 0;
    sub->unk48 = 0;
    sub->unk4c = 0;
    sub->unk58 = 0;
    g->unk50 = 0;
    g->unk5c = 0;
    g->unk60 = 0;
    g->unk64 = 0;
    g->unk74 = 0;
    g->unk78 = 0;
    g->unk7c = 0;
    g->unk88 = 0;
    g->unk54 = 0;
    g->unk58 = 0;
    g->unk8c = 0;
    g->unk90 = 0;
    g->unkbc = 0;
    g->unk0 = 5;
    g->unk9c = 1;
    resetPlayerGunReload(g, (GunFlashChr *)p);
    g->unk94 = 1000;
    p->unk44 = 1000;
}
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
int gunIsLeftGunVisible(GunFlashChr *hand) {
    GunChr *chr = currentplayer->prop->chr;
    if (gunLeftHandAble((GunHand *)chr) && hand->type != 0 && chr->right.type == guncombos[chr->combo].right) {
        return 1;
    }
    return 0;
}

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
int dlSetBlend(int mode);
int dlSetZB(int mode);
int dlSetDitherMatrix(int mode);
void propGfxRoom(int room, int pass);

void gunGfx(void) {
    int depthMode;
    int dither;

    if (currentplayer->viewFov < 13.5f) {
        return;
    }
#ifdef VERSION_US_1_1
    dlSetBlend(1);
#else
    dlSetBlend(0);
#endif
    depthMode = dlSetZB(1);
    dither = dlSetDitherMatrix(1);
    propGfxRoom(currentplayer->index + 201, 0);
    dlSetZB(3);
    propGfxRoom(currentplayer->index + 201, 0);
#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    dlSetZB(2);
    dlSetDitherMatrix(2);
    propGfxRoom(currentplayer->index + 201, 1);
    dlSetZB(depthMode);
    dlSetDitherMatrix(dither);
}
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
int gunShouldSwitchToOnPickup(GunChr *chr, int combo) {
    GunSwitchPlayer *player = chr->prop->player;
    int autoswitch = 0;
    if (player == 0) {
        return guncombos[combo].unk0 <= guncombos[chr->combo].unk0;
    } else {
        if (player->prefs != 0) {
            autoswitch = player->prefs[22];
        }
        switch (autoswitch) {
        case 0:
            return gunShouldSwitchTo((GunHand *)chr, combo);
        case 1:
            return 0;
        case 2:
            if (guncombos[chr->combo].unk0 < guncombos[combo].unk0) {
                return 0;
            }
            return gunShouldSwitchTo((GunHand *)chr, combo);
        }
    }
    return 0;
}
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

int gunRightHandAble(GunHand *g) {
    if (g->x484 != 0 && (curgameparms[20] & 0x800)) {
        return 0;
    }
    return 1;
}

int gunLeftHandActive(GunHand *g) {
    if (gunLeftHandAble(g) && guncombos[g->type].left != -1) {
        return 1;
    }
    return 0;
}
int gunRightHandActive(GunHand *g) {
    if (gunRightHandAble(g) && guncombos[g->type].right != -1) {
        return 1;
    }
    return 0;
}

int gunBothHandsActive(GunHand *g) {
    int left = gunLeftHandActive(g);
    int right = gunRightHandActive(g);
    return left && right;
}

int gunIsPunching(GunHand *g) {
    if (g != 0 && g->chr < lvnumplayers) {
        GunPlayer *p = &players[g->chr];
        if (g->type == 0 && p->prop != 0 && p->unk2f4 != 0 && (p->prop->ob->flags & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

int gunDoesAutoAim(GunHand *g) {
    if (g != 0 && (g->type == 6 || g->type == 17)) {
        return 0;
    }
    return 1;
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

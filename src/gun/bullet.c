/* TimeSplitters (USA) v2.00, gun/bullet.c. */

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} BulletOb;

typedef struct {
    unsigned char pad0[32];
    void *ob;
} BulletRoomProp;

typedef struct {
    unsigned char pad0[352];
    int *chr;
} BulletOwnerProp;

typedef struct {
    int type;
    int next;
    int prev;
    unsigned char padC[12];
    float pos[3];
    unsigned char pad24[12];
    float dir[3];
    unsigned char pad3c[20];
    float f80;
    float v84[3];
    BulletOb *ob96;
    int room;
    int unk104;
    int unk108;
    int unk112;
    int unk116;
    unsigned char pad78[20];
    BulletOb *ob140;
    BulletOb *ob144;
    int pad94;
    int unk152;
    int pad9c;
    float v160[3];
    float v172[3];
    void *hitprop;
    int hitres;
    int unk192;
    int unk196;
    int unk200;
    int unk204;
    int unk208;
    unsigned char padd4[8];
    BulletOwnerProp *owner;
    void *attachprop;
    unsigned char padE4[48];
} Bullet;

extern int glasshitreverse;
void StatsAdd(int stat, int chr, float val);
void bgProcessGlasshits(int type, void *a1, float val, float *pos);

extern BulletRoomProp **roomprops;
void *obGetLastHitInst(int *part, int *chunk, int *poly);
int obInstLineTest(void *ob, float *a, float *b, int flag, float *out1, float *out2);
void obConfirmLastHitInst(void);
void obSetLastHitInst(void *inst, int part, int chunk, int poly);

extern Bullet *bullets;
extern int bullethead[2];
extern int bullettail[2];
void *memAlloc(int size, int align);
void bulletRestart(void);
void disconnect(int idx, int group);
int bulletGetGroupType(int type);
void addhead(int idx, int group);
void addtail(int idx, int group);
unsigned int newrnd(void);
void soundDelayStartEx(int sfx, float *pos, int delay, int a3);
extern int *ricochetsoundarrays[];

__asm__(".include \"asm/data/gun/bullet.c.0/data.s\"");
__asm__(".include \"asm/data/gun/bullet.c.0/rodata.s\"");
__asm__(".include \"asm/data/gun/bullet.c.0/lit4.s\"");
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(".include \"asm/data/gun/bullet.c.0/sdata.s\"");
#endif
__asm__(".include \"asm/data/gun/bullet.c.0/sbss.s\"");

void bulletRestart(void) {
    int i;
    for (i = 0; i < 50; i++) {
        bullets[i].type = 0;
        bullets[i].ob96 = 0;
        bullets[i].ob144 = 0;
        bullets[i].ob140 = 0;
        bullets[i].unk112 = 0;
        bullets[i].unk116 = 0;
        bullets[i].unk204 = 0;
        bullets[i].unk208 = 0;
        bullets[i].next = i + 1;
        bullets[i].prev = i - 1;
        bullets[i].unk108 = -1;
    }
    bullethead[0] = 0;
    bullettail[0] = 19;
    bullets[bullethead[0]].prev = -1;
    bullets[bullettail[0]].next = -1;
    bullethead[1] = 20;
    bullettail[1] = 49;
    bullets[bullethead[1]].prev = -1;
    bullets[bullettail[1]].next = -1;
}
void bulletReset(void) {
    bullets = memAlloc(13808, 1);
    bulletRestart();
}
__asm__(".include \"asm/fn/disconnect.s\"");

int bulletGetGroupType(int type) {
    if (type < 17) {
        if (type >= 14) {
            return 1;
        }
    }
    return 0;
}
int bulletTypeExplosive(int type) {
    if (type < 19) {
        if (type >= 8) {
            return 1;
        }
    }
    return 0;
}

void addhead(int idx, int group) {
    Bullet *b = &bullets[idx];
    bullets[bullethead[group]].prev = idx;
    b->next = bullethead[group];
    b->prev = -1;
    bullethead[group] = idx;
}

void addtail(int idx, int group) {
    Bullet *b = &bullets[idx];
    bullets[bullettail[group]].next = idx;
    b->next = -1;
    b->prev = bullettail[group];
    bullettail[group] = idx;
}

Bullet *bulletNew(int type) {
    int group = bulletGetGroupType(type);
    int idx = bullettail[group];
    disconnect(idx, group);
    addhead(idx, group);
    return &bullets[idx];
}

void bulletFree(Bullet *b) {
    int idx = b - bullets;
    int group = bulletGetGroupType(b->type);
    b->type = 0;
    disconnect(idx, group);
    addtail(idx, group);
}
__asm__(".include \"asm/fn/updateProximityProps.s\"");
void bulletInitialiseStraightLineTest(Bullet *b, int a1) {
    int part, chunk, poly;
    void *lastinst = obGetLastHitInst(&part, &chunk, &poly);
    if (obInstLineTest(roomprops[b->room]->ob, b->pos, b->dir, 1, b->v160, b->v172)) {
        b->hitprop = roomprops[b->room];
        obConfirmLastHitInst();
        b->hitres = (int)obGetLastHitInst(&b->unk192, &b->unk196, &b->unk200);
        obSetLastHitInst(lastinst, part, chunk, poly);
    } else {
        b->hitprop = 0;
    }
}
__asm__(".include \"asm/fn/bulletStraightLineTest.s\"");
__asm__(".include \"asm/fn/bulletNonStraightLineTest.s\"");
__asm__(".include \"asm/fn/bulletExplodeMines.s\"");
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c) {
    int i;
    *a = 0;
    *b = 0;
    *c = 0;
    for (i = 20; i < 50; i++) {
        Bullet *bul = &bullets[i];
        if (bul->type != 0 && bul->attachprop == prop) {
            switch (bul->type) {
            case 16:
                (*a)++;
                break;
            case 14:
                (*b)++;
                break;
            case 15:
                (*c)++;
                break;
            }
        }
    }
}
__asm__(".include \"asm/fn/bulletExplodeRemoteMine.s\"");
void ricochetsfx(int type, float *pos) {
    int *sounds = ricochetsoundarrays[type];
    unsigned int len = 0;
    while (sounds[len] != 0) {
        len++;
    }
    soundDelayStartEx(sounds[newrnd() % len], pos, type ? 5 : 15, 0);
}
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
void bulletProcessGlasshits(Bullet *b, void *a1) {
    float f = b->f80;
    switch (b->type) {
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        f = 1.0f;
        break;
    }
    if (glasshitreverse != 0) {
        b->unk152 = 0;
    }
    if (b->unk108 >= 0 && b->unk104 == 1 && b->owner != 0) {
        StatsAdd(32, b->owner->chr[0], 1.0f);
    }
    bgProcessGlasshits(b->type, a1, f, b->v84);
}
void bulletMakeAttachedMinesInvisible(void *prop) {
    int i;
    for (i = 20; i < 50; i++) {
        Bullet *b = &bullets[i];
        if (b->type != 0) {
            if (b->attachprop == prop) {
                if (b->ob96 != 0) {
                    b->ob96->flags &= ~1U;
                }
                if (b->ob140 != 0) {
                    b->ob140->flags &= ~1U;
                }
                if (b->ob144 != 0) {
                    b->ob144->flags &= ~1U;
                }
            } else {
                if (b->ob96 != 0) {
                    b->ob96->flags |= 1U;
                }
                if (b->ob140 != 0) {
                    b->ob140->flags |= 1U;
                }
                if (b->ob144 != 0) {
                    b->ob144->flags |= 1U;
                }
            }
        }
    }
}

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");

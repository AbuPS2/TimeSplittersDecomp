/* TimeSplitters (USA) v2.00, gun/bullet.c. */

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} BulletOb;

typedef struct {
    int type;
    int next;
    int prev;
    unsigned char padC[84];
    BulletOb *ob96;
    unsigned char pad64[40];
    BulletOb *ob140;
    BulletOb *ob144;
    unsigned char pad94[76];
    void *attachprop;
    unsigned char padE4[48];
} Bullet;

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
#if defined(VERSION_US110) || defined(VERSION_EU)
__asm__(".include \"asm/data/gun/bullet.c.0/sdata.s\"");
#endif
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
__asm__(".include \"asm/fn/bulletInitialiseStraightLineTest.s\"");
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
__asm__(".include \"asm/fn/bulletProcessGlasshits.s\"");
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

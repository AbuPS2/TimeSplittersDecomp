/* TimeSplitters (USA) v2.00, chr/chr.c. */

typedef unsigned char u8;

typedef struct {
    u8 pad[40];
    float scale;
} ChrDef;

extern int restart;
extern int lvlevelnum;
typedef struct {
    unsigned char pad0[24];
    int team;
    int unk1c;
    short losses[2296];
} ChrLossEntry;

extern int chrinfo;
extern int curgameparms[];
extern int lvnumplayers;
extern int numactivechars;
extern ChrDef chrs[];
extern int s_LastHitPart__003afa2c;
extern int s_PossibleLastHitPart__003afa30;

void *memset(void *dst, int c, unsigned int n);
void *memAlloc(int size, int align);

__asm__(".include \"asm/data/chr/chr.c.0/data.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/rodata.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/lit4.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/sdata.s\"");

void chrReset(void);
void chrRestart(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    memset((void *)chrinfo, 0, n * 4624);
}
void chrReset(void) {
    int n = (lvlevelnum == 102) ? 4 : 108;
    chrinfo = (int)memAlloc(n * 4624, 1);
    chrRestart();
}
void chrEnd(void) {
    if (!restart) {
        chrinfo = 0;
    }
}

void chrConfirmLastHitPart(void) {
    s_LastHitPart__003afa2c = s_PossibleLastHitPart__003afa30;
}

int chrGetLastHitPart(void) {
    return s_LastHitPart__003afa2c;
}

void chrSetLastHitPart(int part) {
    s_LastHitPart__003afa2c = part;
}

__asm__(".include \"asm/fn/chrAddFloorMoveToPos.s\"");
__asm__(".include \"asm/fn/FindBestBonePos.s\"");
__asm__(".include \"asm/fn/FindPartCenterPos.s\"");
__asm__(".include \"asm/fn/InitialiseChrBoundingBoxData.s\"");
__asm__(".include \"asm/fn/chrLineTestChr.s\"");
__asm__(".include \"asm/fn/chrSwipeTestChr.s\"");
__asm__(".include \"asm/fn/chrNew.s\"");
__asm__(".include \"asm/fn/chrRespawn.s\"");
__asm__(".include \"asm/fn/chrGetChrHeadPropUse.s\"");
__asm__(".include \"asm/fn/chrGetChrHeadProp.s\"");
__asm__(".include \"asm/fn/chrSelectTeam.s\"");
__asm__(".include \"asm/fn/chrPreload.s\"");

void chrResetAmmo(u8 *chr) {
    memset(chr + 620, 0, 60);
}

__asm__(".include \"asm/fn/chrClearGuns.s\"");
__asm__(".include \"asm/fn/chrSelectDeathAnim.s\"");
__asm__(".include \"asm/fn/updateTeamFlags.s\"");
int chrCountKills(ChrLossEntry *c) {
    int sum = 0;
    int i;
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        if (((ChrLossEntry *)chrinfo)[i].team != c->team) {
            sum += c->losses[i];
        }
    }
    if (curgameparms[20] & 0x10) {
        for (i = 0; i < lvnumplayers + numactivechars; i++) {
            sum -= ((ChrLossEntry *)chrinfo)[i].losses[*(int *)c];
        }
    }
    return sum;
}
int chrCountLosses(int *c) {
    int total = lvnumplayers + numactivechars;
    int sum = 0;
    int i;
    for (i = 0; i < total; i++) {
        sum += ((ChrLossEntry *)chrinfo)[i].losses[*c];
    }
    return sum;
}
__asm__(".include \"asm/fn/teamGetScore.s\"");
__asm__(".include \"asm/fn/chrGetScore.s\"");
float chrGetScale(int type) {
    return chrs[type].scale;
}

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");

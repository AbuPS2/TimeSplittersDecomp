/* TimeSplitters (USA) v2.00, chr/chr.c. */

typedef unsigned char u8;

typedef struct {
    u8 pad[40];
    float scale;
} ChrDef;

extern int restart;
extern int chrinfo;
extern ChrDef chrs[];
extern int s_LastHitPart__003afa2c;
extern int s_PossibleLastHitPart__003afa30;

void *memset(void *dst, int c, unsigned int n);

__asm__(".include \"asm/data/chr/chr.c.0/data.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/rodata.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/lit4.s\"");
__asm__(".include \"asm/data/chr/chr.c.0/sdata.s\"");

__asm__(".include \"asm/fn/chrRestart.s\"");
__asm__(".include \"asm/fn/chrReset.s\"");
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
__asm__(".include \"asm/fn/chrCountKills.s\"");
__asm__(".include \"asm/fn/chrCountLosses.s\"");
__asm__(".include \"asm/fn/teamGetScore.s\"");
__asm__(".include \"asm/fn/chrGetScore.s\"");
float chrGetScale(int type) {
    return chrs[type].scale;
}

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");

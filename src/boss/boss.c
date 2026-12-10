/* TimeSplitters (USA) v2.00, boss/boss.c. */

typedef struct {
    unsigned char pad0[128];
    unsigned int madr;
} DmaChan;

extern unsigned char db[];
extern int gsdone_sid;
extern int alarm_activated;
extern DmaChan *dmaSpr;

void sceGsSwapDBuff(void *dbuff, int buf);
void iSignalSema(int sid);
void sceDmaSendN(DmaChan *ch, void *addr, int size);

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
void sjeGsSwapDBuff(int buf) {
    sceGsSwapDBuff(db, buf);
}
__asm__(".include \"asm/fn/bossMake.s\"");
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size) {
    dmaSpr->madr = spraddr & 0x0fffffff;
    sceDmaSendN(dmaSpr, addr, size >> 4);
}
void bossTurtleCpu(void) {
}

void bossTurtleGs(void) {
}

__asm__(".include \"asm/fn/bossMainLoop.s\"");
void bossScreenDump(void) {
}

__asm__(".include \"asm/fn/cpuMain.s\"");
void lockupalarm(int id, int time, int arg) {
    alarm_activated = arg;
    iSignalSema(gsdone_sid);
}
__asm__(".include \"asm/fn/gsMain.s\"");
__asm__(".include \"asm/fn/vblIntHandler.s\"");
__asm__(".include \"asm/fn/gsIntHandler.s\"");
__asm__(".include \"asm/fn/checkstring.s\"");
__asm__(".include \"asm/fn/main.s\"");
__asm__(".include \"asm/fn/clearvram.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

/* TimeSplitters (USA) v2.00, util/sceecd.c. */
typedef struct {
	unsigned char trycount;
	unsigned char spindlctrl;
	unsigned char datapattern;
	unsigned char pad;
} sceCdRMode;

unsigned char loadbuf[0x5800] __attribute__((section(".data"))) = {0};
static int readrootdir __attribute__((section(".sdata"))) = 0;
sceCdRMode CDmode __attribute__((section(".sdata"))) = {0};

int makeInt(int sector, int offset);
void cd_read(int sectors, int lsn, void *buf);

__asm__(".include \"asm/fn/cd_read.s\"");

void GetRootDirDetails(int *lba, int *sectors)
{
	if (!readrootdir) {
		cd_read(11, 16, loadbuf);
		readrootdir = 1;
	}
	*lba = makeInt(16, 158);
	*sectors = makeInt(16, 166) / 2048;
}

__asm__(".include \"asm/fn/SCEECdSearchFile.s\"");
__asm__(".include \"asm/fn/IsFileInDir.s\"");
__asm__(".include \"asm/fn/makeInt.s\"");
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .sdata,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");

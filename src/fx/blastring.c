/* TimeSplitters (USA) v2.00, fx/blastring.c. */
typedef struct {
	float unk00;
	float unk04;
	float unk08;
	int unk0c;
	float unk10;
	int unk14;
	float unk18;
	int unk1c;
	int unk20;
} BlastRing;

BlastRing br[5] __attribute__((section(".data"))) = {{0}};
int numrings __attribute__((section(".sdata"))) = 0;

void blastringReset(void)
{
}

__asm__(".include \"asm/fn/blastringNew.s\"");

static const float blastringPi __attribute__((section(".lit4"))) = 3.14159265f;
__asm__(".include \"asm/fn/blastringGfx.s\"");

void blastringEnd(void)
{
}

__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");

/* TimeSplitters (USA) v2.00, front/frontfx.c. */

extern float frontbgtime;
extern float frontbgtranslatey1;
extern float frontbgtranslatey2;
extern float frontbgtranslatex1;
extern float frontbgtranslatex3;
extern unsigned char frontfxalpha[512];
extern float frontfxgoodiestime;
extern int frontfxlpos;

__asm__(".include \"asm/data/front/frontfx.c.0/data.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/sdata.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/bss.s\"");

__asm__(".include \"asm/fn/frontfxPreload.s\"");
__asm__(".include \"asm/fn/frontfxReset.s\"");
__asm__(".include \"asm/fn/frontfxFinished.s\"");
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.0000_0200.s\"");
#else
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.s\"");
#endif
__asm__(".include \"asm/fn/frontfxTick.s\"");
__asm__(".include \"asm/fn/frontfxGfx.s\"");
__asm__(".include \"asm/fn/frontfxLogoGfx.s\"");
__asm__(".include \"asm/fn/frontfxRenderLayer.s\"");
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.0000_005c.s\"");

void frontfxPageIn(void)
{
}

void frontfxPageOut(void)
{
}

void frontfxBgTick(void)
{
	frontbgtranslatey1 += 0.00080000004f;
	frontbgtime += (1.0f / 60.0f);
	if (frontbgtranslatey1 >= 1.0f) {
		frontbgtranslatey1 -= 1.0f;
	}
	frontbgtranslatey2 += 0.00035000002f;
	if (frontbgtranslatey2 >= 1.0f) {
		frontbgtranslatey2 -= 1.0f;
	}
	frontbgtranslatex1 = 0.2f;
	frontbgtranslatex3 -= (double)(1.0f / 30.0f);
	if (frontbgtranslatex3 <= -1.0f) {
		frontbgtranslatex3 = -1.0f;
	}
}
#else
#ifdef VERSION_US_1_1
void frontfxPageIn(void)
{
	frontbgtranslatex3 = -0.5f;
}

void frontfxPageOut(void)
{
	frontbgtranslatex3 = -0.5f;
}
#else
void frontfxPageIn(void)
{
}

void frontfxPageOut(void)
{
}
#endif
__asm__(".include \"asm/fn/frontfxBgTick.s\"");
#endif

__asm__(".include \"asm/fn/frontfxWaveyTexture.s\"");
__asm__(".include \"asm/fn/frontfxBgGfx.s\"");
void frontfxGoodiesReset(void)
{
	int i;
	for (i = 0; i < 512; i++) {
		frontfxalpha[i] = 0;
	}
	frontfxgoodiestime = 0.0f;
	frontfxlpos = -64;
}
__asm__(".include \"asm/fn/frontfxGoodiesTick.s\"");
__asm__(".include \"asm/fn/frontfxGoodiesGfx.s\"");
#ifdef VERSION_US_2_0
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 4\n"
	"\t.asciz \"host0:textures/misc/mm_button0%d.qpm\"\n"
	"\t.p2align 3\n"
	"\t.asciz \"host0:textures/misc/mm_cursor%d.qpm\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.006c_0090.s\"");
#endif
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

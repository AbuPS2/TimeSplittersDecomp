typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int vram;
	unsigned short unk10;
	unsigned short z;
	int unk14;
} ZBPoint;

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	float x;
	float y;
	int size;
	unsigned int col;
} Glow;

typedef struct {
	int unk00;
	int unk04;
	float x;
	float y;
	float z;
	int unk14;
} FlareFx;

typedef struct {
	int unk00;
	int unk04;
	float x, y, z;
	float dx, dy, dz;
} Torch;

typedef struct {
	int pad[8];
	void *unk20;
	int pad2[3];
	float x, y, z;
	int pad3[3];
	float dx, dy;
	int pad4[2];
	float dz;
} TorchProp;

extern void preloadAddTexName(const char *name, void *arg);
extern int preloadGetTexName(const char *name);
extern void *memAlloc(int size, int eter);
extern void *memset(void *s, int c, unsigned int n);
extern int lvGetGlowTexNum(void);
extern void emLoadTextureName(const char *name, void *arg, int *out);
extern void sjeStoreImage(void *buf, int stride, int x, int y, int u, int v, int w, int h, int zbuf);
extern void obInstGfx(void *inst, int flag);
#ifdef VERSION_US_1_1
extern void propAddPreLoad(int type);
extern const char torchTextureName[];
__asm__(".pushsection .rodata,\"a\",@progbits\n.set torchTextureName, . + 0x1d0\n.popsection");
#endif

extern int lvlevelnum;
extern int restart;
extern int lastfrbuf;

#ifdef VERSION_US_2_0
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a290");
extern ZBPoint *zbval[4];
extern const char *glowtextures[];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a5b8");
#elif defined(VERSION_US_1_1)
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0035f310");
extern ZBPoint *zbval[4];
extern const char *glowtextures[];
extern int flareTextureNum[8] __asm__("flareTextureNum__0035f638");
#else
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a620");
extern ZBPoint *zbval[4];
extern const char *glowtextures[];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a948");
#endif

__asm__(".include \"asm/data/fx/zbtest.c.0/data.s\"");
__asm__(".include \"asm/data/fx/zbtest.c.0/rodata.s\"");

#ifdef VERSION_US_2_0
static const float lit4_vals[4] __attribute__((section(".lit4"))) = {
	0.3f, 1.4f, 0.46666667f, 0.46666667f
};
#else
__asm__(".include \"asm/data/fx/zbtest.c.0/lit4.s\"");
#endif

#ifdef VERSION_US_2_0
void *zbuffer __attribute__((section(".sdata"))) = 0;
int glowtexnum __attribute__((section(".sdata"))) = -1;
TorchProp *torchprop __attribute__((section(".sdata"))) = 0;
int CurrentAddIndex __attribute__((section(".sdata"))) = 0;
int gs_simagenum __attribute__((section(".sdata"))) = 0;
#else
extern int li3;
extern void *zbuffer;
extern int glowtexnum;
extern TorchProp *torchprop;
extern int CurrentAddIndex;
extern int gs_simagenum;
__asm__(".include \"asm/data/fx/zbtest.c.0/sdata.s\"");
#endif

extern int addptr;
extern int testptr;
extern int drawptr;
extern int numglows;
extern int numflarefx;
extern int numtorches;

__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 2\n"
	"\t.globl addptr\naddptr: .space 4\n"
	"\t.globl testptr\ntestptr: .space 4\n"
	"\t.globl drawptr\ndrawptr: .space 4\n"
	"\t.globl numglows\nnumglows: .space 4\n"
	"\t.globl numflarefx\nnumflarefx: .space 4\n"
	"\t.globl numtorches\nnumtorches: .space 4\n"
	"\t.popsection\n"
);

#ifdef VERSION_US_2_0
int numzbvals[4] __attribute__((section(".bss")));
Glow glows[60] __attribute__((section(".bss")));
FlareFx flares[12] __attribute__((section(".bss")));
Torch torches[7] __attribute__((section(".bss")));
#else
extern int numzbvals[4];
extern Glow glows[60];
#ifdef VERSION_US_1_1
extern FlareFx flares[9] __asm__("flares__01fe2a00");
#else
extern FlareFx flares[9] __asm__("flares__01fe71c0");
#endif
extern Torch torches[];
__asm__(".include \"asm/data/fx/zbtest.c.0/bss.s\"");
#endif

__asm__(".include \"asm/fn/sjeStoreImage.s\"");

void zbtestPreload(void)
{
	int i;
#ifdef VERSION_US_1_1
	const char **texture;
	texture = flareTexturenames;
	i = 6;
	/* Preserve the original allocation of the loop counter. */
	__asm__("" : : "r"(i));
	do {
		preloadAddTexName(*texture++, 0);
	} while (--i >= 0);
	preloadAddTexName(torchTextureName, 0);
	propAddPreLoad(283);
#else
	for (i = 6; i >= 0; i--) {
		preloadAddTexName(flareTexturenames[6 - i], 0);
	}
#endif
}

void zbtestRestart(void)
{
	addptr = 2;
	testptr = 2;
	drawptr = 0;
	numzbvals[0] = 0;
	numzbvals[1] = 0;
	numzbvals[2] = 0;
	numglows = 0;
	numflarefx = 0;
	numtorches = 0;
}

#ifdef VERSION_US_1_1
#define MAX_ZBPOS 112
#else
#define MAX_ZBPOS 72
#endif

void zbtestReset(void)
{
#ifdef VERSION_EU
	zbuffer = (void *)(((unsigned int)memAlloc(0x50040, 1) + 63) & 0xffffffc0U);
#else
	zbuffer = (void *)(((unsigned int)memAlloc(0x46040, 1) + 63) & 0xffffffc0U);
#endif
	if (lvlevelnum != 102) {
		zbval[0] = (ZBPoint *)memAlloc(MAX_ZBPOS * 9 * 24, 1);
		memset(zbval[0], 0, MAX_ZBPOS * 9 * 24);
		zbval[1] = (ZBPoint *)memAlloc(MAX_ZBPOS * 9 * 24, 1);
		memset(zbval[1], 0, MAX_ZBPOS * 9 * 24);
		zbval[2] = (ZBPoint *)memAlloc(MAX_ZBPOS * 9 * 24, 1);
		memset(zbval[2], 0, MAX_ZBPOS * 9 * 24);
	}
	if (lvlevelnum != 104) {
		emLoadTextureName(glowtextures[lvGetGlowTexNum()], 0, &glowtexnum);
	}
	zbtestRestart();
}

void zbtestRestartAfter(void)
{
}

void zbtestResetAfter(void)
{
	int i;
	for (i = 6; i >= 0; i--) {
		flareTextureNum[6 - i] = *(int *)(preloadGetTexName(flareTexturenames[6 - i]) + 20);
	}
	zbtestRestartAfter();
}

void zbtestEnd(void)
{
	if (!restart) {
		zbuffer = 0;
		zbval[0] = 0;
		zbval[1] = 0;
		zbval[2] = 0;
	}
}

__asm__(".include \"asm/fn/flareGfx.s\"");
#ifdef VERSION_US_1_1
void torchGfx(Torch *t)
{
	TorchProp *p = torchprop;
	p->x = t->x;
	p->y = t->y;
	p->z = t->z;
	p->dx = t->dx;
	p->dy = t->dy;
	p->dz = t->dz;
	obInstGfx(p->unk20, 1);
}
#else
void torchGfx(void)
{
}
#endif
__asm__(".include \"asm/fn/zbtestGfx.s\"");

#ifdef VERSION_US_1_1
void zbtestStartAddGlow(void)
{
	CurrentAddIndex = 0;
	if (numzbvals[addptr] < 112) {
		int i;
		for (i = 0; i < 9; i++) {
			zbval[addptr][numzbvals[addptr] * 9 + i].unk00 = -1;
		}
	}
}

void zbtestEndAddGlow(void)
{
	if (numzbvals[addptr] < 112) {
		numzbvals[addptr]++;
	}
}
#else
int zbtestStartAddGlow(void)
{
	int n = numzbvals[addptr];
	CurrentAddIndex = 0;
	if (n < MAX_ZBPOS) {
		int i;
		ZBPoint *p = &zbval[addptr][n * 9];
		for (i = 8; i >= 0; i--) {
			p->unk00 = -1;
			p++;
		}
		return 1;
	}
	return 0;
}

void zbtestEndAddGlow(void)
{
	if (numzbvals[addptr] < MAX_ZBPOS && CurrentAddIndex > 0) {
		numzbvals[addptr]++;
	}
}
#endif

__asm__(".include \"asm/fn/zbtestAddPoint.s\"");
void zbtestDrawGlow(int u0, int u1, float x, float y, int sz, unsigned int col) {
    if (numglows < 60) {
        Glow *g = &glows[numglows++];
        g->size = (float)sz;
        g->unk00 = u0;
        g->unk08 = u1;
        g->x = x;
        g->y = y;
        g->col = col;
    }
}

void zbtestDrawFlareFx(int u0, int u1, float *pos, int u2)
{
	if (numflarefx < 12) {
		FlareFx *f = &flares[numflarefx++];
		f->x = pos[0];
		f->unk14 = u2;
		f->y = pos[1];
		f->unk00 = u0;
		f->unk04 = u1;
		f->z = pos[2];
	}
}

#ifdef VERSION_US_1_1
#define MAX_TORCHES 40
#else
#define MAX_TORCHES 0
#endif

void zbtestDrawTorch(int u0, int u1, float *p1, float *p2)
{
	if (numtorches < MAX_TORCHES) {
		Torch *t = &torches[numtorches++];
		t->unk00 = u0;
		t->x = p1[0];
		t->unk04 = u1;
		t->y = p1[1];
		t->z = p1[2];
		t->dx = p2[0];
		t->dy = p2[1];
		t->dz = p2[2];
	}
}

void zbtestAdvanceAddPtr(void)
{
	addptr = (addptr + 1) % 3;
}

void zbtestAdvanceTestPtr(void)
{
	testptr = (testptr + 1) % 3;
}

void zbtestAdvanceDrawPtr(void)
{
	numglows = 0;
	numzbvals[drawptr] = 0;
	numflarefx = 0;
	numtorches = 0;
	drawptr = (drawptr + 1) % 3;
}

void zbtestCopyZB(void)
{
#ifdef VERSION_US_1_1
	li3 = 1;
#endif
#ifdef VERSION_EU
	sjeStoreImage((char *)(torches + MAX_TORCHES) + gs_simagenum * 112, 2560, 10, 50, 0, 0, 640, 256, (int)zbuffer);
#else
	sjeStoreImage((char *)(torches + MAX_TORCHES) + gs_simagenum * 112, 2560, 10, 50, 0, 0, 640, 224, (int)zbuffer);
#endif
#ifdef VERSION_US_1_1
	li3 = 0;
#endif
	gs_simagenum = 1 - gs_simagenum;
}

void zbtestDoTest(void)
{
	int count = numzbvals[testptr] * 9;
	int i;
	for (i = 0; i < count; i++) {
		ZBPoint *p = &zbval[testptr][i];
		if (p->unk00 >= 0) {
			p->z = *(unsigned short *)((char *)zbuffer + p->vram);
		}
	}
}

__asm__(".include \"asm/fn/zbtestGetVisibleBias.s\"");

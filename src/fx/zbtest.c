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

extern void preloadAddTexName(const char *name, void *arg);
extern int preloadGetTexName(const char *name);
extern void *memAlloc(int size, int eter);
extern void *memset(void *s, int c, unsigned int n);
extern int lvGetGlowTexNum(void);
extern void emLoadTextureName(const char *name, void *arg, int *out);
extern void sjeStoreImage(void *buf, int stride, int x, int y, int u, int v, int w, int h, int zbuf);

extern int lvlevelnum;
extern int restart;
extern int lastfrbuf;

extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a290");
extern ZBPoint *zbval[4];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a5b8");

__asm__(".include \"asm/data/fx/zbtest.c.0/data.s\"");
__asm__(".include \"asm/data/fx/zbtest.c.0/rodata.s\"");

static const float lit4_vals[4] __attribute__((section(".lit4"))) = {
	0.3f, 1.4f, 0.46666667f, 0.46666667f
};

void *zbuffer __attribute__((section(".sdata"))) = 0;
int glowtexnum __attribute__((section(".sdata"))) = -1;
int torchprop __attribute__((section(".sdata"))) = 0;
int CurrentAddIndex __attribute__((section(".sdata"))) = 0;
int gs_simagenum __attribute__((section(".sdata"))) = 0;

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

int numzbvals[4] __attribute__((section(".bss")));
Glow glows[60] __attribute__((section(".bss")));
FlareFx flares[12] __attribute__((section(".bss")));
Torch torches[7] __attribute__((section(".bss")));

__asm__(".include \"asm/fn/sjeStoreImage.s\"");

void zbtestPreload(void)
{
	int i;
	for (i = 6; i >= 0; i--) {
		preloadAddTexName(flareTexturenames[6 - i], 0);
	}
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

__asm__(".include \"asm/fn/zbtestReset.s\"");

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
__asm__(".include \"asm/fn/torchGfx.s\"");
__asm__(".include \"asm/fn/zbtestGfx.s\"");

int zbtestStartAddGlow(void)
{
	int n = numzbvals[addptr];
	CurrentAddIndex = 0;
	if (n < 72) {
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
	if (numzbvals[addptr] < 72 && CurrentAddIndex > 0) {
		numzbvals[addptr]++;
	}
}

__asm__(".include \"asm/fn/zbtestAddPoint.s\"");
__asm__(".include \"asm/fn/zbtestDrawGlow.s\"");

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

void zbtestDrawTorch(int u0, int u1, float *p1, float *p2)
{
	if (numtorches < 0) {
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
	sjeStoreImage((char *)torches + gs_simagenum * 112, 2560, 10, 50, 0, 0, 640, 224, (int)zbuffer);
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

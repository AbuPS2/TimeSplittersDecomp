typedef struct {
	int unk00;
	int unk04;
	int w;
	int h;
} Font;

typedef struct {
	int x1;
	int x2;
	int cx;
	int unk0c;
	int unk10;
	int y1;
	int y2;
	int unk1c;
	int w;
	int cy;
} Window;

typedef struct {
	unsigned int col;
	int x, y;
} GuiVtx;

typedef struct {
	int pad;
	unsigned short *texinfos;
} TexBuf;

extern int preloadGetTexName(const char *name);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, unsigned int col);
extern void dlTextureRectangleFloat(int u1, int v1, int u2, int v2, int col, float x1, float y1, float x2, float y2);
extern void dlDrawTriangleStrip(GuiVtx *vtx, int count, int unk);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int col);
extern int dlSetBlend(int mode);
extern int dlSetDitherMatrix(int mode);
extern int dlSetZB(int mode);
extern int textSelect(int font);
extern void textSize(int *w, int *h, const char *str);
extern void textOutline(int x, int y, const char *str, unsigned int col1, unsigned int col2);

extern int tickframenum;
extern int lvlevelnum;
extern int texnum_text_gfx[9];
extern TexBuf *thistexbuf;
extern int cur_language;
extern char **languages[];

unsigned char flashalpha __attribute__((section(".sdata"))) = 0;
unsigned char quickflash __attribute__((section(".sdata"))) = 0;
static const int sdata_5f __attribute__((section(".sdata"))) = 0x5f;

static const unsigned int rodata_tbl[8] __attribute__((section(".rodata"))) = {
	0x0022e72c, 0x0022e73c, 0x0022e74c, 0x0022e75c,
	0x0022e76c, 0x0022e778, 0x00000000, 0x00000000
};

char buttontex_filenames[5][38] __attribute__((section(".bss")));
char cursortex_filenames[37][38] __attribute__((section(".bss")));
int cursortexnum[38] __attribute__((section(".bss")));

void guiFlashAlpha(void)
{
	flashalpha = tickframenum & 0x7f;
	if (flashalpha >= 64) {
		flashalpha = 128 - flashalpha;
	}
	flashalpha += 64;
	quickflash = (tickframenum & 0x20) ? 128 : 64;
}

__asm__(".include \"asm/fn/guiPreload.s\"");

void guiRestart(void)
{
	int i;
	for (i = 4; i >= 0; i--) {
		texnum_text_gfx[i] = *(int *)(preloadGetTexName(buttontex_filenames[i]) + 20);
	}
	for (i = 0; i < 37; i++) {
		if (lvlevelnum == 103 || (unsigned int)(i - 24) >= 12) {
			cursortexnum[i] = *(int *)(preloadGetTexName(cursortex_filenames[i]) + 20);
		}
	}
}

void guiReset(void)
{
	guiRestart();
}

__asm__(".include \"asm/fn/guiDrawButton.s\"");

int guiGetImageWidth(int idx)
{
	return thistexbuf->texinfos[cursortexnum[idx] * 20];
}

int guiGetImageHeight(int idx)
{
	return thistexbuf->texinfos[cursortexnum[idx] * 20 + 1];
}

__asm__(".include \"asm/fn/guiDrawImage.s\"");

__asm__(".include \"asm/fn/hsv2col.s\"");

__asm__(".include \"asm/fn/guiHGradient.s\"");
__asm__(".include \"asm/fn/guiVGradient.s\"");
__asm__(".include \"asm/fn/guiTriGradient.s\"");
__asm__(".include \"asm/fn/guiDrawFormattedText.s\"");

void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int col, unsigned int fillcol)
{
	if (fillcol) {
		dlFillRectangle(x1, y1, x2, y2, fillcol);
	}
	dlFillRectangle(x1, y1, x1 + 1, y2, col);
	dlFillRectangle(x2 - 1, y1, x2, y2, col);
	dlFillRectangle(x1 + 1, y1, x2 - 1, y1, col);
	dlFillRectangle(x1 + 1, y2, x2 - 1, y2, col);
}

void guiLoadingGfx(void)
{
	int oldblend = dlSetBlend(1);
	int olddither = dlSetDitherMatrix(2);
	int oldzb = dlSetZB(0);
	const char *msg = languages[cur_language][364];
	int oldfont = textSelect(4);
	int w, h;
	int x, y;
	textSize(&w, &h, msg);
	x = (640 - w) / 2;
	y = (224 - h) / 2;
	dlFillRectangle(0, 0, 639, 223, 0x2850);
	textOutline(x, y, msg, 0x40787880, 0x5080);
	textSelect(oldfont);
	dlSetDitherMatrix(olddither);
	dlSetBlend(oldblend);
	dlSetZB(oldzb);
}

__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");

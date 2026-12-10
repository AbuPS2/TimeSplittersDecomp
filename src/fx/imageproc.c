typedef struct {
	int x1;
	int x2;
	int unk08;
	int unk0c;
	int cx;
	int y1;
	int y2;
	int unk1c;
	int w;
	int cy;
} Window;

extern int memdbAlloc(int size);
extern void dlSetBlend(int mode);
extern void dlSetDitherMatrix(int mode);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, unsigned int col);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int col);

extern int lastfrbuf;
extern Window window;
extern int *currentplayer;
extern int lvnumplayers;
extern int gameframe;

int ipdefocus[4] __attribute__((section(".data"))) = {0};
int ipinvert[4] __attribute__((section(".data"))) = {0};
int ipblur[4] __attribute__((section(".data"))) = {0};
int ipfisheye[4] __attribute__((section(".data"))) = {0};
int ipviewzb[4] __attribute__((section(".data"))) = {0};

static const float lit4_650 __attribute__((section(".lit4"))) = 650.0f;
static const float lit4_1300 __attribute__((section(".lit4"))) = 1300.0f;
static const float lit4_pi1 __attribute__((section(".lit4"))) = 3.14159274f;
static const float lit4_pi2 __attribute__((section(".lit4"))) = 3.14159274f;

void ipSetScreenAsTexture(int offset);
__asm__(".include \"asm/fn/ipSetScreenAsTexture.s\"");

void ipSetCurScreenAsTexture(void)
{
	ipSetScreenAsTexture((lastfrbuf & 1) ? 0 : 40);
}

void ipSetLastScreenAsTexture(void)
{
	ipSetScreenAsTexture((lastfrbuf & 1) ? 40 : 0);
}

void ipSetZBAsTexture(void)
{
	ipSetScreenAsTexture(80);
}

void ipDefocus(void)
{
	int i = 0;
	unsigned int col = 0x7f7f7f3f;
	ipSetCurScreenAsTexture();
#ifdef VERSION_US110
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
	do {
		i--;
		dlTextureRectangle(window.x1 + 1, window.y1, window.x2 + 1, window.y2,
			window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, col);
		dlTextureRectangle(window.x1, window.y1 + 1, window.x2, window.y2 + 1,
			window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, col);
		dlTextureRectangle(window.x1 + 1, window.y1, window.x2 + 1, window.y2,
			window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, col);
	} while (i >= 0);
}

void ipMotionBlur(int alpha)
{
	unsigned int a = alpha & 0xff;
	ipSetLastScreenAsTexture();
#ifdef VERSION_US110
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
	dlTextureRectangle(window.x1, window.y1, window.x2, window.y2,
		window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, 0x7f7f7f00 | a);
}

__asm__(".include \"asm/fn/ipViewZB.s\"");

__asm__(".include \"asm/fn/ipInvertScreen.s\"");
__asm__(".include \"asm/fn/ipFishEye.s\"");

int ipIsFisheyeOn(void)
{
	return ipfisheye[*currentplayer];
}

void ipTick(void)
{
	int i;
	for (i = 0; i < 4; i++) {
		ipdefocus[i] = 0;
		ipinvert[i] = 0;
		ipblur[i] = 0;
		ipfisheye[i] = 0;
		ipviewzb[i] = 0;
	}
}

__asm__(".include \"asm/fn/ipGfx.s\"");
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");

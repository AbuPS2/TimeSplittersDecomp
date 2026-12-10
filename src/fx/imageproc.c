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

extern float sinf(float x);
extern float acosf(float x);
extern float sqrtf(float x);
extern double fabs(double x);

extern int memdbAlloc(int size);
extern void dlSetBlend(int mode);
extern void dlSetDitherMatrix(int mode);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, unsigned int col);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, int col);

typedef struct {
	unsigned short qwc;
	unsigned char pad2;
	unsigned char id;
	unsigned int next;
	unsigned int pad8[2];
} DmaTag;

extern DmaTag *gfxtag;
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

extern void ipFishEye(float p1, float p2);

void ipSetScreenAsTexture(int page)
{
	unsigned int *p = (unsigned int *)memdbAlloc(112);
	unsigned long val;
	((unsigned char *)gfxtag)[3] = 48;
	*p = 0x6c068000;
	gfxtag->next = (unsigned int)p;
	p++;
	*p++ = 0x8005;
	*p++ = 0x108f4000;
	*p++ = 14;
	*p++ = 0;
	*p++ = 0;
	*p++ = 0;
	*p++ = 63;
	*p++ = 0;
	*p++ = 127;
	*p++ = 127;
	*p++ = 59;
	*p++ = 0;
	*p++ = 0;
	*p++ = 0;
	val = (unsigned long)(unsigned int)(0x28228000 | (page << 5)) | ((unsigned long)0x8000 << 18);
	*p++ = 20;
	gfxtag->qwc = 7;
	*p++ = 0;
	gfxtag++;
	*p++ = (int)(val & 0xffffffffULL);
	*p++ = (int)((val >> 32) & 0xffffffffULL);
	*p++ = 6;
	*p++ = 0;
	*p++ = 0x009fc00a;
#ifdef VERSION_EU
	*p++ = 1020;
#else
	*p++ = 892;
#endif
	*p++ = 8;
	*p++ = 0;
	*p++ = 0x140007fc;
	*p++ = 0x11000000;
	*p = 0;
}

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
#ifdef VERSION_US_1_1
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
#ifdef VERSION_US_1_1
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
	dlTextureRectangle(window.x1, window.y1, window.x2, window.y2,
		window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, 0x7f7f7f00 | a);
}

void ipSetZBAsTexture(void);

void ipViewZB(void)
{
	int y;
	int x;
	ipSetZBAsTexture();
#ifdef VERSION_US_1_1
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
#ifdef VERSION_EU
	for (y = 0; y < 8; y++) {
#else
	for (y = 0; y < 7; y++) {
#endif
		for (x = 0; x < 20; x++) {
			dlTextureRectangle(x * 32, y * 32, (x + 1) * 32, (y + 1) * 32,
				((x ^ 1) * 32) << 4, ((y ^ 1) * 32) << 4,
				(((x ^ 1) * 32) | 0x1f) << 4, (((y ^ 1) * 32) | 0x1f) << 4, 0x7f7f7f4f);
		}
	}
}

void ipInvertScreen(void)
{
	unsigned int *p = (unsigned int *)memdbAlloc(48);
	((unsigned char *)gfxtag)[3] = 48;
	*p = 0x6c028000U;
	gfxtag->next = (unsigned int)p;
	p++;
	*p++ = 0x8001U;
	*p++ = 0x108f4000U;
	*p++ = 14;
	*p++ = 0;
	gfxtag->qwc = 3;
	*p++ = 132;
	gfxtag++;
	*p++ = 0;
	*p++ = 66;
	*p++ = 0;
	*p++ = 0x140007fcU;
	*p++ = 0x11000000U;
	*p = 0;
	dlFillRectangle(window.x1, window.y1, window.x2, window.y2, (int)0xffffff7fU);
}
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

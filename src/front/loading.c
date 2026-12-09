/* TimeSplitters (USA) v2.00, front/loading.c. */
typedef struct {
	int pad0[16];
	int level;
	int pad1[3];
	int pad2[8];
} DemoStart;

typedef struct {
	int pad0;
	int x, y, w, h;
} PlayerView;

typedef struct {
	int pad0[2];
	int centrex;
	int pad1[3];
	int bottom;
} Window;

typedef struct {
	int pad0[5];
	int tex;
} TexName;

extern int sprintf(char *buf, char *fmt, ...);
extern void *memset();
extern void preloadAddTexName(char *name, int flags);
extern TexName *preloadGetTexName(char *name);
extern void gameDeferedReset(DemoStart *start);
extern void windowSet(int x, int y, int w, int h);
extern void windowGfx(void);
extern void dlSetClipTag(int tag);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x0, int y0, int x1, int y1, int u, int v, int du, int dv, int col);
extern void dlSetBlend(int mode);
extern void textSelect(int font);
extern void textSize(int *w, int *h, char *str);
extern void textPrint(int *x, int *y, char *str, int col);

extern PlayerView *currentplayer;
extern int cur_language;
extern char **languages[];
extern unsigned char fontflags;
extern Window window;

static int state;
static int count;
static char loadingtexfilenames[3][100];

void loadingReset(void)
{
	state = 2;
	count = 0;
}

void loadingPreload(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		sprintf(loadingtexfilenames[i], "host0:textures/misc/loading%db.qpm", i + 1);
		preloadAddTexName(loadingtexfilenames[i], 0);
	}
}

void loadingTick(void)
{
	DemoStart start;

	count++;
	if (count == 10) {
		memset(&start, 0, 112);
		start.level = 102;
		gameDeferedReset(&start);
	}
}

__asm__(".include \"asm/fn/loadingGfx.s\"");

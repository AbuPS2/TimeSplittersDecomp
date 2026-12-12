/* TimeSplitters (USA) v2.00, fx/credits.c. */
typedef struct { int unk0; int unk4; int unk8; int type; int id; float wait; float time; } CreditsTextEntry;
typedef struct { float pos[3]; int data[9]; } TunnelPoint;
typedef struct TunnelData { unsigned char pad[5184]; struct TunnelData *next; int section; unsigned char pad2[8]; } TunnelData;
typedef struct { int x0, x1, xc, w, hw; int y0, y1, yc, h, hh; int sx0, sx1, sxc, sw, shw; int sy0, sy1, syc, sh, shh; float xscale, yscale; int xwide, ywide; } Window;

extern Window window;
extern float updateframesf;
void preloadAddTexName(const char *name, int flag);
void *memAlloc(int size, int align);
void *memset(void *dst, int val, int size);
void dlSetClip(int x0, int y0, int x1, int y1);
void ipMotionBlur(int val);
void dlSetBlend(int mode);
void dlFillRectangle(int x0, int y0, int x1, int y1, int alpha);
void creditsBgReset(void);
void creditsBgTick(void);
void creditsBgGfx(void);
void creditsTextGfx(void);
void creditsSetQuad(TunnelData *td, int s0, int s1, int quad);
int dlSetDitherMatrix(int mode);
int textSelect(int font);
int textWidth(const char *s);
int textHeight(const char *s);
int creditsCalcTextWave(int y);
void textPrint(int *px, int *py, const char *s, int col);
void textOutline(int x, int y, const char *s, int col, int outline);

typedef struct { unsigned char pad0[20]; int texnum; } CreditsPreloadTex;
CreditsPreloadTex *preloadGetTexName(const char *name);
unsigned int newrnd(void);
extern unsigned int ucode_loadgif[6];
extern unsigned int ucode_loadxyzw[6];
extern unsigned int ucode_loadst[6];
extern unsigned int ucode_loadrgba[6];

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/fx/credits.c.0/data.s\"");
__asm__(".include \"asm/data/fx/credits.c.0/rodata.s\"");
__asm__(".include \"asm/data/fx/credits.c.0/sdata.s\"");

extern CreditsTextEntry creditsText[];
extern int creditsTextIndex;
extern int creditsPageSize;
extern float creditsStartPos;
extern float creditspagetime;
extern float creditswaittime;
extern float creditstexttime;
extern TunnelData *currenttunneldata;
extern TunnelData *tunnelDataHead;
extern int currenttunnelsection;
extern const char *tunneltexturename[];
extern int tunneltexnum[];
extern TunnelPoint tunnel[];
extern int credits_giftags[4];
extern int credits_vif_load_mmtx[4];
extern int credits_vif_entry_loadm[4];
extern int credits_vif_load_giftags[4];
extern int credits_vif_load_xyzw[4];
extern int credits_vif_load_stnorm[4];
extern int credits_vif_load_rgba[4];
extern float randomsinewavetime;
extern float randomsinewaveintensity;
extern float creditstime;
extern float creditscampos[3];
extern float creditscamrotz;
void creditsTextReset(void);
void creditsRestartTunnel(void);
void creditsTextTick(void);
#else
typedef struct { int unk0; int unk4; int unk8; int type; short id; short pad12; float wait; float time; } LocalizedCreditsTextEntry;
extern LocalizedCreditsTextEntry creditsText[];
extern const char **languages[];
extern int cur_language;
CreditsTextEntry creditsTextData[183] __asm__("creditsText") __attribute__((section(".data"))) = {
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x000001f2, 0.0f, 0.0f},
	{0x0000003c, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f3, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001f4, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f5, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001f6, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f7, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001f8, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 5.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f9, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001fa, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001fb, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001fc, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001fd, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001fe, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001ff, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000200, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000201, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000202, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000203, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000204, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000205, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000206, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000207, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000208, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000209, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000020a, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000020b, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000020c, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000020d, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000020e, 0.0f, 0.0f},
	{0x00000019, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000020f, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000210, 0.0f, 0.0f},
	{0x00000028, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000211, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000212, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000213, 0.0f, 0.0f},
	{0x00000028, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000214, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000215, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000216, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000217, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000218, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000219, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000021a, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000021b, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000021c, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000021d, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000021e, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000021f, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000220, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000221, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000222, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000223, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000224, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000225, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000226, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000227, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.0f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000228, 0.0f, 0.0f},
	{0x00000032, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000229, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000022a, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000022b, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000022c, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000022d, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000022e, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 1.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000022f, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000230, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000231, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000232, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000233, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000234, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000235, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000236, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.25f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000237, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000238, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000239, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000023a, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000023b, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000023c, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000023d, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000023e, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000023f, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000240, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000241, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000242, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000243, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.25f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000244, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000245, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000246, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000247, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000248, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000249, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000024a, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000024b, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000024c, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000024d, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000024e, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000024f, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.25f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000250, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000251, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000252, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000253, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000254, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000255, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000256, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000257, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000259, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x0000025a, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x0000025b, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x0000025c, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000000, 0x00000000, 0x00000000, -1, 0x00000000, 0.0f, 0.0f},
};
float sinwavetimestart[6] __attribute__((section(".data"))) = { -2.0f, 0.5f, 1.0f, 1.2000000476837158f, 1.5f, 10.0f };
float sinwaveintensity[6] __attribute__((section(".data"))) = { 1000.0f, -150.0f, 15.0f, -5.0f, 0.0f, 0.0f };
float creditscamup[4] __attribute__((section(".data"))) = { 0.0f, 1.0f, 0.0f, 0.0f };
TunnelPoint tunnel[54] __attribute__((section(".data"))) = {
	{{0.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{8.0f, 4.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-6.0f, -4.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -7.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-10.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 14.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-2.0f, 5.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-15.0f, 5.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{3.0f, 13.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-24.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 24.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 8.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-5.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{5.0f, 2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{8.0f, 4.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-6.0f, -4.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -7.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-10.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 14.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-2.0f, 5.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -2.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-15.0f, 5.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{3.0f, 13.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-24.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 24.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 8.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-5.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{5.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
};
const char *tunneltexturename[3] __attribute__((section(".data"))) = {
	"host0:textures/misc/tunnel.qpm",
	"host0:textures/misc/tunnel3.qpm",
	"host0:textures/misc/tunnel2.qpm",
};
int tunneltexnum[3] __attribute__((section(".data"))) = { -1, -1, -1 };
float layerMultiplier[3] __attribute__((section(".data"))) = { 1.0f, 1.5f, 2.0f };
float layerColMultiplier[3] __attribute__((section(".data"))) = { 1.0f, 0.5f, 0.0f };
float layerSpeed[3] __attribute__((section(".data"))) = { 0.007000000216066837f, -0.0f, 0.007000000216066837f };
int creditalpha[3] __attribute__((section(".data"))) = { 79, 95, 127 };
float creditscampos[3] __attribute__((section(".data"))) = { 0.0f, 0.0f, 0.0f };
int creditscamdir[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int layerrot[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_giftags[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_mmtx[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_entry_loadm[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_giftags[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_xyzw[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_stnorm[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_rgba[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };

float dirvec[2] __attribute__((section(".sdata"))) = { 0.0f, 0.0f };
TunnelData *currenttunneldata __attribute__((section(".sdata"))) = 0;
TunnelData *tunnelDataHead __attribute__((section(".sdata"))) = 0;

__asm__("
\t.section .rodata,\"a\",@progbits\n
\t.word 0xa0000000, 0x3fa99999, 0x54442d18, 0x400921fb\n
\t.word 0x54442d18, 0x400921fb, 0x54442d18, 0x400921fb\n
\t.word 0x54442d18, 0x401921fb, 0x54442d18, 0x400921fb\n
\t.word 0x54442d18, 0x400921fb\n
");
#ifdef VERSION_EU
__asm__("\t.section .rodata,\"a\",@progbits\n\t.asciz \"cyberbrain\"\n\t.p2align 3\n");
#endif

extern float creditstime;
void creditsTextReset(void);
void creditsRestartTunnel(void);
void creditsTextTick(void);
#endif

void creditsPreload(void)
{
	int i = 2;
	const char **p = tunneltexturename;
	do {
		preloadAddTexName(*p++, 0);
	} while (--i >= 0);
}

void creditsReset(void)
{
#ifdef VERSION_US_1_1
	currenttunneldata = (TunnelData *)memAlloc(sizeof(TunnelData) * 40, 1);
	memset(currenttunneldata, 0, sizeof(TunnelData) * 40);
#else
	tunnelDataHead = (TunnelData *)memAlloc(sizeof(TunnelData) * 40, 1);
	memset(tunnelDataHead, 0, sizeof(TunnelData) * 40);
#endif
	creditsBgReset();
	creditsTextReset();
	creditstime = 0.0f;
}

void creditsEnd(void)
{
#ifdef VERSION_US_1_1
	currenttunneldata = 0;
#else
	tunnelDataHead = 0;
#endif
}

void creditsTick(void)
{
#ifdef VERSION_EU
	creditstime += updateframesf * (1.0f / 50.0f);
#else
	creditstime += updateframesf * (1.0f / 60.0f);
#endif
	creditsBgTick();
	creditsTextTick();
}

void creditsGfx(void)
{
#ifdef VERSION_US_1_1
	extern int blur __asm__("blur.123");
#else
	static int blur = 88;
#endif
	dlSetClip(window.x0, window.y0, window.x1, window.y1);
	creditsBgGfx();
	creditsTextGfx();
	ipMotionBlur(blur);
	if (creditstime < 1.9f) {
#ifdef VERSION_US_1_1
		dlSetBlend(2);
#else
		dlSetBlend(1);
#endif
#ifdef VERSION_EU
		dlFillRectangle(0, 0, 640, 256, 127);
#else
		dlFillRectangle(0, 0, 640, 224, 127);
#endif
	}
}

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/fx/credits.c.0/lit4.0008_0030.s\"");
#else
int creditsTextIndex __attribute__((section(".sdata"))) = 0;
int creditsPageSize __attribute__((section(".sdata"))) = 0;
float creditsStartPos __attribute__((section(".sdata"))) = 0.0f;
float creditspagetime __attribute__((section(".sdata"))) = 0.0f;
float creditswaittime __attribute__((section(".sdata"))) = 0.0f;
float creditstexttime __attribute__((section(".sdata"))) = 0.0f;
float fade __attribute__((section(".sdata"))) = 0.0f;
float creditscamrotz __attribute__((section(".sdata"))) = 0.0f;
int creditsmatrix __attribute__((section(".sdata"))) = 0;
int currenttunnelsection __attribute__((section(".sdata"))) = 0;
float randomsinewavetime __attribute__((section(".sdata"))) = 0.0f;
float randomsinewaveintensity __attribute__((section(".sdata"))) = 0.0f;
float creditstime __attribute__((section(".sdata"))) = 0.0f;
#endif

void creditsRestartTunnel(void)
{
	int i;
	int s;
#ifdef VERSION_US_1_1
	tunnelDataHead = currenttunneldata;
	for (i = 38; i >= 0; i--) {
		currenttunneldata[i].next = &currenttunneldata[i + 1];
	}
	currenttunneldata[39].next = 0;
	for (s = 0; s < 40; s++) {
		TunnelData *sec = &currenttunneldata[39 - s];
#else
	currenttunneldata = tunnelDataHead;
	for (i = 38; i >= 0; i--) {
		tunnelDataHead[i].next = &tunnelDataHead[i + 1];
	}
	tunnelDataHead[39].next = 0;
	for (s = 0; s < 40; s++) {
		TunnelData *sec = &tunnelDataHead[39 - s];
#endif
		int next = s + 1;
		int q;
		sec->section = s;
		for (q = 0; q < 12; q++) {
			creditsSetQuad(sec, s, next, q);
		}
	}
	currenttunnelsection = 0;
}
void creditsBgReset(void)
{
	int i;
	int j;
	unsigned int *p;

	for (j = 0; j < 3; j++) {
		tunneltexnum[j] = preloadGetTexName(tunneltexturename[j])->texnum;
	}
	creditsRestartTunnel();

	p = (unsigned int *)credits_giftags;
	*p++ = 0x00008004;
	*p++ = 0x302e4000;
	*p++ = 0x00000412;
	*p++ = 0x00000000;

	p = (unsigned int *)credits_vif_load_mmtx;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c048004;

	p = (unsigned int *)credits_vif_entry_loadm;
	*p++ = 0x140007a8;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x11000000;

	p = (unsigned int *)credits_vif_load_giftags;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c018000 | ucode_loadgif[0];

	p = (unsigned int *)credits_vif_load_xyzw;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c048000 | ucode_loadxyzw[0];

	p = (unsigned int *)credits_vif_load_stnorm;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c048000 | ucode_loadst[0];

	p = (unsigned int *)credits_vif_load_rgba;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6e048000 | ucode_loadrgba[0];

	for (i = 0; i < 54; i++) {
		for (j = 0; j < 3; j++) {
			tunnel[i].data[j * 3 + 0] = 155 + (newrnd() % 100);
			tunnel[i].data[j * 3 + 1] = 155 + (newrnd() % 100);
			tunnel[i].data[j * 3 + 2] = 155 + (newrnd() % 100);
		}
	}

	randomsinewavetime = 0.0f;
	randomsinewaveintensity = 0.0f;
}
__asm__(".include \"asm/fn/creditsBgTick.s\"");
__asm__(".include \"asm/fn/getCreditTunnelPos.s\"");
__asm__(".include \"asm/fn/getCreditTunnelSection.s\"");
__asm__(".include \"asm/fn/creditsSetQuad.s\"");
__asm__(".include \"asm/fn/creditsSetST.s\"");
__asm__(".include \"asm/fn/creditsBgGfx.s\"");
void creditsTextReset(void)
{
	creditscampos[0] = 0.0f;
	creditspagetime = 0.0f;
	creditsTextIndex = 0;
	creditscampos[1] = 0.0f;
	creditscampos[2] = -10.0f;
	creditscamrotz = 0.0f;
}
__asm__(".include \"asm/fn/creditsTextTick.s\"");
__asm__(".include \"asm/fn/creditsCalcTextWave.s\"");
void creditsTextGfx(void)
{
	int x;
	int y;
	int i;
#ifndef VERSION_US_1_1
	const char **language;
#endif
	dlSetDitherMatrix(0);
	if (creditspagetime < creditswaittime) {
		return;
	}
	y = (int)creditsStartPos;
	i = creditsTextIndex;
	while (creditsText[i].type != 4) {
		if (creditsText[i].type == 0) {
			y += creditsText[i].unk0;
		} else {
			int tx;
			const char *str;
			textSelect(creditsText[i].unk0);
#ifdef VERSION_US_1_1
			str = (const char *)creditsText[i].id;
#else
			language = languages[cur_language];
			str = language[creditsText[i].id];
#endif
			switch (creditsText[i].type) {
			case 1:
				tx = 64;
				break;
			case 3:
				tx = 580 - textWidth(str);
				break;
			case 2:
				tx = 320 - textWidth(str) / 2;
				break;
			}
			x = tx + creditsCalcTextWave(y + textHeight(str) / 2);
			if (!creditsText[i].unk8) {
				textPrint(&x, &y, str, creditsText[i].unk4);
			} else {
				textOutline(x, y, str, creditsText[i].unk4, creditsText[i].unk8);
			}
		}
		i++;
	}
}

#ifndef VERSION_US_1_1
#ifdef VERSION_EU
__asm__("
\t.section .lit4\n
\t.word 0x3f99999a, 0x4883d600, 0x3dcccccd, 0x3f266666\n
\t.word 0x3c23d70a, 0x3f99999a, 0x3bc49ba6, 0x3b03126f\n
\t.word 0x40490fdb, 0x43a2f983, 0x40490fdb\n
");
#else
__asm__("
\t.section .lit4\n
\t.word 0x3f99999a, 0x4883d600, 0x3dcccccd, 0x3f266666\n
\t.word 0x3c23d70a, 0x3bc49ba6, 0x3b03126f, 0x40490fdb\n
\t.word 0x43a2f983, 0x40490fdb\n
");
#endif
#endif

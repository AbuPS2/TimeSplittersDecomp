/* TimeSplitters (USA) v2.00, text/text.c. */
typedef struct {
	void *entries;
	void *extra;
	void *grid;
	int height;
	int texnum;
	int linesize;
} Font;

typedef struct {
	int unk00[5];
	int texnum;
} TexInfo;

typedef struct {
	unsigned short x1, y1, x2, y2;
	signed char yoff, pad;
} FontChar;

typedef struct {
	unsigned short w, h;
	unsigned int pad[9];
} TextTexBufEntry;

typedef struct {
	unsigned int pad0;
	TextTexBufEntry *entries;
} TextTexBuf;

extern int lvlevelnum;
extern void preloadAddTexName(const char *name, void *arg);
extern TexInfo *preloadGetTexName(const char *name);
extern int textSelect(int idx);
extern int dlSetDitherMatrix(int mode);
extern int dlSetZB(int mode);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, int rgba);
extern TextTexBuf *thistexbuf;
void textSize(int *w, int *h, const char *s);
#ifdef VERSION_US_1_1
void textPrint(int *px, int *py, const char *s, int col);
#endif
int GetXOffset(const char *s);

extern char h09font[];
extern char h07font[];
extern char newsfont[];
extern char squarefont[];
extern char itckabelfont[];
extern char defaultfontextra[];
extern char defaultgrid[];
extern char newsfontextra[];
extern char newsgrid[];
extern char squarefontextra[];
extern char squaregrid[];
extern char itckabelfontextra[];
extern char itckabelgrid[];

extern int h09fontentries;
extern int h07fontentries;
extern int newsfontentries;
extern int squarefontentries;
extern int itckabelfontentries;
extern unsigned char text_reset_done __asm__("done.96");
extern Font *curfont;
extern char *s_font07;
extern char *s_newsfont;
extern char *s_font09;
extern char *s_squarefont;
extern char *s_itckabelfont;
extern unsigned char fontflags;
extern int fontcaps_texnum;

Font fonts[5] = {
	{ h09font, defaultfontextra, defaultgrid, 16, -1, 16 },
	{ h07font, defaultfontextra, defaultgrid, 12, -1, 13 },
	{ newsfont, newsfontextra, newsgrid, 16, -1, 20 },
	{ squarefont, squarefontextra, squaregrid, 14, -1, 15 },
	{ itckabelfont, itckabelfontextra, itckabelgrid, 17, -1, 12 },
};

#ifndef VERSION_US_1_1
__asm__(
	".pushsection .data,\"aw\",@progbits\n"
	"\t.globl ascii8to7\n"
	"ascii8to7:\n"
	"\t.word 0x5f5f215f, 0x5f5f5f5f, 0x5f615f5f, 0x5f5f2d5f\n"
	"\t.word 0x5f5f215f, 0x5f5f5f5f, 0x5f615f5f, 0x5f5f2d5f\n"
	"\t.word 0x5f5f205f, 0x5f5f5f5f, 0x5f615f5f, 0x5f5f2d5f\n"
	"\t.word 0x5f5f5f20, 0x5f5f5f5f, 0x5f205fb8, 0x205f5f5f\n"
	"\t.word 0x41414141, 0x43414141, 0x45454545, 0x49494949\n"
	"\t.word 0x4f4f4e44, 0x584f4f4f, 0x55555530, 0x20505955\n"
	"\t.word 0x61616161, 0x63616161, 0x65656565, 0x69696969\n"
	"\t.word 0x6f6f6e5f, 0x5f6f6f6f, 0x75757530, 0x79707975\n"
	"\t.globl asciicaps\n"
	"asciicaps:\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word 0x00000000, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word 0x00000600, 0x00000000, 0x00000000, 0x00000000\n"
	"\t.word 0x00000008, 0x00000000, 0x00080000, 0x07000000\n"
	"\t.word 0x05030102, 0x00000004, 0x04030102, 0x04030102\n"
	"\t.word 0x01020400, 0x00040503, 0x03010200, 0x09000104\n"
	"\t.word 0x05030102, 0x00000004, 0x04030102, 0x04030102\n"
	"\t.word 0x01020505, 0x00040503, 0x03010200, 0x04000104\n"
	"\t.globl capsinfo\n"
	"capsinfo:\n"
	"\t.word 0x00030600, 0x0003060a, 0x00030512, 0x00020519\n"
	"\t.word 0x00020820, 0x21080328, 0x3f0a0830, 0x6f060639\n"
	"\t.word 0x530c0f41, 0x00000000\n"
	"\t.popsection\n"
);
#endif

int texnum_text_gfx[10] = { 0 };

#ifdef VERSION_EU
__asm__(".include \"asm/data/text/text.c.0/sdata.s\"");
__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl fontcaps_texnum\n"
	"fontcaps_texnum:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);
#elif defined(VERSION_US_1_1)
int h09fontentries = 0x60;
int h07fontentries = 0x60;
Font *curfont __attribute__((section(".sdata"))) = fonts;
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.globl done.96\n"
	"done.96:\n"
	"\t.byte 0x00\n"
	"\t.globl fontflags\n"
	"fontflags:\n"
	"\t.byte 0x00, 0x00, 0x00\n"
	"\t.popsection\n"
);
#else
int h09fontentries = 0x60;
int h07fontentries = 0x60;
Font *curfont __attribute__((section(".sdata"))) = 0;
char *s_font07 = "host0:textures/misc/font07.qpm";
char *s_newsfont = "host0:textures/misc/newsfont.qpm";
char *s_font09 = "host0:textures/misc/font09.qpm";
char *s_squarefont = "host0:textures/misc/squarefont.qpm";
char *s_itckabelfont = "host0:textures/misc/itckabelfont.qpm";

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.globl done.96\n"
	"done.96:\n"
	"\t.byte 0x00\n"
	"\t.globl fontflags\n"
	"fontflags:\n"
	"\t.byte 0x00, 0x00, 0x00\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl fontcaps_texnum\n"
	"fontcaps_texnum:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);
#endif

void textPreload(void) {
#ifdef VERSION_US_1_1
	preloadAddTexName("host0:textures/misc/font07.qpm", 0);
	preloadAddTexName("host0:textures/misc/newsfont.qpm", 0);
	if (lvlevelnum != 104) {
		preloadAddTexName("host0:textures/misc/font09.qpm", 0);
		preloadAddTexName("host0:textures/misc/squarefont.qpm", 0);
		preloadAddTexName("host0:textures/misc/itckabelfont.qpm", 0);
	}
#else
	preloadAddTexName(s_font07, 0);
	preloadAddTexName(s_newsfont, 0);
	preloadAddTexName(s_squarefont, 0);
	if (lvlevelnum != 104) {
		preloadAddTexName(s_font09, 0);
		preloadAddTexName(s_itckabelfont, 0);
	}
#endif
}

void textRestart(void) {
#ifdef VERSION_US_1_1
	fonts[1].texnum = preloadGetTexName("host0:textures/misc/font07.qpm")->texnum;
	fonts[2].texnum = preloadGetTexName("host0:textures/misc/newsfont.qpm")->texnum;
	if (lvlevelnum != 104) {
		fonts[0].texnum = preloadGetTexName("host0:textures/misc/font09.qpm")->texnum;
		fonts[3].texnum = preloadGetTexName("host0:textures/misc/squarefont.qpm")->texnum;
		fonts[4].texnum = preloadGetTexName("host0:textures/misc/itckabelfont.qpm")->texnum;
	}
	fontflags = 0;
	textSelect(1);
#else
	fonts[1].texnum = preloadGetTexName(s_font07)->texnum;
	fonts[2].texnum = preloadGetTexName(s_newsfont)->texnum;
	fonts[3].texnum = preloadGetTexName(s_squarefont)->texnum;
	if (lvlevelnum != 104) {
		fonts[0].texnum = preloadGetTexName(s_font09)->texnum;
		fonts[4].texnum = preloadGetTexName(s_itckabelfont)->texnum;
	}
	fontcaps_texnum = fonts[3].texnum;
	fontflags = 0;
	textSelect(1);
	curfont = fonts;
#endif
}

void textReset(void) {
	if (!text_reset_done) {
		typedef struct {
			unsigned short x1, y1, x2, y2, unk08;
		} FontChar;
		FontChar *c;
		int i;
		c = (FontChar *)h09font;
		for (i = 0; i < h09fontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)h07font;
		for (i = 0; i < h07fontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)newsfont;
		for (i = 0; i < newsfontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)squarefont;
		for (i = 0; i < squarefontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		c = (FontChar *)itckabelfont;
		for (i = 0; i < itckabelfontentries; i++, c++) {
			c->x2++;
			c->y2++;
			c->x2 -= c->x1;
			c->y2 -= c->y1;
		}
		text_reset_done = 1;
	}
	textRestart();
}

void textEnd(void) {
}

int textSelect(int idx) {
	int prev = curfont - fonts;
	curfont = &fonts[idx];
	return prev;
}

typedef struct {
	int unk00;
	int unk04;
	int unk08;
} FontExtra;

#ifndef VERSION_US_1_1
typedef struct {
	unsigned char x;
	unsigned char w;
	unsigned char h;
	unsigned char ch;
} CapsInfo;

extern unsigned char ascii8to7[];
extern unsigned char asciicaps[];
extern CapsInfo capsinfo[];
#endif

#ifdef VERSION_US_1_1
int GetXOffset(const char *s)
{
	int c0;
	int offset = 0;
	int c1;
	int row, col;
	Font *f = curfont;
	FontExtra *extra = (FontExtra *)f->extra;
	c0 = (unsigned char)s[0] - 32;
	if ((unsigned int)c0 < 96) {
		offset = extra ? extra[c0].unk08 : 0;
		if (extra && f->grid) {
			c1 = (unsigned char)s[1];
			row = extra[c0].unk04;
			if (c1 != 0 && c1 != '\n') {
				c1 -= 32;
				if ((unsigned int)c1 < 96) {
					col = extra[c1].unk00;
					offset += ((int *)f->grid)[row * 11 + col];
				}
			}
		}
	}
	return offset;
}
#else
__asm__(".include \"asm/fn/GetXOffset.s\"");
#endif

extern int dlSetDitherMatrix(int mode);

#ifdef VERSION_US_1_1
void textOutline(int x, int y, const char *s, unsigned int fg, unsigned int outline) {
	int tx = x;
	int ty = y;
	int old = dlSetDitherMatrix(2);
	fontflags |= 0xc;
	tx = x - 2;
	ty = y;
	textPrint(&tx, &ty, s, outline);
	tx = x;
	ty = y - 1;
	textPrint(&tx, &ty, s, outline);
	tx = x + 2;
	ty = y;
	textPrint(&tx, &ty, s, outline);
	tx = x;
	ty = y + 1;
	textPrint(&tx, &ty, s, outline);
	fontflags &= ~4;
	tx = x;
	ty = y;
	textPrint(&tx, &ty, s, fg);
	dlSetDitherMatrix(old);
	fontflags &= ~8;
}
#else
__asm__(".include \"asm/fn/textOutline.s\"");
#endif

__asm__(
	"\t.pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/textPrint.s\"\n"
	"\t.popsection\n"
);

void textSize(int *w, int *h, const char *s);

int textWidth(const char *s) {
	int w, h;
	textSize(&w, &h, s);
	return w;
}

int textHeight(const char *s) {
	int w, h;
	textSize(&w, &h, s);
	return h;
}

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
#ifdef VERSION_US_1_1
	"\t.p2align 3\n"
#else
	"\t.p2align 4\n"
#endif
	"\t.popsection\n"
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/textSize.s\"\n"
#ifdef VERSION_US_1_1
	"\t.p2align 3\n"
#endif
	"\t.popsection\n"
);

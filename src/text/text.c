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

extern int lvlevelnum;
extern void preloadAddTexName(const char *name, void *arg);
extern TexInfo *preloadGetTexName(const char *name);
extern int textSelect(int idx);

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

#ifndef VERSION_US110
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
#elif defined(VERSION_US110)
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
#ifdef VERSION_US110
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
#ifdef VERSION_US110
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

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/textReset.s\"\n"
	"\t.popsection\n"
);

void textEnd(void) {
}

int textSelect(int idx) {
	int prev = curfont - fonts;
	curfont = &fonts[idx];
	return prev;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/GetXOffset.s\"\n"
	"\t.include \"asm/fn/textOutline.s\"\n"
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
#ifdef VERSION_US110
	"\t.p2align 3\n"
#else
	"\t.p2align 4\n"
#endif
	"\t.popsection\n"
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/textSize.s\"\n"
#ifdef VERSION_US110
	"\t.p2align 3\n"
#endif
	"\t.popsection\n"
);

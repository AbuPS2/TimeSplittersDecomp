/* TimeSplitters (USA) v2.00, front/frontred.c. */
typedef struct {
	const char *name;
	int lvl;
} LevelEntry;

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} Window;

extern Window window;
extern int joyNewBut(int pad);
extern void dlSetBlend(int mode);
extern void textPrint(int *x, int *y, const char *str, unsigned int col);

extern int curselect;
extern int numlevels;
extern int lvend;
extern const char textbox_dash[];
extern const char frontred_title[];
extern LevelEntry levels[6];

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl curselect\n"
	"curselect:\n"
	"\t.word 0x00000000\n"
	"frontred_title:\n"
	"\t.word 0x000a0a2d, 0x00000000\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl numlevels\n"
	"numlevels:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/frontredReset.s\"\n"
	"\t.popsection\n"
);

void frontredEnd(void) {
}

void frontredTick(void) {
	if (joyNewBut(0) & 0x4000) {
		if (curselect < numlevels - 1) {
			curselect++;
		}
	}
	if (joyNewBut(0) & 0x1000) {
		if (curselect > 0) {
			curselect--;
		}
	}
	if (joyNewBut(0) & 0x840) {
		lvend = levels[curselect].lvl;
	}
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/frontredGfx.s\"\n"
	"\t.popsection\n"
);

LevelEntry levels[6] = {
	{ textbox_dash, 1 },
	{ textbox_dash, 2 },
	{ textbox_dash, 3 },
	{ textbox_dash, 4 },
	{ textbox_dash, 7 },
	{ 0, 0 }
};

/* TimeSplitters (USA) v2.00, front/textbox.c. */
typedef struct {
	int x;
	int y;
	int w;
	int h;
	int unk10;
	int unk14;
	int len;
	unsigned char *chartab;
	int gridx;
	int gridy;
	int cx;
	int cy;
	char *buf;
	int maxlen;
	int unk38;
} StringEdit;

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} Window;

extern Window window;
extern StringEdit *textbox;
extern StringEdit tbinfo[4];

#ifdef VERSION_US_2_0
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl textbox\n"
	"textbox:\n"
	"\t.word 0x00000000\n"
	"\t.globl textbox_dash\n"
	"textbox_dash:\n"
	"\t.word 0x00000a2d\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl tbinfo\n"
	"tbinfo:\n"
	"\t.space 240\n"
	"\t.popsection\n"
);
#else
__asm__(
	".include \"asm/data/front/textbox.c.0/sdata.s\"\n"
	".include \"asm/data/front/textbox.c.0/bss.s\"\n"
#ifdef VERSION_US_1_1
	".include \"asm/data/front/textbox.c.0/rodata.s\"\n"
#endif
);
#endif

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/stringeditDraw.s\"\n"
	"\t.include \"asm/fn/stringeditTick.s\"\n"
	"\t.popsection\n"
);

extern unsigned char chartab1[56];
void stringeditSet(int idx);

void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int unk20, int x, int y) {
	stringeditSet(idx);
	textbox->maxlen = maxlen;
	textbox->buf = (char *)buf;
	textbox->x = x;
	textbox->y = y;
	textbox->gridx = 0;
	textbox->gridy = 0;
	textbox->len = 0;
	while (buf[textbox->len]) {
		textbox->len++;
	}
	textbox->unk10 = mode;
	textbox->unk14 = unk20;
	if (!x) {
		textbox->x = (window.xc - window.x0) - 140;
	}
	if (!y) {
		textbox->y = (window.yc - window.y0) - 46;
	}
	textbox->w = 280;
	textbox->h = 92;
	if (mode >= 3) {
		textbox->h = 79;
	}
	textbox->cx = 0;
	textbox->cy = 0;
	textbox->chartab = chartab1;
	textbox->unk38 = 0;
}

void stringeditSet(int idx) {
	textbox = &tbinfo[idx];
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\tnop\n"
	"\t.popsection\n"
);

int specialcharcol[4] = { 0, 3, 7, 9 };
int specialcharw[4] = { 3, 4, 2, 2 };

unsigned char chartab1[56] = {
	'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
	'Q','R','S','T','U','V','W','X','Y','Z','+','-','.','(',')','&',
	'?','1','2','3','4','5','6','7','8','9','0','!',0xfc,0xfc,0xfc,0xfd,
	0xfd,0xfd,0xfd,0xfe,0xfe,0xff,0xff,0
};

unsigned char chartab2[56] = {
	'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p',
	'q','r','s','t','u','v','w','x','y','z','+','-','.','(',')','&',
	'?','1','2','3','4','5','6','7','8','9','0','!',0xfc,0xfc,0xfc,0xfd,
	0xfd,0xfd,0xfd,0xfe,0xfe,0xff,0xff,0
};

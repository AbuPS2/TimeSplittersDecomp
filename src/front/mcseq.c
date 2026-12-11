/* TimeSplitters (USA) v2.00, front/mcseq.c. */
typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} Window;

typedef struct {
	int index;
	void *pages;
	void *boxes;
	unsigned int flags;
	int repeat_timer;
	int numpages;
	int nextpage_idx;
	void *nextpage;
} FrontDef;

typedef struct {
	void (*tick)(void *);
	void (*draw)(void *);
	int unk08;
	int unk0c;
} PageDef;

typedef struct {
	int unk00[8];
} MenuItem;

extern Window window;
extern FrontDef *front;
extern int cur_language;
extern char **languages[];

extern int joyMtapGetSlots(int port);
extern int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern char *strcpy(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern void zoomboxSet(int id, int *rect, int speed);
extern void frontPageSet(int idx, void *page);
extern char *mcseqSlotMakeName(int card);
extern int mcseqTick(void);
extern void mcseq_pageDraw(void *);
extern void mcseq_pageTick(void *);

extern int mcseq_state;
extern unsigned int mcseq_flags;
extern int mcseq_msgflags;
extern int mcseq_windowopened;
extern char *mcseq_title;
extern char *mcseq_titleact;
extern char *mcseq_msg;
extern char *mcseq_msg2;
extern int mcseq_pollcount;
extern int pollcounter;
extern int mcseq_extras;
extern int mcseq_extra[2];
extern int mcseq_controller;
extern int mcseq_user;
extern int mcseq_action;
extern void *mcseq_buffer;
extern int mcseq_length;
extern int mcseq_seek;
extern int mcseq_overwrite;
extern int mcseq_result;
extern int mcseq_statesuccess;
extern int mcseq_statefailure;
extern int pollcard;
extern int mcseq_curcard;
extern int availentries;
extern int useclusters;

extern char mcseq_slotname[32];
extern char mcseq_msgbuf[128];
extern char messageline1[256] __asm__("messageline1.161");
extern char messageline2[256] __asm__("messageline2.162");
extern char mcseq_filename[128];
extern int mcseq_pollcards[8];
extern int mcseq_cards[8];
extern int mcseq_free[8];
extern int mcseq_states[8];
extern MenuItem mi_msgs[12];
extern char slotnames[8][32];
extern PageDef mcseq_page;

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/mcseqSlotMakeName.s\"\n"
	"\t.popsection\n"
);

char *mcseqSlotGetLongName(void) {
	if (mcseq_curcard == -1) {
		return 0;
	}
	return mcseqSlotMakeName(mcseq_curcard);
}

char *mcseqSlotGetShortName(void) {
#ifdef VERSION_US_1_1
	return mcseqSlotMakeName(mcseq_curcard);
#else
	int skip = strlen(languages[cur_language][1460 / 4]) + 1;
	return mcseqSlotMakeName(mcseq_curcard) + skip;
#endif
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/mcseqTick.s\"\n"
	"\t.popsection\n"
);

void mcseqWindowSet(void) {
	int rect[4];
	int dx = window.w / 8;
	int dy = window.h / 4;
	rect[0] = dx;
	rect[1] = dy;
	rect[2] = window.x1 - dx;
	rect[3] = window.y1 - dy;
	zoomboxSet(0, rect, 10368);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/mcseq_pageDraw.s\"\n"
	"\t.include \"asm/fn/mcseq_pageTick.s\"\n"
	"\t.popsection\n"
);

void mcseqWindowOpen(void) {
	mcseqWindowSet();
	*(unsigned char *)&mcseq_windowopened = 1;
}

void mcseqWindowClose(void) {
	if (*(unsigned char *)&mcseq_windowopened) {
		front->numpages--;
	}
	*(unsigned char *)&mcseq_windowopened = 0;
}

int mcseqGetRequiredSpace(void) {
	return useclusters;
}

int mcseqGetResult(void) {
	return mcseq_result;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/mcseqGetState.s\"\n"
	"\t.popsection\n"
);

void mcseqLoad(int user, char *title, char *activeTitle, const char *filename,
	       void *buffer, int length, int seek)
{
	mcseq_user = user;
	mcseq_extras = 0;
	mcseq_controller = 0;
	mcseq_action = 0;
	strcpy(mcseq_filename, filename);
	mcseq_buffer = buffer;
	mcseq_length = length;
	mcseq_flags &= 6;
	mcseq_seek = seek;
	mcseq_state = 4;
	if (title) {
		mcseq_title = title;
		if (activeTitle) {
			title = activeTitle;
		}
		mcseq_titleact = title;
		if (!*(unsigned char *)&mcseq_windowopened) {
			mcseqWindowOpen();
			frontPageSet(front->numpages, &mcseq_page);
		}
	}
}

void mcseqSave(int user, char *title, char *activeTitle, const char *filename,
	       void *buffer, int length, int seek)
{
	mcseq_user = user;
	mcseq_action = 1;
	mcseq_extras = 0;
	mcseq_controller = 0;
	strcpy(mcseq_filename, filename);
	mcseq_buffer = buffer;
	mcseq_length = length;
	mcseq_flags &= 6;
	mcseq_seek = seek;
	mcseq_state = 4;
	if (title) {
		mcseq_title = title;
		if (activeTitle) {
			title = activeTitle;
		}
		mcseq_titleact = title;
		if (!*(unsigned char *)&mcseq_windowopened) {
			mcseqWindowOpen();
			frontPageSet(front->numpages, &mcseq_page);
		}
	}
}

void mcseqController(int c) {
	mcseq_controller = c;
}

void mcseqAddOption(int opt) {
	mcseq_extra[mcseq_extras++] = opt;
}

void mcseqPollLoop(void) {
	mcseq_pollcount = 0;
	if (mcseq_curcard != -1) {
		mcseq_state = 23;
#ifdef VERSION_EU
		pollcounter = 50;
#else
		pollcounter = 60;
#endif
	} else {
		mcseq_pollcount = 1;
	}
}

int mcseqPollCount(void) {
	return mcseq_pollcount;
}

void mcseqUnvalidateCards(void) {
	int i;
	for (i = 0; i < 8; i++) {
		mcseq_cards[i] = 1;
	}
	mcseq_curcard = -1;
	mcseq_flags &= ~6U;
}

int mcseqGetCurCard(void) {
	return mcseq_curcard;
}

void mcseqSetCurCard(int card) {
	mcseq_cards[card] = 1;
	mcseq_flags &= ~6U;
	mcseq_curcard = card;
}

int mcseqGetNumCards(void) {
	int count = 0;
	int i;
	for (i = 0; i < 8; i++) {
		if (mcseq_cards[i] >= 4) {
			count++;
		}
	}
	return count;
}

void mcseqMake(void) {
	mcseqUnvalidateCards();
	*(unsigned char *)&mcseq_windowopened = 0;
	mcseq_controller = 0;
	mcseq_extras = 0;
}

void mcseqMessage(int flags, const char *s1, const char *s2) {
	if (s1) {
		strncpy(messageline1, s1, 255);
	}
	messageline1[255] = '\0';
	if (s2) {
		strncpy(messageline2, s2, 255);
	}
	messageline2[255] = '\0';
	mcseq_msg = messageline1;
	mcseq_msg2 = messageline2;
	mcseq_msgflags = flags;
	mcseq_state = 3;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/mcseqGetMsg.s\"\n"
	"\t.popsection\n"
);

#if defined(VERSION_US_1_1) || defined(VERSION_EU)
__asm__(
	".include \"asm/data/front/mcseq.c.0/data.s\"\n"
	".include \"asm/data/front/mcseq.c.0/rodata.s\"\n"
	".include \"asm/data/front/mcseq.c.0/sdata.s\"\n"
	".include \"asm/data/front/mcseq.c.0/sbss.s\"\n"
	".include \"asm/data/front/mcseq.c.0/bss.s\"\n"
);
#else
unsigned int mcseq_slotcolours[10] = {
	0x0a0a2080, 0x002a2a80, 0x180a2080, 0x2a0a0a80,
	0x180a2080, 0x0a0a2080, 0x002a2a80, 0x2d002a80,
	0x20202040, 0x00000000
};

MenuItem mi_msg = { { 0, 0, 0x00100000, 0, 0, 0, 0, 0 } };
MenuItem mi_card = { { 0, 0, 0x00100000, 0, 0, 0, 0, 0 } };
PageDef mcseq_page = { mcseq_pageTick, mcseq_pageDraw, 0, 0 };

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x250a7325, 0x73252073, 0x0073250a, 0\n"
	"\t.word 0x5341422f, 0x2d53554c, 0x39303032, 0x53542d30\n"
	"\t.word 0x504f2d31, 0x00000054, 0, 0\n"
	"\t.word (mcseqTick + 0x6c), (mcseqTick + 0x40), (mcseqTick + 0x48), (mcseqTick + 0x64)\n"
	"\t.word (mcseqTick + 0xb8), (mcseqTick + 0x1b8), (mcseqTick + 0x24c), (mcseqTick + 0x2b0)\n"
	"\t.word (mcseqTick + 0x400), (mcseqTick + 0x45c), (mcseqTick + 0x4f0), (mcseqTick + 0x5e8)\n"
	"\t.word (mcseqTick + 0x62c), (mcseqTick + 0x664), (mcseqTick + 0x694), (mcseqTick + 0x7a0)\n"
	"\t.word (mcseqTick + 0x7d4), (mcseqTick + 0x87c), (mcseqTick + 0xa5c), (mcseqTick + 0x8dc)\n"
	"\t.word (mcseqTick + 0x8ec), (mcseqTick + 0x900), (mcseqTick + 0x934), (mcseqTick + 0x958)\n"
	"\t.word (mcseqTick + 0x9b0), 0, 0, 0\n"
	"\t.word (mcseqTick + 0xa5c), (mcseqTick + 0xa0), (mcseqTick + 0xac), (mcseqTick + 0xac)\n"
	"\t.word (mcseqTick + 0xac), (mcseqTick + 0xac), (mcseqTick + 0xac), (mcseqTick + 0xac)\n"
	"\t.word (mcseq_pageTick + 0x680), (mcseq_pageTick + 0x680), (mcseq_pageTick + 0x680), (mcseq_pageTick + 0x574)\n"
	"\t.word (mcseq_pageTick + 0x680), (mcseq_pageTick + 0x680), (mcseq_pageTick + 0x70), (mcseq_pageTick + 0x78)\n"
	"\t.word (mcseq_pageTick + 0x78), (mcseq_pageTick + 0x680), (mcseq_pageTick + 0x574), 0\n"
	"\t.word (mcseqGetState + 0x34), (mcseqGetState + 0x34), (mcseqGetState + 0x3c), (mcseqGetState + 0x84)\n"
	"\t.word (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84)\n"
	"\t.word (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84)\n"
	"\t.word (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84)\n"
	"\t.word (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x84)\n"
	"\t.word (mcseqGetState + 0x84), (mcseqGetState + 0x84), (mcseqGetState + 0x74), (mcseqGetState + 0x74)\n"
	"\t.word 0x250a7325, 0x73252073, 0x0000002e, 0\n"
	"\t.word 0x250a7325, 0x73250a73, 0x0000000a, 0\n"
	"\t.word 0x250a7325, 0x73250a73, 0x0a73250a, 0x00007325\n"
	"\t.word 0x250a7325, 0x73250a73, 0x73250a2e, 0x20642520\n"
	"\t.word 0x250a7325, 0x00000073, 0x250a7325, 0x73250a73\n"
	"\t.word 0x73250a2e, 0x20642520, 0x250a7325, 0x73250a73\n"
	"\t.word 0, 0, 0, 0\n"
	"\t.word (mcseqGetMsg + 0x40), (mcseqGetMsg + 0x60), (mcseqGetMsg + 0xa0), (mcseqGetMsg + 0xf0)\n"
	"\t.word (mcseqGetMsg + 0x110), (mcseqGetMsg + 0x130), (mcseqGetMsg + 0x150), (mcseqGetMsg + 0x184)\n"
	"\t.word (mcseqGetMsg + 0x1a4), (mcseqGetMsg + 0x1c4), (mcseqGetMsg + 0x1e4), (mcseqGetMsg + 0x23c)\n"
	"\t.word (mcseqGetMsg + 0x2b4), 0\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl mcseq_state\n"
"mcseq_state:\n"
	"\t.word 0x00000001, 0x00000000, 0x3f207325, 0x00003f3f\n"
	"\t.word 0x0000002f, 0x00000000, 0x0a0a7325, 0x00007325\n"
	"\t.globl mcseq_flags\n"
"mcseq_flags:\n"
	"\t.word 0x00000000\n"
	"\t.globl mcseq_msgflags\n"
"mcseq_msgflags:\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl mcseq_windowopened\n"
"mcseq_windowopened:\n"
	"\t.space 4\n"
	"\t.globl mcseq_title\n"
"mcseq_title:\n"
	"\t.space 4\n"
	"\t.globl mcseq_titleact\n"
"mcseq_titleact:\n"
	"\t.space 4\n"
	"\t.globl mcseq_msg\n"
"mcseq_msg:\n"
	"\t.space 4\n"
	"\t.globl mcseq_msg2\n"
"mcseq_msg2:\n"
	"\t.space 4\n"
	"\t.globl mcseq_pollcount\n"
"mcseq_pollcount:\n"
	"\t.space 4\n"
	"\t.globl pollcounter\n"
"pollcounter:\n"
	"\t.space 4\n"
	"\t.globl mcseq_extras\n"
"mcseq_extras:\n"
	"\t.space 4\n"
	"\t.globl mcseq_extra\n"
"mcseq_extra:\n"
	"\t.space 4\n"
	"\t.globl mcseq_controller\n"
"mcseq_controller:\n"
	"\t.space 4\n"
	"\t.globl mcseq_user\n"
"mcseq_user:\n"
	"\t.space 4\n"
	"\t.globl mcseq_action\n"
"mcseq_action:\n"
	"\t.space 4\n"
	"\t.globl mcseq_buffer\n"
"mcseq_buffer:\n"
	"\t.space 4\n"
	"\t.globl mcseq_length\n"
"mcseq_length:\n"
	"\t.space 4\n"
	"\t.globl mcseq_seek\n"
"mcseq_seek:\n"
	"\t.space 4\n"
	"\t.globl mcseq_overwrite\n"
"mcseq_overwrite:\n"
	"\t.space 4\n"
	"\t.globl mcseq_result\n"
"mcseq_result:\n"
	"\t.space 4\n"
	"\t.globl mcseq_statesuccess\n"
"mcseq_statesuccess:\n"
	"\t.space 4\n"
	"\t.globl mcseq_statefailure\n"
"mcseq_statefailure:\n"
	"\t.space 4\n"
	"\t.globl pollcard\n"
"pollcard:\n"
	"\t.space 4\n"
	"\t.globl mcseq_curcard\n"
"mcseq_curcard:\n"
	"\t.space 4\n"
	"\t.globl availentries\n"
"availentries:\n"
	"\t.space 4\n"
	"\t.globl useclusters\n"
"useclusters:\n"
	"\t.space 4\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl mcseq_slotname.90\n"
"mcseq_slotname.90:\n"
	"\t.space 32\n"
	"\t.globl msg.100\n"
"msg.100:\n"
	"\t.space 128\n"
	"\t.globl messageline1.161\n"
"messageline1.161:\n"
	"\t.space 256\n"
	"\t.globl messageline2.162\n"
"messageline2.162:\n"
	"\t.space 256\n"
	"\t.globl mcseq_filename\n"
"mcseq_filename:\n"
	"\t.space 128\n"
	"\t.globl mcseq_pollcards\n"
"mcseq_pollcards:\n"
	"\t.space 32\n"
	"\t.globl mcseq_cards\n"
"mcseq_cards:\n"
	"\t.space 32\n"
	"\t.globl mcseq_free\n"
"mcseq_free:\n"
	"\t.space 32\n"
	"\t.globl mcseq_states\n"
"mcseq_states:\n"
	"\t.space 32\n"
	"\t.globl mi_msgs\n"
"mi_msgs:\n"
	"\t.space 384\n"
	"\t.globl slotnames\n"
"slotnames:\n"
	"\t.space 256\n"
	"\t.popsection\n"
);
#endif

/* TimeSplitters (USA) v2.00, menu/menu.c. */
typedef struct MenuItem {
	void *text;
	unsigned char xalign;
	unsigned char pad05;
	unsigned short x;
	struct MenuItem *xref;
	unsigned char yalign;
	unsigned char pad0d;
	unsigned short y;
	struct MenuItem *yref;
	unsigned char flags;
	unsigned char pad15[3];
	void *func;
	void *arg;
} MenuItem;

typedef struct Menu {
	char *title;
	unsigned char numitems;
	unsigned char pad05[3];
	MenuItem *focus;
	void *unk0c;
} Menu;

typedef struct {
	int joynum;
	int pad[199];
	int crosshair;
	int pad204[2];
	float crosshair_x;
	float crosshair_y;
} Player;

typedef struct {
	int x;
	int y;
	int pad08;
	int w;
	int xoff;
	int yoff;
	int pad18[2];
	int h;
	int w2;
} Window;

extern void text_data_split(void);
extern char **languages[];
extern Window window;
extern Player *currentplayer;
extern int debugmenuGetJoyMode(void);
extern void debugmenuEnd(void);
extern int joyNewBut(int joy);
extern void joyClearAll(int joy);
extern void joyClearButs(int joy, int mask);
extern void textSize(int *w, int *h, char *text);
extern void textPrint(int *x, int *y, char *text, unsigned int rgba);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int rgba);
extern void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int c1, unsigned int c2);

Menu *menustack[10] = { 0 };
Menu *debugmenustack[10] = { 0 };
int menu_stackpos = 0;
int debugmenu_stackpos = 0;
Menu *curmenu = 0;
Menu *debugcurmenu = 0;
int debugmode = 0;
char *in_message = 0;
void (*in_message_ticker)(void) = 0;

/* Split boundary helper for debugmenu/ontext until sections.tsv split is adjusted */
static const int on_str_pad = 0;
static const int on_str_word = 0x000a6e4f;

/* Language index GP variable */
extern int cur_language;

void toggledebug(void) {
	int i;
	Menu *tmp_cur;
	int tmp_pos;
	for (i = 0; i < 10; i++) {
		Menu *m = menustack[i];
		menustack[i] = debugmenustack[i];
		debugmenustack[i] = m;
	}
	tmp_pos = menu_stackpos;
	menu_stackpos = debugmenu_stackpos;
	debugmenu_stackpos = tmp_pos;
	tmp_cur = curmenu;
	curmenu = debugcurmenu;
	debugcurmenu = tmp_cur;
	debugmode = 1 - debugmode;
}

void focusnext(void) {
	MenuItem *first = 0;
	MenuItem *next = 0;
	int found = 0;
	int i;
	for (i = 0; i < curmenu->numitems; i++) {
		MenuItem *it = &((MenuItem *)(curmenu + 1))[i];
		if (it->flags & 1) {
			if (!first) {
				first = it;
			}
			if (!next) {
				if (found) {
					next = it;
				}
			}
			if (it == curmenu->focus) {
				found = 1;
			}
		}
	}
	curmenu->focus = next ? next : first;
}

void focusprev(void) {
	MenuItem *last = 0;
	MenuItem *prev = 0;
	int found = 0;
	int i = curmenu->numitems - 1;
	for (; i >= 0; i--) {
		MenuItem *it = &((MenuItem *)(curmenu + 1))[i];
		if (it->flags & 1) {
			if (!last) {
				last = it;
			}
			if (!prev) {
				if (found) {
					prev = it;
				}
			}
			if (it == curmenu->focus) {
				found = 1;
			}
		}
	}
	curmenu->focus = prev ? prev : last;
}

int istext(unsigned int ptr) {
	return ptr > (unsigned int)text_data_split;
}

void *gettextfromfunction(void *(*fn)(MenuItem *), MenuItem *it) {
	return fn(it);
}

void menuitemCalcSize(MenuItem *it, int *sz) {
	unsigned int text = (unsigned int)it->text;
	if (!istext(text)) {
		text = (unsigned int)gettextfromfunction((void *(*)(MenuItem *))text, it);
	}
#ifndef VERSION_US_1_1
	if ((int)text < 1246) {
		text = (unsigned int)languages[cur_language][(int)text];
	}
#endif
	textSize(sz, sz + 1, (char *)text);
}

int menuitemCalcPos(int align, int x, int sz, int r1, int r2) {
	int res = 0;
	switch (align) {
	case 0:
		res = x;
		break;
	case 1:
		res = r1 + x;
		break;
	case 2:
		res = (r1 + r2) / 2 + x;
		break;
	case 3:
		res = r2 + x;
		break;
	case 4:
		res = (r1 + x) - sz / 2;
		break;
	case 5:
		res = ((r1 + r2) / 2 + x) - sz / 2;
		break;
	case 6:
		res = (r2 + x) - sz / 2;
		break;
	case 7:
		res = (r1 + x) - sz;
		break;
	case 8:
		res = ((r1 + r2) / 2 + x) - sz;
		break;
	case 9:
		res = (r2 + x) - sz;
		break;
	}
	return res;
}

void menuitemInit(MenuItem *it) {
	int sz[2];
	int refsz[2];
	int refpos = 0;
	MenuItem *ref;
	menuitemCalcSize(it, sz);
	ref = it->xref;
	if (ref) {
		menuitemCalcSize(ref, refsz);
		refpos = ref->x;
	}
	it->x = menuitemCalcPos(it->xalign, it->x, sz[0], refpos, refpos + refsz[0]);
	it->xalign = 0;
	ref = it->yref;
	if (ref) {
		menuitemCalcSize(ref, refsz);
		refpos = ref->y;
	}
	it->y = menuitemCalcPos(it->yalign, it->y, sz[1], refpos, refpos + refsz[1]);
	it->yalign = 0;
}

void menuEnd(void);
void focusprev(void);

void menuStart(Menu *m) {
	int i;
	int pos;
	if (debugmenuGetJoyMode() == 1 && !debugmode) {
		toggledebug();
	}
	pos = menu_stackpos;
	menustack[pos] = m;
	menu_stackpos = pos + 1;
	curmenu = m;
	for (i = 0; i < curmenu->numitems; i++) {
		menuitemInit(&((MenuItem *)(curmenu + 1))[i]);
	}
	if (!curmenu->focus) {
		focusnext();
	}
	joyClearAll(currentplayer->joynum);
}

void menuEnd(void) {
	menu_stackpos--;
	if (menu_stackpos == 0) {
		if (debugmenuGetJoyMode() == 1) {
			toggledebug();
			debugmenuEnd();
		}
		curmenu = 0;
	} else {
		curmenu = menustack[menu_stackpos - 1];
	}
	joyClearAll(currentplayer->joynum);
}

void menuTick(void) {
	if (curmenu != 0) {
		if (joyNewBut(currentplayer->joynum) & 0x1000) {
			focusprev();
		}
		if (joyNewBut(currentplayer->joynum) & 0x4000) {
			focusnext();
		}
		if (joyNewBut(currentplayer->joynum) & 0x40) {
			MenuItem *item = curmenu->focus;
			unsigned char flags = item->flags;

			if (flags & 4) {
				((void (*)(MenuItem *))item->func)(item);
			} else if (flags & 0x40) {
				menuStart((Menu *)item->func);
			} else if (flags & 0x80) {
				menuEnd();
			}
		}
		if (joyNewBut(currentplayer->joynum) & 0x800) {
			menuEnd();
		}
	}
}

void menuitemGfx(MenuItem *it) {
	int pos[2];
	unsigned int col;
	unsigned int text;
	pos[0] = window.x + it->x;
	pos[1] = window.yoff + it->y;
	if (it == curmenu->focus || ((it->flags & 2) && (MenuItem *)it->func == curmenu->focus)) {
		col = 0x557f557f;
	} else {
		col = 0x007f0070;
	}
	text = (unsigned int)it->text;
	if (!istext(text)) {
		text = (unsigned int)gettextfromfunction((void *(*)(MenuItem *))text, it);
	}
#ifndef VERSION_US_1_1
	if ((int)text < 1246) {
		text = (unsigned int)languages[cur_language][(int)text];
	}
#endif
	textPrint(&pos[0], &pos[1], (char *)text, col);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/menuGfx.s\"\n"
	"\t.popsection\n"
	".pushsection .lit4,\"aw\",@progbits\n"
	"\t.word 0x3f4ccccd\n"
	"\t.popsection\n"
);

void menuEndMessage(void);

void menuDefMsgWaitFunc(void) {
	if (joyNewBut(currentplayer->joynum) & 0x8f0) {
		joyClearButs(currentplayer->joynum, 0xffff);
		menuEndMessage();
	}
}

void menuStartMessage(char *msg, void (*tick)(void)) {
	if (!in_message) {
		in_message = msg;
		in_message_ticker = tick;
		joyClearButs(currentplayer->joynum, 0xffff);
	}
}

void menuEndMessage(void) {
	in_message = 0;
	in_message_ticker = 0;
}

void menuTextBoxGfx(void) {
	int w;
	int h;
	int x;
	int y;
	if (!in_message) {
		return;
	}
	textSize(&w, &h, in_message);
	x = window.x + (((window.w - w) - 12) >> 1);
	y = window.yoff + (((window.h - h) - 4) >> 1);
	guiDrawBox(x, y, x + w + 11, y + h + 3, 0x007f0070, 0x00200060);
	x += 6;
	y += 2;
	textPrint(&x, &y, in_message, 0x007f0070);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.asciz \"ViewProp\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);

/* TimeSplitters (USA) v2.00, mapmaker/mm_menus.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[20];
    int x, y, w, h, closing;
} ZoomBox;

int joyNewBut(int player);
void mmBackupMap(void);
void *memset(void *s, int c, unsigned int n);
void gameDeferedReset(void *parms);
void stringeditDraw(int a0, void *page, int a2);

typedef struct {
    u16 x, y, w, h;
} FrontBox;

typedef struct {
    u16 text;
    u16 unk2;
    u16 flags;
    u16 pad6;
    u16 id;
    u16 itemflags;
    void *data;
    u16 dir[4];
    u32 unk18;
    u32 unk1c;
} MenuItem;

typedef struct {
    u16 w;
    u16 h;
    u16 id;
    u16 flags;
    u32 unk8;
    u8 cur[4];
} MenuBox;

typedef struct {
    int step;
    int min;
    int max;
    u32 flags;
} GvVal;

typedef struct {
    u16 *pageptr;
    u16 cur;
    u16 unk6;
    int unk8;
    int unkc;
} PageInfo;

typedef struct {
    int curpage_idx;
    PageInfo *pages;
    int unk8;
    u32 flags;
    int joyhold;
    int numpages;
    int pad18[4];
    void (*cursor_fn)(void);
} FrontState;

typedef struct {
    int x;
    int pad4[4];
    int y_or_pad;
} WindowInfo;

#define window_w (*(int *)((u8 *)&window + 20))

extern ZoomBox zoomboxes[];
#ifdef VERSION_EU
extern char msgbox_msg[] __asm__("msgbox_msg__01fc0480");
extern int msgbox_state;
extern int msgbox_colour __asm__("msgbox_colour__003ca234");
extern int (*msgbox_func)(void) __asm__("msgbox_func__003ca230");
extern int msgbox_saveflags;
#elif defined(VERSION_US_1_1)
extern char msgbox_msg[] __asm__("msgbox_msg__01fbc038");
extern int msgbox_state;
extern int msgbox_colour __asm__("msgbox_colour__003a4724");
extern int (*msgbox_func)(void) __asm__("msgbox_func__003a4720");
extern int msgbox_saveflags;
#else
extern char msgbox_msg[] __asm__("msgbox_msg__01fc3a00");
extern int msgbox_state;
extern int msgbox_colour __asm__("msgbox_colour__003b002c");
extern int (*msgbox_func)(void) __asm__("msgbox_func__003b0028");
extern int msgbox_saveflags;
#endif
typedef struct {
    u8 pad0[32];
    int unk20;
    int unk24;
} MmTextBox;

extern u32 editflags;
#ifdef VERSION_EU
extern unsigned char mfstate__003ca240;
#define mm_mfstate mfstate__003ca240
extern FrontState *front;
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003ca254");
#elif defined(VERSION_US_1_1)
extern unsigned char mfstate__003a4730;
#define mm_mfstate mfstate__003a4730
extern FrontState *front;
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003a4744");
#else
extern unsigned char mfstate__003b0038;
#define mm_mfstate mfstate__003b0038
extern FrontState *front;
extern MmTextBox *textbox;
extern int curmapentry __asm__("curmapentry__003b004c");
#endif
void mmClearMap(void);
void mmInitView(void);
void stringeditTick(int mode, void *page);
extern int menusize[];
extern int pagemargins[];
extern u8 flashalpha;
extern u8 mmmain_page[];
extern u8 settings_menu[];
extern u8 mapsettings_menu[];
int menumake(void *boxes, void *m);
extern WindowInfo window;

void zoomboxGfx(int idx);
void guiDrawFormattedText(char *s, int x, int y, int align, int col, int maxw);
int joyNewBut(int pad);
void mmClampMouse(int *rect);
int soundStart(int id, int a1);
void zoomboxTick(int idx);
FrontBox *frontGetBox(PageInfo *page, u16 id);
void frontGetPageSize(PageInfo *page, int *sz);
void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, int col);
void dlFillRectangle(int x1, int y1, int x2, int y2, int col);
void menuitemHighlight(PageInfo *page);
void guiDrawImage(int img, float x, float y, int col);
MenuItem *menuitem(void *m, u16 id);
MenuBox *isinlist(void *m, u16 id);
void gvSetValue(GvVal *gv, int val);
void mmDrawCursor(void);
void mmExitMenu(PageInfo *page);
extern GvVal gv_tune;
extern u8 disptunenums[];

void frontPageSet(int idx, void *pd);

__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/data.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/sdata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/sbss.s\"");
__asm__(".include \"asm/data/mapmaker/mm_menus.c.0/bss.s\"");

void mmExitMenu(PageInfo *page) {
    FrontState *f = front;
    page->pageptr[4] = page->cur;
    if (--f->numpages == 0) {
        editflags &= ~8;
        f->flags |= 3;
        f->cursor_fn = mmDrawCursor;
    }
    if (editflags & 8) {
        f->flags = (int)f->flags & ~3;
    }
}
__asm__(".include \"asm/fn/drawmenuitemtext.s\"");
__asm__(".include \"asm/fn/draw_mi.s\"");
__asm__(".include \"asm/fn/menuitemmake.s\"");
__asm__(".include \"asm/fn/menulistmake.s\"");
__asm__(".include \"asm/fn/menumake.s\"");
#ifdef VERSION_EU
static void menutick(PageInfo *page, void *m) __asm__("menutick__0024c6e8");
#elif defined(VERSION_US_1_1)
static void menutick(PageInfo *page, void *m) __asm__("menutick__00249d80");
#else
static void menutick(PageInfo *page, void *m) __asm__("menutick__0024c3a8");
#endif
static void menutick(PageInfo *page, void *m) {
    MenuItem *mi;
    MenuBox *box;
    int dir;
    if (!page->cur) return;
    mi = menuitem(m, page->cur);
    if (!mi) return;
    for (dir = 0; dir < 4; dir++) {
        if (front->flags & (4 << dir)) {
            if (mi->dir[dir]) {
                soundStart(140, 0);
                page->cur = mi->dir[dir];
                break;
            }
        }
    }
    box = isinlist(m, page->cur);
    if (box) {
        u8 *curs = box->cur;
        MenuItem *items = (MenuItem *)(box + 1);
        int idx = mi - items;
        int diff = idx - curs[front->curpage_idx];
        if (diff < 2) {
            int nv = idx - 2;
            curs[front->curpage_idx] = (nv >= 0) ? nv : 0;
        } else if (diff >= box->h - 2) {
            curs[front->curpage_idx] = (idx - (u8)box->h) + 3;
        }
        if (idx >= box->w - 2) {
            curs[front->curpage_idx] = (u8)box->w - (u8)box->h;
        }
    }
    if ((front->flags & 0x30) && (mi->itemflags & 4)) {
        if (!(mi->itemflags & 0x40)) {
            int step = front->joyhold;
            if (((GvVal *)mi->data)->flags & 2) {
                step *= 655;
            }
            step >>= 5;
            if (step) {
                soundStart(141, 0);
                gvSetValue((GvVal *)mi->data, ((GvVal *)mi->data)->step + step);
                return;
            }
        } else {
            soundStart(142, 0);
        }
    }
    if (!(mi->itemflags & 0x40) && (joyNewBut(0) & 0x40)) {
        if (mi->id == 0x8000) {
            soundStart(142, 0);
            mmExitMenu(page);
            return;
        }
        if (mi->itemflags & 1) {
            soundStart(140, 0);
            frontPageSet(front->numpages, mi->data);
            page->pageptr[4] = page->cur;
        }
        return;
    }
    if (!(joyNewBut(0) & 0x10)) {
        return;
    }
    if (!menuitem(m, 0x8000)) {
        return;
    }
    soundStart(142, 0);
    mmExitMenu(page);
}

#ifdef VERSION_EU
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0024c9b0");
#elif defined(VERSION_US_1_1)
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0024a048");
#else
static void pagebackgroundGfx(PageInfo *page) __asm__("pagebackgroundGfx__0024c670");
#endif
static void pagebackgroundGfx(PageInfo *page) {
    FrontBox *b = frontGetBox(page, page->cur);
    if (page->unkc > 0) {
        int col;
        frontGetPageSize(page, menusize);
        menusize[3] += 2;
        if (front->flags & 2) {
            int h = menusize[3];
            pagemargins[0] = menusize[1] << 16;
            pagemargins[1] = h << 16;
            pagemargins[2] = menusize[0] << 16;
            pagemargins[3] = menusize[2] << 16;
        }
        menusize[0] -= 36;
        menusize[2] += 10;
        col = ((page - front->pages) == (front->numpages - 1)) ? 0x7f7f7f7f : 0x3f3f3f7f;
        zoomboxDraw(menusize[0], menusize[1], menusize[2], menusize[3], 10368, col);
    }
    if ((page - front->pages) == (front->numpages - 1)) {
        if (b != 0) {
            int r[4];
            r[0] = menusize[0] + 2;
            r[1] = window.y_or_pad + b->y + 1;
            r[2] = menusize[2] - 2;
            r[3] = window.y_or_pad + b->y + b->h - 1;
            dlFillRectangle(r[0], r[1], r[2], r[3], flashalpha | 0x8000);
            if (0) { *(volatile int *)r; }
        }
        menuitemHighlight(page);
        if (b != 0 && page->cur != 0x8000) {
            guiDrawImage(3, (float)(window.x + b->x - 30), (float)(window.y_or_pad + b->y + 2), flashalpha | 0x7f7f7f00);
        }
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

int mmGetTuneNum(void) {
    return disptunenums[gv_tune.step];
}

void mmSetTuneNum(int tune) {
    unsigned int i;
    for (i = 0; i < 24; i++) {
        if (disptunenums[i] == tune) {
            gvSetValue(&gv_tune, i);
        }
    }
}
#ifdef VERSION_EU
int messageGetState(void) __asm__("messageGetState__0024cc48");
#elif defined(VERSION_US_1_1)
int messageGetState(void) __asm__("messageGetState__0024a2e0");
#else
int messageGetState(void) __asm__("messageGetState__0024c908");
#endif
int messageGetState(void) { return msgbox_state; }

#ifdef VERSION_EU
void message_pageDraw(void) __asm__("message_pageDraw__0024cc50");
#elif defined(VERSION_US_1_1)
void message_pageDraw(void) __asm__("message_pageDraw__0024a2e8");
#else
void message_pageDraw(void) __asm__("message_pageDraw__0024c910");
#endif
void message_pageDraw(void) {
    zoomboxGfx(0);
    if (zoomboxes[0].closing == 0) {
        guiDrawFormattedText(msgbox_msg, zoomboxes[0].x + 16, zoomboxes[0].y + 3, 1, msgbox_colour, 80);
    }
}

#ifdef VERSION_EU
int defaultmessagetick(void) __asm__("defaultmessagetick__0024cca8");
#elif defined(VERSION_US_1_1)
int defaultmessagetick(void) __asm__("defaultmessagetick__0024a340");
#else
int defaultmessagetick(void) __asm__("defaultmessagetick__0024c968");
#endif
int defaultmessagetick(void) {
    return ((unsigned int)(joyNewBut(0) & 0x50)) > 0;
}

#ifdef VERSION_EU
void message_pageTick(void) __asm__("message_pageTick__0024ccd0");
#elif defined(VERSION_US_1_1)
void message_pageTick(void) __asm__("message_pageTick__0024a368");
#else
void message_pageTick(void) __asm__("message_pageTick__0024c990");
#endif
void message_pageTick(void) {
    int rect[4];
    int res;
    ZoomBox *zb = &zoomboxes[0];
    rect[0] = zb->y << 16;
    rect[1] = (zb->y + zb->h) << 16;
    rect[2] = zb->x << 16;
    rect[3] = (zb->x + zb->w) << 16;
    mmClampMouse(rect);
    if (msgbox_func != 0) {
        res = msgbox_func();
    } else {
        res = defaultmessagetick();
    }
    msgbox_state = res;
    if (res != 0) {
        if (res == 1) {
            soundStart(140, 0);
        } else {
            soundStart(142, 0);
        }
        front->numpages--;
        editflags &= ~0x4000;
        front->flags = msgbox_saveflags;
    } else {
        zoomboxTick(0);
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

__asm__(".include \"asm/fn/mmStartMessage.s\"");
void settings_pageTick(PageInfo *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    menutick(page, settings_menu);
    page->unkc = menumake((void *)page->unk8, settings_menu);
}
void mmenterdesc_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    if (mm_mfstate == 1) {
        stringeditDraw(0, page, 1);
    }
}
__asm__(".include \"asm/fn/mmenterdesc_pageTick.s\"");
void mapsettings_pageTick(PageInfo *page) {
    if (joyNewBut(0) & 0x900) {
        mmExitMenu(page);
        return;
    }
    if ((joyNewBut(0) & 0x40) && page->cur == 3) {
        mm_mfstate = 0;
    }
    menutick(page, mapsettings_menu);
    page->unkc = menumake((void *)page->unk8, mapsettings_menu);
}
__asm__(".include \"asm/fn/testmap_pageDraw.s\"");
__asm__(".include \"asm/fn/testmap_pageTick.s\"");
void mapnameedit_pageDraw(PageInfo *page) {
    pagebackgroundGfx(page);
    stringeditDraw(0, page, 1);
}
void mapnameedit_pageTick(PageInfo *page) {
    stringeditTick(0, page);
    if (textbox->unk20 || textbox->unk24) {
        front->numpages--;
    }
}
int confirmyesno(void) {
    if (joyNewBut(0) & 0x40) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}

int CircleYesTriangleNo(void) {
    if (joyNewBut(0) & 0x20) {
        return 1;
    }
    if (joyNewBut(0) & 0x10) {
        return 2;
    }
    return 0;
}
__asm__(".include \"asm/fn/updateDir.s\"");
__asm__(".include \"asm/fn/mapfile_pageDraw.s\"");
__asm__(".include \"asm/fn/mapfile_pageTick.s\"");
void mmStartMainMenu(void) {
    frontPageSet(0, mmmain_page);
    front->flags = (int)front->flags & ~3;
    editflags |= 8;
    soundStart(140, 0);
}
void exitmapmaker(void) {
    struct {
        int pad0[16];
        int level;
        int pad44[11];
    } parms;
    mmBackupMap();
    memset(&parms, 0, sizeof(parms));
    parms.level = 102;
    gameDeferedReset(&parms);
}
int quitconfirmfunc(void) {
    if (joyNewBut(0) & 0x40) {
        editflags |= 0x8000;
        return 1;
    }
    return (joyNewBut(0) & 0x10) ? 2 : 0;
}
int clearmapconfirmfunc(void) {
    if (joyNewBut(0) & 0x40) {
        mmBackupMap();
        mmClearMap();
        mmInitView();
        curmapentry = 0;
        return 1;
    }
    return (joyNewBut(0) & 0x10) ? 2 : 0;
}
void menu_pageDrawAfter(PageInfo *page) {
    if ((page - front->pages) != front->numpages - 1) {
        dlFillRectangle(menusize[0], menusize[1], menusize[2], menusize[3], 10304);
    }
}
__asm__(".include \"asm/fn/mmmain_pageTick.s\"");
__asm__(".include \"asm/fn/rollmenumake.s\"");
__asm__(".include \"asm/fn/padact_pageDraw.s\"");
__asm__(".include \"asm/fn/padact_pageTick.s\"");

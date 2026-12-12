/* TimeSplitters (USA) v2.00, mapmaker/mm_dialogs.c. */

typedef struct {
    int pad0[3];
    int joyflags;
    int pad10;
    int numpages;
    int pad18[2];
    int mouse_x;
    int mouse_y;
} DialogFrontState;

/* The cursor kind: mmDrawCursor switches over 17 of them (0 to 16). It is an enum, not an int: in
   mmPushCursorPos and mmPopCursorPos the program moves the type loads and stores across the int stores
   to front's mouse fields, which GCC 2.95 does only when the two types are in different alias sets. The
   type and enumerator names are mine; nothing in the program names the kinds. */
typedef enum { MMCURSOR_0 } MmCursorType;

typedef struct {
    MmCursorType type;
    int x;
    int y;
} CursorPos;

typedef struct {
    int w, h, d;
    unsigned char *rows[4];
    int numdoors;
    unsigned char doors[80];
    void *rot;
} Tile;

extern Tile *tiles[];
extern int w_w;
extern int w_h;
extern CursorPos cursorstack[10];

extern unsigned int editflags;
extern DialogFrontState *front;
extern int zoomtilewcx;
extern int zoomtilewcy;
extern int zoomtileww;
extern int zoomtilewh;
extern unsigned int zoomdestframes;
extern int firsttile;
extern int curlightcol;
extern int cursorstackpos;
extern MmCursorType mmcursor;
extern unsigned char lighttype;
extern unsigned char lightphase;
typedef struct {
    int c[16];
} MmPalette;

extern MmPalette lightpalette;
extern int custompalette[];
extern int zoomtiledest[];

void zoomboxDraw(int x1, int y1, int x2, int y2, int c1, int c2);
void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int col);
void mmSetLightFromRGB(int col);
void mmPopCursorPos(void);

__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/data.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/lit4.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sdata.s\"");
#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/sbss.s\"");
__asm__(".include \"asm/data/mapmaker/mm_dialogs.c.0/bss.s\"");

void mmDialogsSetCurLightCol(int col) {
    custompalette[curlightcol & 0xf] = col;
}

int mmDialogsGetCurLightColRGB(void) {
    return custompalette[curlightcol & 0xf];
}
__asm__(".include \"asm/fn/draw_neattext.s\"");
void exitDialogs(void) {
    front->joyflags = 0;
    front->numpages = 0;
    editflags &= ~0x80;
    front->joyflags = 3;
    mmPopCursorPos();
}
void mmResetCursorPos(void) {
    int i;
    front->mouse_x = (w_w << 16) >> 1;
    front->mouse_y = (w_h << 16) >> 1;
    for (i = 0; i < 10; i++) {
        cursorstack[i].x = front->mouse_x;
        cursorstack[i].type = 16;
        cursorstack[i].y = front->mouse_y;
    }
}
void mmPushCursorPos(void) {
    if (cursorstackpos < 10) {
        cursorstack[cursorstackpos].x = front->mouse_x;
        cursorstack[cursorstackpos].type = mmcursor;
        cursorstack[cursorstackpos].y = front->mouse_y;
        cursorstackpos++;
        if (cursorstackpos < 10) {
            front->mouse_x = cursorstack[cursorstackpos].x;
            front->mouse_y = cursorstack[cursorstackpos].y;
            mmcursor = cursorstack[cursorstackpos].type;
        }
    }
}

void mmPopCursorPos(void) {
    if (cursorstackpos > 0) {
        cursorstack[cursorstackpos].x = front->mouse_x;
        cursorstack[cursorstackpos].type = mmcursor;
        cursorstack[cursorstackpos].y = front->mouse_y;
        cursorstackpos--;
        front->mouse_x = cursorstack[cursorstackpos].x;
        front->mouse_y = cursorstack[cursorstackpos].y;
        mmcursor = cursorstack[cursorstackpos].type;
    }
}
__asm__(".include \"asm/fn/mmDrawCursor.s\"");
__asm__(".include \"asm/fn/zoomtilePreload.s\"");
__asm__(".include \"asm/fn/zoomtileReset.s\"");
__asm__(".include \"asm/fn/mm_makepadinfo.s\"");
__asm__(".include \"asm/fn/mm_setpadicon.s\"");

void zoomtileWindow(int x, int y, int w) {
    zoomtilewcx = x;
    zoomtilewcy = y;
    zoomtileww = w;
#ifdef VERSION_EU
    zoomtilewh = (w * 256) / 640;
#else
    zoomtilewh = (w * 224) / 640;
#endif
    zoomdestframes = 0;
}

void zoomtileWindowDest(int x, int y, int w, int frames) {
    zoomdestframes = frames;
    zoomtiledest[0] = x;
    zoomtiledest[1] = y;
    zoomtiledest[2] = w;
}

void zoomtileWindowTick(void) {
    if ((int)zoomdestframes > 0) {
        zoomtilewcx += (zoomtiledest[0] - zoomtilewcx) / (int)zoomdestframes;
        zoomtilewcy += (zoomtiledest[1] - zoomtilewcy) / (int)zoomdestframes;
        zoomtileww += (zoomtiledest[2] - zoomtileww) / (int)zoomdestframes;
#ifdef VERSION_EU
        zoomtilewh = (zoomtileww * 256) / 640;
#else
        zoomtilewh = (zoomtileww * 224) / 640;
#endif
        zoomdestframes--;
    }
}

int zoomtileZoomed(void) {
    return zoomdestframes < 1;
}

float zoomtileSizeToDist(int type) {
    float d;
    if (tiles[type]->w < 2 && tiles[type]->h < 2) {
        return 10.0f;
    }
    if (tiles[type]->w < 3 && tiles[type]->h < 3) {
        return 15.0f;
    }
    d = 50.0f;
    if (tiles[type]->w < 4 && tiles[type]->h < 4) {
        d = 19.0f;
    }
    return d;
}
__asm__(".include \"asm/fn/zoomtileTick.s\"");
__asm__(".include \"asm/fn/findHighlightPad.s\"");
__asm__(".include \"asm/fn/zoomtileGfx.s\"");
__asm__(".include \"asm/fn/rotateMiniTile.s\"");
__asm__(".include \"asm/fn/draw_colourwheel.s\"");
__asm__(".include \"asm/fn/draw_colourslide.s\"");
__asm__(".include \"asm/fn/makecolourdialog.s\"");

void mapmakercolour_pageDraw(void) {
#ifdef VERSION_EU
    zoomboxDraw(54, 66, 313, 219, 10368, 0x7f7f7f7f);
#else
    zoomboxDraw(54, 50, 313, 171, 10368, 0x7f7f7f7f);
#endif
}

__asm__(".include \"asm/fn/mapmakercolour_pageTick.s\"");
__asm__(".include \"asm/fn/draw_selectbrick.s\"");
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned short id;
} ColourBox;

void draw_colourbox(ColourBox *b) {
    if (curlightcol == b->id - 64) {
        dlFillRectangle(b->x - 2, b->y - 1, b->x + b->w + 2, b->y + b->h + 1, 0x7f7f7f80);
    }
    dlFillRectangle(b->x, b->y, b->x + b->w, b->y + b->h, custompalette[b->id - 64]);
}
__asm__(".include \"asm/fn/makedialog.s\"");
__asm__(".include \"asm/fn/mapmakermain_pageDraw.s\"");
__asm__(".include \"asm/fn/mapmakermain_pageDrawAfter.s\"");

void cycleTilePage(void) {
    if (firsttile < 16) {
        firsttile = 16;
    } else if (firsttile == 16) {
        firsttile = 0;
    }
}

__asm__(".include \"asm/fn/mapmakermain_pageTick.s\"");
__asm__(".include \"asm/fn/mmStartMainDialog.s\"");
__asm__(".include \"asm/fn/zoomtile_pageDraw.s\"");
__asm__(".include \"asm/fn/zoomtile_pageTick.s\"");
__asm__(".include \"asm/fn/mmStartZoomTileView.s\"");
void mmDialogsMake(void) {
    *(MmPalette *)custompalette = lightpalette;
}
void mmDialogsReset(void) {
    curlightcol = 4;
    firsttile = 0;
    lighttype = 0;
    lightphase = 0;
    mmSetLightFromRGB(custompalette[4]);
    cursorstackpos = 0;
}

/* TimeSplitters (USA) v2.00, mapmaker/mm_draw.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long s64;

extern u16 editmode_desc[];
extern u8 mapname[32];
extern u8 mapdesc[128];
extern u8 button_text[24];

extern int w_x, w_y, w_w, w_h;
extern int m_x, m_y, m_x2, m_y2, m_w, m_h;
extern int scale_mtowx, scale_mtowy, scale_wtomx, scale_wtomy;
extern int panning;
extern int min_x, min_y, max_x, max_y, min_w, min_h, max_w, max_h;
typedef struct {
    u8 pad[20];
    int numpages;
} MmDrawFront;

extern MmDrawFront *front;
extern unsigned int editflags;
extern int cursor_savepos[2];

void dlDrawLine(int x1, int y1, int x2, int y2, int col1, int col2);
void dlSetBlend(int blend);
void mmDrawGrid(void);
void mmDrawRooms(void);
void mmDrawLasso(void);
void mmDrawUsedObject(void);

__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/data.s\"");
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/lit4.s\"");
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/sdata.s\"");
#ifdef VERSION_US
__asm__(".include \"asm/data/mapmaker/mm_draw.c.0/sdata.p1.s\"");
#endif

__asm__(".include \"asm/fn/mmDrawRect.s\"");

__asm__(".include \"asm/fn/mmDrawLine.s\"");

__asm__(".include \"asm/fn/mmFindBoundaries.s\"");
__asm__(".include \"asm/fn/mmCenterMap.s\"");
__asm__(".include \"asm/fn/mmInitView.s\"");

void mmPanWindow(int dx, int dy) {
    m_x += dx;
    m_y += dy;
    m_x2 = m_x + m_w;
    m_y2 = m_y + m_h;
}

__asm__(".include \"asm/fn/mmDrawItems.s\"");
__asm__(".include \"asm/fn/mmFindPlug.s\"");
__asm__(".include \"asm/fn/mmDrawTile.s\"");
__asm__(".include \"asm/fn/mmDrawGrid.s\"");
__asm__(".include \"asm/fn/mmDrawRooms.s\"");
__asm__(".include \"asm/fn/mmDrawUsedObject.s\"");
__asm__(".include \"asm/fn/mmDrawPad.s\"");
__asm__(".include \"asm/fn/mmDrawLasso.s\"");
void mmDraw2DView(void) {
#ifdef VERSION_US110
    dlSetBlend(1);
    mmDrawGrid();
    dlSetBlend(2);
#else
    dlSetBlend(0);
    mmDrawGrid();
    dlSetBlend(1);
#endif
    mmDrawRooms();
    if (front->numpages == 0) {
        if (editflags & 0x40) {
            mmDrawLasso();
        } else {
            mmDrawUsedObject();
        }
    }
}
__asm__(".include \"asm/fn/mmDrawLevelBox.s\"");
__asm__(".include \"asm/fn/mmDrawPopup.s\"");
__asm__(".include \"asm/fn/mmDrawMemFree.s\"");
__asm__(".include \"asm/fn/mapmakerGfx.s\"");

__asm__(".include \"asm/fn/FMul.s\"");

__asm__(".include \"asm/fn/FDiv.s\"");

/* TimeSplitters (USA) v2.00, mapmaker/mm_main.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct MmObj {
    int unk0;
    u32 flags;
    int unk8[12];
    struct MmObj *next;
} MmObj;

#if defined(VERSION_US110) || defined(VERSION_EU)
__asm__(".include \"asm/data/mapmaker/mm_main.c.0/sdata.s\"");
extern void *mmtempbuffer;
extern int editmode;
extern unsigned int editflags;
extern int editlevel;
extern int otherlevel;
extern int warnlevel;
extern int select_box;
extern int mapcost;
extern int flyingobjcost;
extern int highlightobj;
extern int usedobj;
extern MmObj *mmcellobject;
#else
void *mmtempbuffer = 0;
int editmode = 0;
unsigned int editflags = 0;
int editlevel = 0;
int otherlevel = 0;
int warnlevel = 0;
int select_box = 0;
int mapcost = 0;
int flyingobjcost = 0;
int highlightobj = 0;
int usedobj = 0;
MmObj *mmcellobject = 0;
#endif
extern char mapname[];
extern char mapdesc[];
extern int nummapobjects;
typedef struct {
    u8 pad0[28];
    u8 r;
    u8 g;
    u8 pad1e[2];
    int light;
} MmTileLight;

typedef struct {
    u8 pad[32];
    int mouse_x;
    int mouse_y;
} MmMainFront;

extern MmMainFront *front;
extern MmObj *mapobjects;
#if defined(VERSION_US110) || defined(VERSION_EU)
extern int lasso_x;
extern int lasso_y;
extern int lassocount;
extern int savemouse_x;
extern int savemouse_y;
#else
int lasso_x = 0;
int lasso_y = 0;
int lassocount = 0;
int savemouse_x = 0;
int savemouse_y = 0;
#endif
void mmClearObjects(void);
void *memAlloc(int size, int align);
void *memset(void *dst, int c, unsigned int n);
void mmDialogsMake(void);
void zoomtilePreload(void);
void zoomboxPreload(void);
void guiPreload(void);
void mmfilePreloadBuiltinMaps(void);
int mmSaveMapFile(void *buf, int flag);
void mmLoadMapFile(void *buf, int flag);
int mmBackupMap(void);
void mmFreeSingleObject(MmObj *obj);
int mmObjCount(int flag);
int mmItemCount(int flag);

__asm__(".include \"asm/data/mapmaker/mm_main.c.0/rodata.s\"");
__asm__(".include \"asm/data/mapmaker/mm_main.c.0/lit4.s\"");

__asm__(".include \"asm/fn/mmCheckObject.s\"");
__asm__(".include \"asm/fn/mmCellBits.s\"");
__asm__(".include \"asm/fn/mmObjectUnderCursor.s\"");
__asm__(".include \"asm/fn/mmCheckPlacement.s\"");
__asm__(".include \"asm/fn/mmFindLassoed.s\"");

void mmClearLassoed(void) {
    MmObj *obj = mapobjects;
    while (obj != 0) {
        obj->flags &= ~1;
        obj = obj->next;
    }
    lassocount = 0;
}

__asm__(".include \"asm/fn/mmCenterFlyingObj.s\"");

void mmDeleteAllMarked(void) {
    MmObj *obj;
    mmBackupMap();
    obj = mapobjects;
    while (obj != 0) {
        MmObj *next = obj->next;
        if (obj->flags != 0) {
            mmFreeSingleObject(obj);
        }
        obj = next;
    }
    lassocount = 0;
}

__asm__(".include \"asm/fn/mmDoCopy.s\"");
__asm__(".include \"asm/fn/mmDoPaste.s\"");

void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light) {
    t->r = r;
    t->light = light;
    t->g = g;
}

__asm__(".include \"asm/fn/mmSetLightFromRGB.s\"");
void mmClearMap(void) {
    mmClearObjects();
    mapname[0] = 0;
    mapdesc[0] = 0;
    highlightobj = 0;
    nummapobjects = 0;
    mapobjects = 0;
}
__asm__(".include \"asm/fn/mmClampView.s\"");
__asm__(".include \"asm/fn/mmMapViewHelp.s\"");
void mmClampMouse(int *rect) {
    if (front->mouse_x < rect[2]) {
        front->mouse_x = rect[2];
    } else if (front->mouse_x > rect[3]) {
        front->mouse_x = rect[3];
    }
    if (front->mouse_y < rect[0]) {
        front->mouse_y = rect[0];
    } else if (front->mouse_y > rect[1]) {
        front->mouse_y = rect[1];
    }
}
__asm__(".include \"asm/fn/mmUpdateMapCost.s\"");
__asm__(".include \"asm/fn/confirmPasteTileNoItems.s\"");
__asm__(".include \"asm/fn/mapmakerTick.s\"");

int mmWriteChunk(u8 *base, int off, int a, int b) {
    u8 *p = base + off;
    *(int *)(p + 0) = a;
    *(int *)(p + 4) = b;
    return off + 8;
}

__asm__(".include \"asm/fn/mmMakeSeals.s\"");
__asm__(".include \"asm/fn/mmCheckGameModes.s\"");

int mmCalcFileSize(void) {
    int n = mmObjCount(1) * 36 + 204;
    return n + (mmItemCount(-1) << 2);
}

__asm__(".include \"asm/fn/mmSaveMapFile.s\"");
__asm__(".include \"asm/fn/mmLoadMapFile.s\"");
int mmBackupMap(void) {
    int size = mmSaveMapFile(mmtempbuffer, 1);
    if (size >= 8189) {
        editflags &= ~0x100;
        return 0;
    }
    if (size > 0) {
        editflags |= 0x1100;
    } else {
        memset(mmtempbuffer, 0, 8188);
        editflags &= ~0x100;
    }
    return 1;
}

void mmUndoMap(void) {
    mmLoadMapFile(mmtempbuffer, 1);
    editflags = (editflags & ~0x100) | 0x1000;
}

void mapmakerMake(void) {
    mmtempbuffer = memAlloc(8192, 2);
    memset(mmtempbuffer, 0, 8192);
    editflags = 0;
    mmDialogsMake();
}

void mapmakerPreload(void) {
    zoomtilePreload();
    zoomboxPreload();
    guiPreload();
    mmfilePreloadBuiltinMaps();
}

__asm__(".include \"asm/fn/mapmakerReset.s\"");

void mapmakerEnd(void) {
}

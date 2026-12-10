/* TimeSplitters (USA) v2.00, bg/bg.c. */

typedef struct {
    unsigned char pad0[4];
    int *portals;
    void *floors;
    void *walls;
    void *glass;
    unsigned char pad14[24];
} BgRoom;

typedef struct {
    unsigned char pad0[22];
    unsigned short flags;
} BgPortal;

typedef struct {
    int id;
    unsigned char pad4[4];
    float pos[3];
    float dir[3];
    unsigned char pad20[4];
    float ang;
    unsigned char pad28[4];
} BgVolume;

typedef struct {
    unsigned char pad0[16];
    int rot;
} BgTransformTile;

typedef struct {
    int level;
    int minx;
    int unk8;
    int maxx;
    int unk10;
} RoomData;

typedef struct {
    BgRoom *rooms;
    unsigned char pad4[12];
    int numrooms;
    unsigned char pad14[16];
    int portalbase;
} BgTile;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned char pad10[120];
    int unk88;
    int unk8c;
} BgRoomProp;

typedef struct {
    int count;
    BgRoomProp *props[1];
} BgRoomProps;

extern int restart;
extern int bgNumRooms;
extern void *roombb;
extern void *portaldata;
extern BgRoomProps *roomprops;
extern void *roomstack;

extern RoomData *roomdata[];
extern int *currentplayer;
extern BgRoom *levelrooms;
extern BgPortal **levelportals;
extern BgVolume *levelvolumes;
extern int bgNumVolumes;
extern float tilerotang[];

int bgAmountGlassLeft(void);
int bgGetPortalFromRooms(int r1, int r2);
BgRoomProp *propNew(int id, float x, float y, float z, float rot);
void matrixVecMul(void *m, float *v);
void matrixVecRot(void *m, float *v);

__asm__(".include \"asm/data/bg/bg.c.0/data.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/rodata.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/lit4.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/sdata.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/sbss.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/bss.s\"");

__asm__(".include \"asm/fn/bgLoad.s\"");
__asm__(".include \"asm/fn/isroomvisible.s\"");
__asm__(".include \"asm/fn/isRoomVisibleByAnyPlayer.s\"");
__asm__(".include \"asm/fn/bgRoomBBIntersectionNumRooms.s\"");
__asm__(".include \"asm/fn/bgCalcRoomArray.s\"");
__asm__(".include \"asm/fn/bgIsAnyRoomsVisibleByPlayer.s\"");
void bgVolumeTransform(BgVolume *v, BgTransformTile *t, void *m) {
    matrixVecMul(m, v->pos);
    matrixVecRot(m, v->dir);
    v->ang += tilerotang[t->rot];
    if (v->ang >= 360.0f) {
        v->ang -= 360.0f;
    }
}
__asm__(".include \"asm/fn/bgFloorTransform.s\"");
__asm__(".include \"asm/fn/bgWallTransform.s\"");
__asm__(".include \"asm/fn/bgGlassTransform.s\"");
__asm__(".include \"asm/fn/bgRoombbTransform.s\"");
__asm__(".include \"asm/fn/bgPortalTransform.s\"");
__asm__(".include \"asm/fn/bgTileLoad.s\"");
__asm__(".include \"asm/fn/bgTileSetRoomNums.s\"");
void bgTileSetPortalNums(BgTile *t) {
    int i, j;
    for (i = 0; i < t->numrooms; i++) {
        int *rp = t->rooms[i + 1].portals;
        int n = rp[0];
        for (j = 0; j < n; j++) {
            rp[j + 1] += t->portalbase;
        }
    }
}
__asm__(".include \"asm/fn/bgTileSetTextureNums.s\"");
__asm__(".include \"asm/fn/bgTileLoadLevel.s\"");
__asm__(".include \"asm/fn/bgRoomInitBB.s\"");
__asm__(".include \"asm/fn/bgPortalInitBB.s\"");
__asm__(".include \"asm/fn/bgPreload.s\"");
__asm__(".include \"asm/fn/bgPreloadTextures.s\"");
__asm__(".include \"asm/fn/bgCreateRoomProps.s\"");
__asm__(".include \"asm/fn/bgTileSetCreateRoomProps.s\"");
__asm__(".include \"asm/fn/bgRestart.s\"");
__asm__(".include \"asm/fn/bgReset.s\"");
void bgEnd(void) {
    if (!restart) {
        roombb = 0;
        roomdata[0] = 0;
        roomdata[1] = 0;
        roomdata[2] = 0;
        roomdata[3] = 0;
        roomstack = 0;
        portaldata = 0;
        roomprops = 0;
    }
}
__asm__(".include \"asm/fn/bgGfx.s\"");
__asm__(".include \"asm/fn/bgGetRoomsTick.s\"");
int bgRoomGetLevel(int room) {
    return roomdata[*currentplayer][room].level;
}
__asm__(".include \"asm/fn/bgRoomBBIntersection.s\"");
__asm__(".include \"asm/fn/bgFloorBBIntersection.s\"");
__asm__(".include \"asm/fn/bgFloorBBIntersectionXZ.s\"");
__asm__(".include \"asm/fn/bgWallBBIntersection.s\"");
__asm__(".include \"asm/fn/bgPortalBBIntersection.s\"");
__asm__(".include \"asm/fn/bgGetNeighbours.s\"");
void *bgGetFloors(int room) {
    return levelrooms[room].floors;
}

void *bgGetWalls(int room) {
    return levelrooms[room].walls;
}

void *bgGetGlass(int room) {
    return levelrooms[room].glass;
}

BgVolume *bgGetVolume(int id) {
    int i;
    for (i = 0; i < bgNumVolumes; i++) {
        if (levelvolumes[i].id == id) {
            return &levelvolumes[i];
        }
    }
    return 0;
}

__asm__(".include \"asm/fn/bgPortalCalcInit.s\"");
void bgPortalDisable(int portal) {
    levelportals[portal]->flags |= 1;
}

void bgPortalEnable(int portal) {
    levelportals[portal]->flags &= ~1;
}

__asm__(".include \"asm/fn/bgGetPortalFromRooms.s\"");
void bgPortalDisableFromRooms(int r1, int r2) {
    bgPortalDisable(bgGetPortalFromRooms(r1, r2));
}

void bgPortalEnableFromRooms(int r1, int r2) {
    bgPortalEnable(bgGetPortalFromRooms(r1, r2));
}
__asm__(".include \"asm/fn/bgPortalBackFaceTest.s\"");
__asm__(".include \"asm/fn/bgPortalCalcBackFace.s\"");
__asm__(".include \"asm/fn/bgPortalCalcRoomDepth.s\"");
__asm__(".include \"asm/fn/bgRoomCalcClip.s\"");
__asm__(".include \"asm/fn/bgPortalCalcOutCode.s\"");
__asm__(".include \"asm/fn/bgPortalPlaneClip.s\"");
__asm__(".include \"asm/fn/bgPortalCalcPos.s\"");
__asm__(".include \"asm/fn/bgPortalTick.s\"");
void bgPortalGfx(void) {
}

void bgPortalGfxRoom(void) {
}

void bgPortalRectGfx(void) {
}

void bgPortalRectGfxRoom(void) {
}

void bgVolumeGfx(void) {
}

void bgFloorGfx(void) {
}

void bgFloorGfxRoom(void) {
}

void bgWallGfx(void) {
}

void bgWallGfxRoom(void) {
}

__asm__(".include \"asm/fn/bgGlassGfxRoom.s\"");
__asm__(".include \"asm/fn/bgPortalCrossed.s\"");
__asm__(".include \"asm/fn/bgLineTest.s\"");
__asm__(".include \"asm/fn/bgHittestDistGlass.s\"");
__asm__(".include \"asm/fn/bgSmashGlass.s\"");
__asm__(".include \"asm/fn/bgGlassSwipeTestRoom.s\"");
__asm__(".include \"asm/fn/bgGlassMoveTestRoom.s\"");
__asm__(".include \"asm/fn/bgGlassLineTestRoom.s\"");
__asm__(".include \"asm/fn/bgProcessGlasshits.s\"");
__asm__(".include \"asm/fn/bgAmountGlassLeft.s\"");
int bgAllGlassBroken(void) {
    return bgAmountGlassLeft() == 0;
}

__asm__(".include \"asm/fn/bgTick.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

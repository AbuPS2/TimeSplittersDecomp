/* TimeSplitters (USA) v2.00, move/move.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[292];
    u16 numfloors;
} RoomDef;

typedef struct {
    u8 pad0[32];
    RoomDef *def;
} BgRoom;

extern BgRoom **roomprops;

int bgGetFloors(int room);
float moveFindFloorHeight(int floors, int numfloors, float *pos, int *pflags);
float propFindFloorHeightRoom(int room, float *pos, int *pflags, void **pprop);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int maxrooms);

__asm__(".include \"asm/data/move/move.c.0/lit4.s\"");

extern float lastfloorheight[4];
__asm__(".include \"asm/data/move/move.c.0/sdata.s\"");

u32 s_HitNormFrac[2] __attribute__((section(".sbss")));

__asm__(".include \"asm/fn/calcfloorheight.s\"");

__asm__(".include \"asm/fn/moveFindFloorHeight.s\"");

float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop) {
    int flags;
    int pflags2;
    void *prop;
    int floors = bgGetFloors(room);
    float h;
    float ph;
    flags = 0;
    h = moveFindFloorHeight(floors, roomprops[room]->def->numfloors, pos, &flags);
    ph = propFindFloorHeightRoom(room, pos, &pflags2, &prop);
    if (h < ph) {
        h = ph;
        flags = pflags2;
        if (pprop) {
            *pprop = prop;
        }
    } else if (pprop) {
        *pprop = 0;
    }
    if (pflags) {
        *pflags = flags;
    }
    return h;
}

__asm__(".include \"asm/fn/moveFindRoom.s\"");

float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad) {
    float testpos[3];
    float bb[6];
    int rooms[24];
    int i;
    int bestflags = 0;
    void *bestprop = 0;
    float best = lastfloorheight[2];
    int n;
    bb[0] = pos[0] - rad;
    bb[3] = pos[0] + rad;
    bb[1] = pos[1];
    bb[4] = pos[1] + yoff;
    bb[2] = pos[2] - rad;
    bb[5] = pos[2] + rad;
    n = bgFloorBBIntersectionXZ(bb, rooms, 20);
    testpos[0] = pos[0];
    testpos[1] = pos[1] + yoff;
    testpos[2] = pos[2];
    for (i = 0; i < n; i++) {
        int fl = 0;
        void *pr = 0;
        float h = moveFindFloorRoom(rooms[i], testpos, &fl, &pr);
        if (h > best) {
            best = h;
            bestflags = fl;
            bestprop = pr;
        }
    }
    if (pflags) *pflags = bestflags;
    if (pprop) *pprop = bestprop;
    return bestflags ? best : -1.0f;
}

__asm__(".include \"asm/fn/DistFromWallSq.s\"");
__asm__(".include \"asm/fn/MoveTestWall.s\"");
__asm__(".include \"asm/fn/moveTest.s\"");
__asm__(".include \"asm/fn/moveTestDoSlide.s\"");
__asm__(".include \"asm/fn/moveCylGfx.s\"");
__asm__(
    "\t.pushsection .text,\"ax\",@progbits\n"
    "\t.p2align 3\n"
    "\t.popsection\n"
);

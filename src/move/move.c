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

/* The last word of .sdata is the FLT_MAX of DistFromWallSq. */
extern float lastfloorheight[3];
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/move/move.c.0/sdata.0000_000c.s\"");
#else
__asm__(".include \"asm/data/move/move.c.0/sdata.0000_0010.s\"");
#endif

u32 s_HitNormFrac[2] __attribute__((section(".sbss")));

float calcfloorheight(float *a, float *b, float *c, float x, float z) {
    float ab[3];
    float bc[3];
    float ax = a[0];
    float ay = a[1];
    float az = a[2];
    float nx, ny, nz;
    int i;

    for (i = 0; i < 3; i++) {
        ab[i] = b[i] - a[i];
        bc[i] = c[i] - b[i];
    }
    nx = ab[1] * bc[2] - bc[1] * ab[2];
    ny = ab[2] * bc[0] - bc[2] * ab[0];
    nz = ab[0] * bc[1] - bc[0] * ab[1];
    return (nx * ax + ny * ay + nz * az - nx * x - nz * z) / ny;
}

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

float sqrtf(float x);

float DistFromWallSq(float *pos, float *wall, float *normal, float unused, float maxsq) {
    float d[2];
    float e[2];
    float dot;
    float lensq;
    float distsq;
    e[0] = wall[5] - wall[1];
    d[0] = pos[0] - wall[1];
    d[1] = pos[2] - wall[3];
    e[1] = wall[7] - wall[3];
    if (e[1] * d[0] + -e[0] * d[1] < 0.0f) {
        return 3.4028235e38f;
    }
    dot = d[0] * e[0] + d[1] * e[1];
    lensq = e[0] * e[0] + e[1] * e[1];
    if (dot > 0.0f) {
        if (dot >= lensq) {
            d[0] -= e[0];
            d[1] -= e[1];
        } else {
            dot /= lensq;
            d[0] -= dot * e[0];
            d[1] -= dot * e[1];
        }
    }
    distsq = d[0] * d[0] + d[1] * d[1];
    if (normal && distsq < maxsq) {
        float len = sqrtf(lensq);
        normal[0] = e[1] / len;
        normal[1] = -e[0] / len;
    }
    return distsq;
}

__asm__(".include \"asm/fn/MoveTestWall.s\"");
__asm__(".include \"asm/fn/moveTest.s\"");
__asm__(".include \"asm/fn/moveTestDoSlide.s\"");
__asm__(".include \"asm/fn/moveCylGfx.s\"");
__asm__(
    "\t.pushsection .text,\"ax\",@progbits\n"
    "\t.p2align 3\n"
    "\t.popsection\n"
);

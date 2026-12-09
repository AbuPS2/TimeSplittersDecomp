/* TimeSplitters (USA) v2.00, prop/car.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    u8 pad1c[0x50 - 0x1c];
    float f50;
    float f54;
    float f58;
    float f5c;
    float f60;
    int unk64;
    float f68;
    int unk6c;
} CarData;

typedef struct {
    int pad0;
    int id;
    int pad8;
    int health;
    int flags;
    int unk14[3];
    void *obinst;
    int unk24[3];
    float pos[3];
    int unk3c[73];
    CarData *cardata;
    int unk164[11];
    void (*damage_fn)(void *, ...);
    int unk194[26];
    float bb_min_x;
    float unk200;
    float bb_min_z;
} Prop;

extern int lvnumplayers;

void *propNew(int a0, float x, float y, float z, float yaw);
void updateData(Prop *p);
void obInstSetAnim(void *obinst, int anim, float speed);
int closestpad(float *pos, float unused);
int soundStartLoopRange(int snd, float *pos, float dist);
void taxiDamage(void);
void copterDamage(void);

__asm__(".include \"asm/data/prop/car.c.0/rodata.s\"");
__asm__(".include \"asm/data/prop/car.c.0/lit4.s\"");
__asm__(".include \"asm/data/prop/car.c.0/sdata.s\"");

__asm__(".include \"asm/fn/pathPosUpdateAbs.s\"");
__asm__(".include \"asm/fn/pathPosUpdateRel.s\"");
__asm__(".include \"asm/fn/updateData.s\"");

Prop *carPropNew(int a0, int a1, float *a2, int a3, int a4, int a5, int a6) {
    float pos[3];
    Prop *p = (Prop *)propNew(a0, a2[1], a2[2], a2[3], 0.0f);
    u32 *data = (u32 *)p->cardata;
    ((volatile u32 *)data)[0] = a1;
    ((volatile u32 *)data)[3] = (u32)a2;
    data[2] = a3;
    data[4] = a4;
    data[5] = a5;
    data[6] = a6;
    ((volatile u32 *)data)[1] = (u32)a2;
    ((float *)data)[20] = 0.0f;
    ((float *)data)[22] = 0.0f;
    ((float *)data)[23] = 0.0f;
    ((float *)data)[24] = 0.0f;
    updateData(p);
    obInstSetAnim(p->obinst, 1, 0.0f);
    pos[0] = p->bb_min_x;
    pos[1] = p->pos[1];
    pos[2] = p->bb_min_z;
    data[25] = closestpad(pos, 0.0f);
    ((float *)data)[26] = 0.0f;
    if (p->id == 311) {
        p->damage_fn = (void (*)(void *, ...))taxiDamage;
        p->flags |= 0x10;
    }
    if (p->id == 312) {
        p->damage_fn = (void (*)(void *, ...))copterDamage;
        p->flags |= 0x40000010;
        if (lvnumplayers < 3) {
            p->health = 212;
        } else {
            p->health = 0;
        }
        *(u16 *)((u8 *)p->obinst + 292) = 0;
        data[27] = soundStartLoopRange(26, p->pos, 180.0f);
    }
    if (p->id == 313) {
        p->flags |= 0x40000000;
        p->health = 212;
        *(u16 *)((u8 *)p->obinst + 292) = 0;
    }
    return p;
}

__asm__(".include \"asm/fn/carPropTick.s\"");
__asm__(".include \"asm/fn/taxiDamage.s\"");
__asm__(".include \"asm/fn/copterDamage.s\"");

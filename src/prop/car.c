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
    u8 pad1c[0x34 - 0x1c];
    float rotation[3];
    u8 pad40[0x50 - 0x40];
    float f50;
    float f54;
    float f58;
    float f5c;
    float turn;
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
void taxiDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage);
void copterDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage);

__asm__(".pushsection .rodata,\"a\",@progbits\n"
#ifdef VERSION_US_1_1
        ".set vehicleForward, . + 0x40\n"
#else
        ".set vehicleForward, . + 0x50\n"
#endif
        ".popsection\n"
        ".pushsection .sdata,\"aw\",@progbits\n"
#if defined(VERSION_US_1_1)
        ".set taxiDamagePi, . - 0x2a10\n"
#elif defined(VERSION_EU)
        ".set taxiDamagePi, . - 0x41dc\n"
#else
        ".set taxiDamagePi, . - 0x2afc\n"
#endif
        ".set copterDamagePi, taxiDamagePi + 4\n"
        ".popsection");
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

typedef struct {
    float x, y, z;
} VehicleVector;

extern const VehicleVector vehicleForward;
extern const float taxiDamagePi, copterDamagePi;
void matrixRotZXY(float matrix[4][4], float x, float y, float z);
void matrixVecMulAligned(float matrix[4][4], VehicleVector *vector);
unsigned long long fptodp(float value);
float dptofp(unsigned long long value);
unsigned long long vehicleSqrtDouble(unsigned long long value) __asm__("sqrt");
float acosf(float value);

static __inline__ void vehicleDamage(Prop *p, const float direction[3],
        float damage, const float *piConstant, float turnScale) {
    float matrix[4][4];
    VehicleVector unit;
    VehicleVector forward = vehicleForward;
    register VehicleVector *forwardVector __asm__("$17") = &forward;
    float pi = *piConstant;
    float halfTurn = 180.0f;
    float turn = 0.0f;
    float length, angle, forwardX, dotX, dotY, dotZ;
    register float x __asm__("$f2");
    register float y __asm__("$f3");
    register float z __asm__("$f4");
    register float forwardY __asm__("$f0");
    register float forwardZ __asm__("$f1");
    float rotX, rotY, rotZ;
    register Prop *vehicle __asm__("$4") = p;
    CarData *data = p->cardata;

    __asm__("" : "+r"(forwardVector));
    rotX = data->rotation[0] * pi / halfTurn;
    rotY = data->rotation[1] * pi / halfTurn;
    rotZ = data->rotation[2] * pi / halfTurn;
    __asm__("" : "+f"(turn) : "f"(rotX), "f"(rotY), "f"(rotZ), "r"(vehicle));
    matrixRotZXY(matrix, rotX, rotY, rotZ);
    matrixVecMulAligned(matrix, forwardVector);
    fptodp(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
    length = dptofp(vehicleSqrtDouble(fptodp(
        direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2])));
    x = direction[0] / length;
    y = direction[1];
    __asm__("" : : "f"(x) : "memory");
    z = direction[2];
    __asm__("" : "+f"(y) : "f"(z));
    y /= length;
    __asm__("" : : "f"(y) : "memory");
    forwardX = forward.x;
    __asm__("" : "+f"(z) : "f"(forwardX) : "memory");
    z /= length;
    __asm__("" : "+f"(x), "+f"(y), "+f"(z) : : "memory");
    forwardZ = forward.z;
    forwardY = forward.y;
    __asm__("" : "+f"(forwardZ), "+f"(forwardY), "+f"(forwardX));
    dotX = forwardX * x;
    __asm__("" : "+f"(x) : "f"(dotX));
    unit.x = x;
    __asm__("" : "+f"(y) : "m"(unit.x));
    dotY = forwardY * y;
    __asm__("" : "+f"(y) : "f"(dotY));
    unit.y = y;
    __asm__("" : "+f"(z) : "m"(unit.y));
    dotZ = forwardZ * z;
    __asm__("" : "+f"(z) : "f"(dotZ));
    unit.z = z;
    __asm__("" : : "m"(unit));
    angle = acosf(dotX + dotY + dotZ) * halfTurn / pi;
    if (angle < turn) {
        angle += 360.0f;
    }
    if (angle < 90.0f) {
        turn = -((90.0f - angle) / 90.0f);
    }
    if (angle >= 90.0f && angle < halfTurn) {
        turn = (angle - 90.0f) / 90.0f;
    }
    if (angle >= 180.0f && angle < 270.0f) {
        turn = (90.0f - (angle - 180.0f)) / 90.0f;
    }
    if (angle >= 270.0f) {
        turn = -((angle - 270.0f) / 90.0f);
    }
    data->turn += damage * turn * turnScale;
}

void taxiDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage) {
    vehicleDamage(p, direction, damage, &taxiDamagePi, 13.0f);
}

void copterDamage(Prop *p, int source, int hit, int effect, int flags,
        const float direction[3], float damage) {
    vehicleDamage(p, direction, damage, &copterDamagePi, 20.0f);
}

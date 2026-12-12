/* TimeSplitters (USA) v2.00, fx/roomlight.c. */
typedef struct {
	int mode;
	float speed;
	float phase;
	unsigned int mask;
	unsigned int col1;
	unsigned int col2;
	unsigned int cur;
} RoomLight;

typedef struct {
	int unk00;
	float unk04;
	float unk08;
	int unk0c;
	int unk10;
	int col;
} RoomLightInitial;

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int unk0c;
	int unk10;
	int unk14;
} Override;

typedef struct {
	int pad[8];
	int *unk20;
} RoomProp;

extern int bgNumRooms;
extern RoomProp **roomprops;
extern int restart;

extern void *memAlloc(int size, int eter);

RoomLight *roomlights __attribute__((section(".sdata"))) = 0;
Override *overrides __attribute__((section(".sdata"))) = 0;
RoomLightInitial *roomlightinitial __attribute__((section(".sdata"))) = 0;

__asm__(".include \"asm/fn/roomlightRestart.s\"");

void roomlightReset(void)
{
	int i;
	int count = 0;
	roomlights = memAlloc(((bgNumRooms + 1) * 28 + 15) & 0xfffffff0U, 1);
	for (i = 0; i < bgNumRooms; i++) {
		RoomProp *rp = roomprops[i + 1];
		count += *(int *)rp->unk20[0];
	}
	overrides = memAlloc(count * 48, 1);
	roomlightRestart();
}

void roomlightEnd(void)
{
	if (!restart) {
		roomlights = 0;
	}
}

__asm__(".include \"asm/fn/vtxlistcolour.s\"");
__asm__(".include \"asm/fn/obInstLight.s\"");

#ifdef VERSION_US_1_1
/* Taking the room light's address first gives the register choice of this version. */
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity)
{
	if (roomlightinitial) {
		RoomLight *rl = &roomlights[room];
		*col = roomlightinitial[room - 1].col & 0xffffff00U;
		*intensity = rl->cur & 0xff;
		return 1;
	}
	return 0;
}
#else
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity)
{
	if (roomlightinitial) {
		*col = roomlightinitial[room - 1].col & 0xffffff00U;
		*intensity = roomlights[room].cur & 0xff;
		return 1;
	}
	return 0;
}
#endif

static const float lit4_2pi __attribute__((section(".lit4"))) = 6.28318548f;
__asm__(".include \"asm/fn/roomlightTick.s\"");

void roomlightSet(int room, int mode, int col1, int col2, float speed, float phase)
{
	RoomLight *rl = &roomlights[room];
	rl->mode = mode;
	rl->speed = speed;
	rl->phase = phase;
	rl->col1 = col1;
	rl->col2 = col2;
}

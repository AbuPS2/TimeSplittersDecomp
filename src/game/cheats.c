typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int unk0c;
	int unk10;
} UnlockDef;

typedef struct {
	int text_id;
	int mode;
	UnlockDef *unlock;
} CheatDef;

typedef struct {
	int pad[18];
	int mode;
	int pad2;
	int flags;
} GameParms;

extern int unlockedset(UnlockDef *u);

extern signed char pcarray[];
extern int lvlevelnum;
extern GameParms curgameparms;

UnlockDef unlock_cheat_bigheads __attribute__((section(".sdata"))) = {1, 2, 0x00080000, 0, 0x2a30};
UnlockDef unlock_cheat_smallheads __attribute__((section(".sdata"))) = {1, 2, 0x001b0002, 0, 0x5b68};
UnlockDef unlock_cheat_bigguns __attribute__((section(".sdata"))) = {1, 2, 0x00180001, 0, 0x2a30};
UnlockDef unlock_cheat_infiniteammo __attribute__((section(".sdata"))) = {1, 2, 0x00050001, 0, 0x1518};
UnlockDef unlock_cheat_paintball __attribute__((section(".sdata"))) = {1, 2, 0x00170000, 0, 0x0e10};
UnlockDef unlock_cheat_gunsounds __attribute__((section(".sdata"))) = {1, 2, 0x00150001, 0, 0x300c};
UnlockDef unlock_cheat_npcrockets __attribute__((section(".sdata"))) = {1, 2, 0x000e0002, 0, 0x6270};
UnlockDef unlock_cheat_npcbricks __attribute__((section(".sdata"))) = {1, 6, 0x0000000a, 2, 0};
UnlockDef unlock_cheat_npcbonuschr1 __attribute__((section(".sdata"))) = {1, 6, 0x0000000d, 2, 0};
UnlockDef unlock_cheat_npcbonuschr2 __attribute__((section(".sdata"))) = {1, 6, 0x00000016, 2, 0};
UnlockDef unlock_cheat_npcbonuschr3 __attribute__((section(".sdata"))) = {1, 6, 0x00000013, 2, 0};
UnlockDef unlock_cheat_npcbonuschr4 __attribute__((section(".sdata"))) = {1, 6, 0x00000004, 2, 0};
UnlockDef unlock_cheat_npcbonuschr5 __attribute__((section(".sdata"))) = {1, 6, 0x00000007, 2, 0};
UnlockDef unlock_cheat_headless __attribute__((section(".sdata"))) = {1, 2, 0x00090002, 0, 0x49d4};
UnlockDef unlock_cheat_headsremovable __attribute__((section(".sdata"))) = {1, 2, 0x00020000, 0, 0x0708};

int unlockedcheats __attribute__((section(".sdata"))) = 0;
int selectedcheats __attribute__((section(".sdata"))) = 0;
int allowedcheats __attribute__((section(".sdata"))) = 0;

CheatDef cheatdefs[15] __attribute__((section(".data"))) = {
	{0x29e, 3, &unlock_cheat_bigheads},
	{0x29f, 3, &unlock_cheat_smallheads},
	{0x2a0, 3, &unlock_cheat_bigguns},
	{0x2a1, 3, &unlock_cheat_infiniteammo},
	{0x2a2, 3, &unlock_cheat_paintball},
	{0x2a3, 3, &unlock_cheat_gunsounds},
	{0x2a4, 1, &unlock_cheat_npcrockets},
	{0x2a5, 1, &unlock_cheat_npcbricks},
	{0x2a6, 1, &unlock_cheat_npcbonuschr1},
	{0x2a7, 1, &unlock_cheat_npcbonuschr2},
	{0x2a8, 1, &unlock_cheat_npcbonuschr3},
	{0x2a9, 1, &unlock_cheat_npcbonuschr4},
	{0x2aa, 1, &unlock_cheat_npcbonuschr5},
	{0x2ab, 3, &unlock_cheat_headless},
	{0x2ac, 3, &unlock_cheat_headsremovable}
};

void cheatsUpdate(void)
{
	int i;
	unlockedcheats = 0;
	for (i = 0; i < 15; i++) {
		if ((signed char)pcarray[3] || unlockedset(cheatdefs[i].unlock)) {
			unlockedcheats |= 1 << i;
		}
	}
	if (lvlevelnum == 102) {
		allowedcheats = 8199;
	}
}

int cheatsChrSelect(void)
{
	return 8199;
}

int cheatsArcade(void)
{
	int res = 0;
	int i;
	for (i = 0; i < 15; i++) {
		if ((unlockedcheats >> i) & 1) {
			if (cheatdefs[i].mode & 2) {
				res |= 1 << i;
			}
		}
	}
	return res;
}

int cheatsStory(void)
{
	int res = 0;
	int i;
	for (i = 0; i < 15; i++) {
		if ((unlockedcheats >> i) & 1) {
			if (cheatdefs[i].mode & 1) {
				res |= 1 << i;
			}
		}
	}
	return res;
}

void cheatsMake(void)
{
	selectedcheats = 0;
	allowedcheats = 0;
}

void cheatsReset(void)
{
	if (curgameparms.flags & 0x2020) {
		allowedcheats = 0;
	} else if (curgameparms.mode == 7) {
		allowedcheats = cheatsStory();
	} else {
		allowedcheats = cheatsArcade();
	}
}

__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");

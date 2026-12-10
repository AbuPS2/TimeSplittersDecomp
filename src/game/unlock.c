/* TimeSplitters (USA) v2.00, game/unlock.c. */
typedef struct {
	int type;
	int arg0;
	int arg1;
	int arg2;
} UnlockDef;

typedef struct {
	int numdefs;
	UnlockDef defs[1];
} UnlockSet;

extern int botsetAvail(int idx);
extern int unlockedEx(UnlockDef *def, int mode);
extern unsigned char *statsGet(void);

extern UnlockDef unlock_playable_chrs[];
extern signed char pcarray[];
extern int chrpresets[];
extern UnlockDef unlock_botsetup_duckman;
extern UnlockDef unlock_botsetup_robofish;
extern UnlockDef unlock_botsetup_impersonator;
extern UnlockDef unlock_botsetup_gingerbread;
extern UnlockDef unlock_botsetup_funbunny;
extern UnlockDef unlock_story123;
extern UnlockDef unlock_story456;
extern UnlockDef unlock_story789;
extern UnlockDef unlock_graveyard;
extern UnlockDef unlock_site;
extern UnlockDef unlock_streets;
extern UnlockDef unlock_lab;
extern UnlockDef unlock_bank;
extern UnlockDef unlock_spaceship;
extern UnlockDef unlock_mall;
extern UnlockDef unlock_compound;
extern UnlockDef unlock_future;
extern UnlockDef unlock_botset1;
extern UnlockDef unlock_botset2;
extern UnlockDef unlock_botset3;
extern UnlockDef unlock_botset4;
extern UnlockDef unlock_botset5;
extern UnlockDef unlock_botset6;
extern UnlockDef unlock_botset7;
extern UnlockDef unlock_challengemode;

int chrPlayable(int chr) {
	if (unlock_playable_chrs[chr].type && pcarray[1]) {
		return 1;
	}
	return unlockedEx(&unlock_playable_chrs[chr], 0);
}

int chrAvail(int chr) {
	int b;
	int i;
	if (unlock_playable_chrs[chr].type && pcarray[2]) {
		return 1;
	}
	switch (chr) {
		case 20:
			return unlockedEx(&unlock_botsetup_duckman, 0);
		case 24:
			return unlockedEx(&unlock_botsetup_robofish, 0);
		case 21:
			return unlockedEx(&unlock_botsetup_impersonator, 0);
		case 22:
			return unlockedEx(&unlock_botsetup_gingerbread, 0);
		case 23:
			return unlockedEx(&unlock_botsetup_funbunny, 0);
	}
	for (b = 0; b < 8; b++) {
		if (botsetAvail(b)) {
			int *bots = (int *)((char *)chrpresets + 0x18c + b * 44);
			for (i = 0; i < 10; i++) {
				if (bots[i] == chr) {
					return 1;
				}
			}
		}
	}
	return chrPlayable(chr);
}

int levelAvailSTORY(int lvl, int mode) {
	if (pcarray[0]) {
		return 1;
	}
	switch (lvl) {
		case 2:
		case 5:
		case 9:
			return unlockedEx(&unlock_story123, mode);
		case 8:
		case 24:
		case 27:
			return unlockedEx(&unlock_story456, mode);
	}
	return 1;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/levelAvail.s\"\n"
	"\t.include \"asm/fn/botsetAvail.s\"\n"
	"\t.popsection\n"
);

int challengeModeAvail(void) {
	return unlockedEx(&unlock_challengemode, 0);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/challengeAvail.s\"\n"
	"\t.popsection\n"
);

int unlockedset(UnlockSet *set) {
	int i;
	for (i = 0; i < set->numdefs; i++) {
		if (!unlockedEx(&set->defs[i], 0)) {
			return 0;
		}
	}
	return 1;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/unlockedEx.s\"\n"
	"\t.popsection\n"
);

#ifdef VERSION_EU
#define UNLOCK_TIME(n) ((n) * 5 / 6)
#else
#define UNLOCK_TIME(n) (n)
#endif

UnlockDef unlock_playable_chrs[80] = {
	{ 1, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 2, 0x00050002, 0, UNLOCK_TIME(0x4d58) },
	{ 2, 0x00170000, 2, 0 },
	{ 6, 5, 2, 0 },
	{ 6, 14, 2, 0 },
	{ 6, 20, 2, 0 },
	{ 6, 23, 2, 0 },
	{ 6, 8, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 2, 0x00170001, 0, UNLOCK_TIME(0x3f48) },
	{ 2, 0x00050002, 2, 0 },
	{ 2, 0x00150000, 0, UNLOCK_TIME(0x1194) },
	{ 2, 0x00150002, 0, UNLOCK_TIME(0x5910) },
	{ 2, 0x001b0001, 0, UNLOCK_TIME(0x12c0) },
	{ 2, 0x00090002, 2, 0 },
	{ 2, 0x00090001, 0, UNLOCK_TIME(0x3cf0) },
	{ 2, 0x001b0000, 0, UNLOCK_TIME(0x0f3c) },
	{ 2, 0x00090000, 0, UNLOCK_TIME(0x0e10) },
	{ 2, 0x000e0002, 2, 0 },
	{ 2, 0x000e0000, 0, UNLOCK_TIME(0x0bb8) },
	{ 2, 0x000e0001, 0, UNLOCK_TIME(0x3f48) },
	{ 2, 0x000e0000, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 6, 2, 2, 0 },
	{ 2, 0x00080002, 0, UNLOCK_TIME(0xd2f0) },
	{ 6, 2, 2, 0 },
	{ 6, 1, 2, 0 },
	{ 6, 1, 2, 0 },
	{ 2, 0x00020001, 0, UNLOCK_TIME(0x2a30) },
	{ 2, 0x00020002, 2, 0 },
	{ 2, 0x00020002, 0, UNLOCK_TIME(0x42cc) },
	{ 2, 0x00080001, 0, UNLOCK_TIME(0x4d58) },
	{ 2, 0x00080002, 2, 0 },
	{ 2, 0x00050000, 0, UNLOCK_TIME(0x0708) },
	{ 6, 16, 2, 0 },
	{ 6, 17, 2, 0 },
	{ 2, 0x00050000, 0, UNLOCK_TIME(0x0708) },
	{ 2, 0x001b0002, 2, 0 },
	{ 2, 0x00180000, 0, UNLOCK_TIME(0x1194) },
	{ 2, 0x00180002, 2, 0 },
	{ 2, 0x00180002, 0, UNLOCK_TIME(0x6270) },
	{ 2, 0x00180000, 0, UNLOCK_TIME(0x1194) },
	{ 0, 0, 0, 0 },
	{ 2, 0x00170002, 0, UNLOCK_TIME(0x7080) },
	{ 2, 0x00170002, 2, 0 },
	{ 2, 0x00150002, 2, 0 },
	{ 2, 0x00150000, 2, 0 },
	{ 6, 2, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 6, 26, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 6, 25, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
};

UnlockDef unlock_botsetup_duckman = { 6, 3, 2, 0 };
UnlockDef unlock_botsetup_robofish = { 6, 6, 2, 0 };
UnlockDef unlock_botsetup_impersonator = { 6, 12, 2, 0 };
UnlockDef unlock_botsetup_gingerbread = { 6, 18, 2, 0 };
UnlockDef unlock_botsetup_funbunny = { 6, 21, 2, 0 };
UnlockDef unlock_story123 = { 3, 0, 0, 0 };
UnlockDef unlock_story456 = { 4, 0, 0, 0 };
UnlockDef unlock_story789 = { 5, 0, 0, 0 };
UnlockDef unlock_graveyard = { 2, 0x00170001, 2, 0 };
UnlockDef unlock_site = { 2, 0x00150001, 2, 0 };
UnlockDef unlock_streets = { 2, 0x000e0001, 2, 0 };
UnlockDef unlock_lab = { 2, 0x00020001, 2, 0 };
UnlockDef unlock_bank = { 2, 0x00050001, 2, 0 };
UnlockDef unlock_spaceship = { 2, 0x00090001, 2, 0 };
UnlockDef unlock_mall = { 2, 0x00080001, 2, 0 };
UnlockDef unlock_compound = { 2, 0x00180001, 2, 0 };
UnlockDef unlock_future = { 2, 0x001b0001, 2, 0 };
UnlockDef unlock_botset1 = { 2, 0x00020000, 2, 0 };
UnlockDef unlock_botset2 = { 2, 0x00050000, 2, 0 };
UnlockDef unlock_botset3 = { 2, 0x00090000, 2, 0 };
UnlockDef unlock_botset4 = { 2, 0x00080000, 2, 0 };
UnlockDef unlock_botset5 = { 2, 0x00180000, 2, 0 };
UnlockDef unlock_botset6 = { 6, 0, 2, 0 };
UnlockDef unlock_botset7 = { 6, 24, 2, 0 };
UnlockDef unlock_challengemode = { 2, 0x001b0000, 2, 0 };

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 4\n"
	"\t.word (levelAvail + 0x34), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x34)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x34), (levelAvail + 0x34)\n"
	"\t.word (levelAvail + 0x110), (levelAvail + 0x98), (levelAvail + 0x128), (levelAvail + 0x80)\n"
	"\t.word (levelAvail + 0x34), (levelAvail + 0xc8), (levelAvail + 0x68), (levelAvail + 0xe0)\n"
	"\t.word (levelAvail + 0xf8), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x34)\n"
	"\t.word (levelAvail + 0xb0), (levelAvail + 0x34), (levelAvail + 0x34), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x48), (levelAvail + 0x34), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x140), (levelAvail + 0x48), (levelAvail + 0x140)\n"
	"\t.word (levelAvail + 0x140), (levelAvail + 0x48), (levelAvail + 0x140), (levelAvail + 0x50)\n"
	"\t.p2align 3\n"
	"\t.word (botsetAvail + 0x2c), (botsetAvail + 0x34), (botsetAvail + 0x4c), (botsetAvail + 0x64)\n"
	"\t.word (botsetAvail + 0x7c), (botsetAvail + 0x94), (botsetAvail + 0xac), (botsetAvail + 0xc4)\n"
	"\t.p2align 3\n"
	"\t.word (unlockedEx + 0x340), (unlockedEx + 0x2d8), (unlockedEx + 0x20c), (unlockedEx + 0x5c)\n"
	"\t.word (unlockedEx + 0xec), (unlockedEx + 0x17c), (unlockedEx + 0x2e0), 0\n"
	"\t.popsection\n"
);

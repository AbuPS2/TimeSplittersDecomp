/* TimeSplitters (USA) v2.00, game/signon.c. */
typedef struct {
	int val;
	int disp_val;
} GVDisp;

typedef struct {
	int value;
	int min;
	int max;
	int flags;
	GVDisp *disp;
	void (*onchange)(void *, int);
	int unk18;
	int unk1c;
	int unk20;
	int unk24;
} GameVar;

typedef struct {
	int flags;
	int unk04;
	int unk08[18];
	int parms_80;
} GameParms;

typedef struct {
	unsigned char name[32];
	int prefs[24];
	int settings;
	int stats[701];
} Signon;

typedef struct {
	int slot;
	int fileid;
} SignonInfo;

extern GVDisp disp_yesno[];
extern GameParms curgameparms;
extern int tickframenum;
extern int rtcGetTime(void);
extern void *memAlloc(int size, int flags);
extern void *memset(void *s, int c, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern char *strcpy(char *dst, const char *src);
extern int memcardFileSize(int size);
extern void playerprefsNew(int *prefs);
extern void statsNew(int *stats);
extern void signonDelete(int idx);
extern int signonCount(void);
extern int signonGet(int idx);

extern Signon *signonarray;
extern int curgamestatus;
extern int playersignon[4];
extern int multiplayer_gamestatus[702];
extern SignonInfo signoninfo[144];

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/playerprefsNew.s\"\n"
	"\t.include \"asm/fn/statsCombine.s\"\n"
	"\t.popsection\n"
);

int statsGet(void) {
	return curgamestatus;
}

int *statsGetPlayer(int idx) {
	int s = signonGet(idx);
	if ((curgameparms.parms_80 & 0x2000) || s < 0) {
		return multiplayer_gamestatus;
	}
	return signonarray[s].stats;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/statsDebug.s\"\n"
	"\t.include \"asm/fn/statsNew.s\"\n"
	"\t.popsection\n"
);

int *settingsGet(void) {
	return &signonarray[signonGet(0)].settings;
}

void settingsNew(int *s) {
	*s = 0;
}

int signonFileGetFree(Signon *s) {
	int i;
	for (i = 0; i < 16; i++, s++) {
		if (!s->name[0]) {
			return i;
		}
	}
	return -1;
}

int signonGetFree(void) {
	Signon *s = signonarray;
	int i;
	for (i = 0; i < 144; i++, s++) {
		if (!s->name[0]) {
			return i;
		}
	}
	return -1;
}

int signonMakeFileId(void) {
	int f = (tickframenum % 60) << 26;
	return (rtcGetTime() & 0x03ffffff) | f;
}

int signonNew(const char *name) {
	int idx = signonGetFree();
	if (idx >= 0) {
		Signon *s = &signonarray[idx];
		strcpy((char *)s->name, name);
		playerprefsNew(s->prefs);
		settingsNew(&s->settings);
		statsNew(s->stats);
		signoninfo[idx].fileid = 0;
		signoninfo[idx].slot = -1;
		return idx;
	}
	return -1;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/signonFileGetName.s\"\n"
	"\t.include \"asm/fn/signonGetName.s\"\n"
	"\t.include \"asm/fn/signonCheckSlot.s\"\n"
	"\t.include \"asm/fn/signonAddFile.s\"\n"
	"\t.popsection\n"
);

int signonFileCount(Signon *s) {
	int i = 0;
	while (i < 16 && s->name[0]) {
		i++;
		s++;
	}
	return i;
}

void signonFileDelete(Signon *s, int idx) {
	if (idx < 15) {
		memcpy(&s[idx], &s[idx + 1], (15 - idx) * sizeof(Signon));
	}
	s[15].name[0] = 0;
}

int signonFileSize(void) {
	return memcardFileSize(0xb790);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/signonDelete.s\"\n"
	"\t.popsection\n"
);

int signonCount(void) {
    int i;
    for (i = 0; i < 144; i++) {
        if (signonarray[i].name[0] == 0) {
            break;
        }
    }
    return i;
}

int signonMemCount(void) {
    int count = 0;
    int i;
    for (i = 0; i < 144 && signonarray[i].name[0] != 0; i++) {
        if (signoninfo[i].slot == 8) {
            count++;
        }
    }
    return count;
}

void signonSet(int idx, int val) {
	playersignon[idx] = val;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/signonMake.s\"\n"
	"\t.popsection\n"
);

void debugsignon(void) {
	int i;
#ifdef VERSION_EU
	if ((tickframenum % 50) == 0) {
#else
	if ((tickframenum % 60) == 0) {
#endif
		for (i = 0; i < signonCount(); i++) {
		}
	}
}

int signonGet(int idx) {
	return playersignon[idx];
}

GameVar gv_autosave = { 1, 0, 1, 0, disp_yesno, 0, 0, 0, 0, 0 };
SignonInfo signoninfo[144] = { { 0 } };

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
	"\t.word (statsCombine + 0x27c), (statsCombine + 0x27c), (statsCombine + 0x28c), (statsCombine + 0x284)\n"
	"\t.word (statsCombine + 0x284), 0, 0, 0\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl signonarray\n"
	"signonarray:\n"
#ifdef VERSION_US
	"\t.word 0x00000000, 0x7f7fffff, 0x7f7fffff, 0x00000000\n"
#else
	"\t.word 0x00000000\n"
#endif
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl curgamestatus\n"
	"curgamestatus:\n"
	"\t.space 4\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl playersignon\n"
	"playersignon:\n"
	"\t.space 16\n"
	"\t.globl multiplayer_gamestatus\n"
	"multiplayer_gamestatus:\n"
	"\t.space 2808\n"
	"\t.popsection\n"
);

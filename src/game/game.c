/* TimeSplitters (USA) v2.00, game/game.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[64];
    int levelnum;
    int pad44;
    int gametype;
    int pad4c;
    int flags;
    int pad54[3];
    int scorelimit;
    int pad64[3];
} GameParms;

typedef struct {
    int pad0;
    int id;
    u8 pad8[8];
} RankEntry;

typedef struct {
    int id;
    u8 pad4[16];
} LastStandInfo;

typedef struct {
    u8 pad0[248];
    int alive;
    u8 padfc[4624 - 252];
} ChrInfo;

typedef struct {
    u8 pad0[248];
    int state;
    u8 padfc[680 - 252];
    int destpad;
} EscortData;

typedef struct {
    u8 pad0[8];
    int mode;
    u8 padc[340];
    EscortData *data;
} Prop;

typedef struct {
    int flags;
    int pad4;
    int type;
    u8 padc[12];
    int extref;
    u8 pad1c[16];
    int unk2c;
} LvSetupProp;

typedef struct {
    u8 pad0[16];
    LvSetupProp *props;
    int numprops;
} LvSetup;

extern int restart;
extern int lvend;
extern int lvlevelnum;
extern int lvnumplayers;
extern int numactivechars;
extern ChrInfo *chrinfo;
extern Prop *escort[];

LvSetup *lvGetLevelSetup(int level);
int lvCheckCreateFlags(int flags);
int padNumFromExtref(int extref);

void frontmpgSetFlags(int f);
void timePause(int pause);
void gameEndLevelSound(void);
void ingamemenuStart(int p);
int gameStatusUpdated(void);
int teamGetScore(int t);
int UnlockCombo(void);
void gameLevelCompleted(void);
int enemyGetNumBases(void);
u8 *enemyGetBase(int idx);
void lvEnd(void);
void musicEnd(void);

__asm__(".include \"asm/data/game/game.c.0/data.s\"");
__asm__(".include \"asm/data/game/game.c.0/rodata.s\"");
__asm__(".include \"asm/data/game/game.c.0/lit4.s\"");
__asm__(".include \"asm/data/game/game.c.0/sdata.s\"");

extern GameParms curgameparms;
extern RankEntry *gameranksteam[108];
extern RankEntry *gamerankschr[108];
extern LastStandInfo lsdesc[5];

extern int gameframe;
extern int gamestate;
extern int gameranksizeteam;
extern int gameranksizechr;

#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/game/game.c.0/sdata.p1.s\"");
#endif

int bagowner __attribute__((section(".sbss")));
int numkobagpos __attribute__((section(".sbss")));
int bagspawntimer __attribute__((section(".sbss")));
int kobagpropnum __attribute__((section(".sbss")));
int escortee_destpad __attribute__((section(".sbss")));
int endlevelcount __attribute__((section(".sbss")));

static char timestr_pad[24] __attribute__((section(".bss")));
u8 kobagpos[80] __attribute__((section(".bss")));
RankEntry ranktableteam[54] __attribute__((section(".bss")));
RankEntry ranktablechr[54] __attribute__((section(".bss")));
GameParms deferedgameparms __attribute__((section(".bss")));

typedef struct {
#ifdef VERSION_US_1_1
    char *name;
#else
    short textid;
    short pad;
#endif
    int colour;
} TeamName;

extern TeamName teamNames[];
extern char teamNameFormat[];
char *vafmt(char *fmt, ...);
__asm__(".set teamNames, teamdata - 8");

#ifdef VERSION_US_1_1
extern char teamNameFirst[];
extern char teamNameSecond[];
__asm__(".pushsection .rodata\n.set teamNameFirst, . - 600\n.set teamNameSecond, . - 584\n.popsection\n");
__asm__(".pushsection .sdata\n.set teamNameFormat, . - 56\n.popsection\n");
#elif defined(VERSION_EU)
__asm__(".pushsection .sdata\n.set teamNameFormat, . - 64\n.popsection\n");
#else
__asm__(".pushsection .sdata\n.set teamNameFormat, . - 48\n.popsection\n");
#endif

#ifndef VERSION_US_1_1
extern int cur_language;
extern char **languages[];
#endif

char *gameGetTeamName(int team) {
    if (curgameparms.gametype == 4) {
        if (team == 1) {
#ifdef VERSION_US_1_1
            return teamNameFirst;
#else
            return languages[cur_language][423];
#endif
        }
        if (team == 2) {
#ifdef VERSION_US_1_1
            return teamNameSecond;
#else
            return languages[cur_language][424];
#endif
        }
    }
#ifdef VERSION_US_1_1
    return vafmt(teamNameFormat, teamNames[team].name);
#else
    return vafmt(teamNameFormat, languages[cur_language][706],
                 languages[cur_language][teamNames[team].textid]);
#endif
}
/* Use R5900 scheduling for the integer divides in this formatter. */
__asm__(".set push\n.set arch=r5900");
extern char bagTagTimeFormat[];

#ifdef VERSION_US_1_1
extern char bagTagEmptyTime[];
__asm__(".pushsection .rodata\n.set bagTagTimeFormat, . - 568\n.popsection\n");
__asm__(".pushsection .sdata\n.set bagTagEmptyTime, . - 48\n.popsection\n");
#else
__asm__(".pushsection .rodata\n.set bagTagTimeFormat, . - 384\n.popsection\n");
#endif

char *gameFormatBagTagTime(int ticks) {
#ifdef VERSION_EU
    const int framesPerSecond = 50;
#else
    const int framesPerSecond = 60;
#endif
    int seconds = ticks / framesPerSecond;
    int minutes = seconds / 60;
    int tenths = (ticks % framesPerSecond) / (framesPerSecond / 10);
    if (minutes >= 100) {
        minutes = 99;
    }
    if (ticks == 0) {
#ifdef VERSION_US_1_1
        return bagTagEmptyTime;
#else
        return languages[cur_language][440];
#endif
    }
    return vafmt(bagTagTimeFormat, minutes, seconds % 60, tenths);
}

__asm__(".set pop");

__asm__(".include \"asm/fn/gameFormatTime.s\"");
__asm__(".include \"asm/fn/gameModeDisplayRank.s\"");

int UnlockCombo(void) {
    return 0;
}

int UnlockCombo2(void) {
    return 0;
}

__asm__(".include \"asm/fn/gameStatusUpdated.s\"");
__asm__(".include \"asm/fn/gameEndLevelSound.s\"");

void gameLevelRestart(void) {
    restart = 1;
    gamestate = 5;
}

void gameLevelQuit(void) {
    restart = 0;
    gamestate = 5;
}

void gameLevelCompleted(void) {
    int i;
    if (gameStatusUpdated()) {
        frontmpgSetFlags(0x10000);
    }
    gamestate = 4;
    timePause(1);
    gameEndLevelSound();
    if (curgameparms.gametype < 8) {
        if (curgameparms.gametype > 0) {
            for (i = 0; i < lvnumplayers; i++) {
                ingamemenuStart(i);
            }
        }
    }
}

void gmStoryTick(void) {
    int i = 0;
    while (i < lvnumplayers + numactivechars) {
        if (chrinfo[i].alive > 0) {
            curgameparms.flags |= 0x10000000;
            gameLevelCompleted();
            break;
        }
        i++;
    }
    if (UnlockCombo()) {
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
}

__asm__(".include \"asm/fn/gmDeathmatchTick.s\"");
__asm__(".include \"asm/fn/gmBagTagTick.s\"");

void gmCtfTick(void) {
    if (curgameparms.scorelimit != 0) {
        int i;
        for (i = 0; i < 5; i++) {
            if (teamGetScore(i + 1) == curgameparms.scorelimit) {
                gameLevelCompleted();
                break;
            }
        }
    }
    if (UnlockCombo()) {
        gameLevelCompleted();
    }
}

void knockoutSetup(void) {
    LvSetup *setup = lvGetLevelSetup(lvlevelnum);
    int i;
    numkobagpos = 0;
    kobagpropnum = 0;
    for (i = 0; i < setup->numprops && numkobagpos < 20; i++) {
        LvSetupProp *p = &setup->props[i];
        if (lvCheckCreateFlags(p->flags) && p->type == 1) {
            if (kobagpropnum == 0) {
                kobagpropnum = p->pad4;
            }
            ((int *)kobagpos)[numkobagpos++] = p->unk2c;
        }
    }
    bagspawntimer = 0;
}
__asm__(".include \"asm/fn/gmKnockOutTick.s\"");
void gmEscortSetup(void) {
    LvSetup *setup = lvGetLevelSetup(lvlevelnum);
    escortee_destpad = -1;
    if (setup != 0) {
        int i;
        for (i = 0; i < setup->numprops; i++) {
            LvSetupProp *p = &setup->props[i];
            if (lvCheckCreateFlags(p->flags) && p->type == 16) {
                escortee_destpad = padNumFromExtref(p->extref);
                break;
            }
        }
    }
}

int gmEscorteeReachedDest(void) {
    if (escortee_destpad >= 0 && escort[0] != 0 && escort[0]->mode == 8 && escort[0]->data->destpad == escortee_destpad) {
        return 1;
    }
    return 0;
}
void gmEscortTick(void) {
    EscortData *data = escort[0]->data;
    int i;
    for (i = 0; i < 5; i++) {
        if (teamGetScore(i + 1) > 0) {
            curgameparms.flags |= 0x20000000;
            gameLevelCompleted();
            break;
        }
    }
    if (gmEscorteeReachedDest()) {
        data->state = 1;
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
    if (UnlockCombo()) {
        curgameparms.flags |= 0x10000000;
        gameLevelCompleted();
    }
}

LastStandInfo *getLastStandInfo(int id) {
    int i;
    for (i = 0; i < 5; i++) {
        if (lsdesc[i].id == id) {
            return &lsdesc[i];
        }
    }
    return 0;
}

int gmLastStandAllBasesDestroyed(void) {
    int i;
    for (i = 0; i < enemyGetNumBases(); i++) {
        if (*(float *)(enemyGetBase(i) + 532) < 1.0f) {
            break;
        }
    }
    if (i != 0 && i == enemyGetNumBases()) {
        return 1;
    }
    return 0;
}
__asm__(".include \"asm/fn/gmLastStandTick.s\"");

int gameGetRankTeam(int id) {
    int i;
    for (i = 0; i < gameranksizeteam; i++) {
        if (gameranksteam[i]->id == id) {
            return i;
        }
    }
    return 0;
}

int gameGetRankChr(int id) {
    int i;
    for (i = 0; i < gameranksizechr; i++) {
        if (gamerankschr[i]->id == id) {
            return i;
        }
    }
    return 0;
}

__asm__(".include \"asm/fn/gameLevelTick.s\"");
void gameDeferedReset(GameParms *parms) {
    deferedgameparms = *parms;
    if (parms->levelnum == 104 || lvlevelnum == 104) {
        lvend = 666;
    } else {
        musicEnd();
        endlevelcount = 5;
        gamestate = 6;
    }
}
__asm__(".include \"asm/fn/gameRestart.s\"");
__asm__(".include \"asm/fn/gameReset.s\"");
__asm__(".include \"asm/fn/gameResetAfter.s\"");
__asm__(".include \"asm/fn/gameTick.s\"");

void gameEnd(void) {
    gamestate = 2;
    lvEnd();
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

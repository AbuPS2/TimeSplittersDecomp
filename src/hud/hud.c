/* TimeSplitters (USA) v2.00, hud/hud.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk0[276];
    int scoretime;
    int scoreval;
    char msg[63];
    u8 msgend;
    int msgtimer;
} HudParms;

extern int updateframesi;
extern HudParms hudparms[4];
extern int curgameparms[];
char *strncpy(char *dst, const char *src, unsigned int n);
void hudRestart(void);

__asm__(".include \"asm/data/hud/hud.c.0/data.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/rodata.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/lit4.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/sdata.s\"");
#ifdef VERSION_US
__asm__(".include \"asm/data/hud/hud.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/hud/hud.c.0/sbss.s\"");
__asm__(".include \"asm/data/hud/hud.c.0/bss.s\"");

__asm__(".include \"asm/fn/hudGetBagIconFileName.s\"");
__asm__(".include \"asm/fn/hudPreload.s\"");
__asm__(".include \"asm/fn/hudRestart.s\"");

void hudReset(void) {
    hudRestart();
}

void hudMessage(int player, const char *msg) {
    HudParms *hp = &hudparms[player];
    if (msg == 0) {
        hp->msgtimer = 0;
    } else {
        strncpy(hp->msg, msg, 64);
        hp->msgend = 0;
        hp->msgtimer = 1;
    }
}

void hudMessageTick(int player) {
    HudParms *hp = &hudparms[player];
#ifdef VERSION_EU
    const int msg_frames = 150;
#else
    const int msg_frames = 180;
#endif
    if (hp->msgtimer != 0) {
        if (hp->msgtimer < msg_frames) {
            hp->msgtimer += updateframesi;
            if (hp->msgtimer < msg_frames) {
                return;
            }
        }
        hp->msgtimer = 0;
    }
}
__asm__(".include \"asm/fn/hudMessageDraw.s\"");
__asm__(".include \"asm/fn/hudTick.s\"");

void hudShowScore(int player, int val) {
    HudParms *hp = &hudparms[player];
    hp->scoreval = val;
    if (hp->scoretime == 0) {
        hp->scoretime = 1;
    } else if (hp->scoretime >= val - 32) {
        hp->scoretime = val - hp->scoretime;
    }
}

__asm__(".include \"asm/fn/drawTitleBox.s\"");
__asm__(".include \"asm/fn/hudBaseGfx.s\"");
__asm__(".include \"asm/fn/hudAmountBarGfx.s\"");
__asm__(".include \"asm/fn/drawValueBox.s\"");
int hudScoreWidth(void) {
    return (curgameparms[18] == 1) ? 100 : 54;
}
__asm__(".include \"asm/fn/hudScoreGfx.s\"");
__asm__(".include \"asm/fn/hudChallengeTimeLeftGfx.s\"");
__asm__(".include \"asm/fn/hudChallengeScoreGfx.s\"");
__asm__(".include \"asm/fn/hudLSScoreGfx.s\"");
__asm__(".include \"asm/fn/hudRankGfx.s\"");
__asm__(".include \"asm/fn/hudBagIconGfx.s\"");
__asm__(".include \"asm/fn/hudAmmoGfx.s\"");
__asm__(".include \"asm/fn/hudMinesGfx.s\"");
__asm__(".include \"asm/fn/hudRadarGfx.s\"");
__asm__(".include \"asm/fn/hudPainGfx.s\"");
__asm__(".include \"asm/fn/hudMeterGfx.s\"");
__asm__(".include \"asm/fn/hudGfx.s\"");

void hudEnd(void) {
}

/* TimeSplitters (USA) v2.00, pad/pad.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int extref;
    int flags;
    u8 pad8[20];
} Pad;

typedef struct {
    int flags;
    int from;
    int to;
    int padc;
    int pad10;
} Link;

typedef struct {
    short next;
    u8 pad2[14];
} Route;

typedef struct {
    u8 pad0[72];
    int gametype;
} GameParms;

extern int restart;
extern int lvlevelnum;
extern GameParms curgameparms;

int sprintf(char *s, const char *fmt, ...);
void *memAlloc(int size, int align);
void memset(void *dst, int val, int size);
void preloadAddFile(const char *name, int flag);
int hr_calcestcost(int from, int to);
int r_calcestcost(int from, int to);

__asm__(".include \"asm/data/pad/pad.c.0/lit4.s\"");

int pad_rev __attribute__((section(".sdata"))) = 1;
Pad *levelpads __attribute__((section(".sdata"))) = 0;
Link *levellinks __attribute__((section(".sdata"))) = 0;
void *levelpadsextra __attribute__((section(".sdata"))) = 0;
int lastroutecost __attribute__((section(".sdata"))) = 0;
int lasthallroutecost __attribute__((section(".sdata"))) = 0;
int plmode __attribute__((section(".sdata"))) = 1;
int linkmode __attribute__((section(".sdata"))) = 0;
int padflagmode __attribute__((section(".sdata"))) = 0;
int aimpad __attribute__((section(".sdata"))) = 0;
int lastpad __attribute__((section(".sdata"))) = 0;
int curpad __attribute__((section(".sdata"))) = 0;
int curpadnum __attribute__((section(".sdata"))) = -1;
int lastpadnum __attribute__((section(".sdata"))) = -1;
int curhall __attribute__((section(".sdata"))) = 0;
__asm__(".include \"asm/data/pad/pad.c.0/sdata.003c_0060.s\"");
int numpads __attribute__((section(".sdata"))) = 0;
int numlinks __attribute__((section(".sdata"))) = 0;
int halls __attribute__((section(".sdata"))) = 0;
int numhalls __attribute__((section(".sdata"))) = 0;

int numactivepads __attribute__((section(".sbss")));
int numactiveintlinks __attribute__((section(".sbss")));
int numactivehalllinks __attribute__((section(".sbss")));
static int pad_sbss_pad0 __attribute__((section(".sbss")));
int hr_openlist __attribute__((section(".sbss")));
static int pad_sbss_pad1 __attribute__((section(".sbss")));
int hr_closedlist __attribute__((section(".sbss")));
static int pad_sbss_pad2 __attribute__((section(".sbss")));
int hr_freelist __attribute__((section(".sbss")));
int hr_destpadnum __attribute__((section(".sbss")));
int hr_desthallnum __attribute__((section(".sbss")));
static int pad_sbss_pad3 __attribute__((section(".sbss")));
int r_openlist __attribute__((section(".sbss")));
static int pad_sbss_pad4 __attribute__((section(".sbss")));
int r_closedlist __attribute__((section(".sbss")));
static int pad_sbss_pad5 __attribute__((section(".sbss")));
int r_freelist __attribute__((section(".sbss")));
int r_destpadnum __attribute__((section(".sbss")));

char padfileinname[64] __attribute__((section(".bss")));
char padfileoutname[64] __attribute__((section(".bss")));
Route hr_routes[1000] __attribute__((section(".bss")));
Route r_routes[1000] __attribute__((section(".bss")));

char *padFileInName(void) {
    if (lvlevelnum == 27 && (
            curgameparms.gametype == 1 || curgameparms.gametype == 2 || curgameparms.gametype == 3 ||
            curgameparms.gametype == 5 || curgameparms.gametype == 6)) {
        sprintf(padfileinname, "host0:pad/data/level%d_reduced.raw", lvlevelnum);
    } else {
        sprintf(padfileinname, "host0:pad/data/level%d.raw", lvlevelnum);
    }
    return padfileinname;
}

char *padFileOutName(void) {
    sprintf(padfileoutname, "host0:pad/data/level%d.dsm", lvlevelnum);
    return padfileoutname;
}

void padMake(void) {
}

void padPreload(void) {
    levelpads = (Pad *)memAlloc(0x10680, 1);
    memset(levelpads, 0, 0x10680);
    levellinks = (Link *)memAlloc(0x157c0, 1);
    memset(levellinks, 0, 0x157c0);
    levelpadsextra = memAlloc(0x10680, 1);
    memset(levelpadsextra, 0, 0x10680);
    if (lvlevelnum == 100) {
        numpads = 0;
        numlinks = 0;
        numactivepads = 0;
        numactiveintlinks = 0;
        numactivehalllinks = 0;
        numhalls = 0;
    } else {
        preloadAddFile(padFileInName(), 0);
    }
}

void padRestart(void) {
    int i;
    for (i = 0; i < numpads; i++) {
        levelpads[i].flags &= ~0x10000;
    }
}

__asm__(".include \"asm/fn/padReset.s\"");

void padEnd(void) {
    if (!restart) {
        levelpads = 0;
        levellinks = 0;
    }
}

void padOnePadLabelGfx(void) {
}

void padOnePadLabelExtrefGfx(void) {
}

void padPadExtrefGfx(void) {
}

void padOnePadGfx(void) {
}

void padDrawLineGfx(void) {
}

void padOneLinkGfx(void) {
}

void printpadinfo(void) {
}

__asm__(".include \"asm/fn/generatepad.s\"");
__asm__(".include \"asm/fn/createpad.s\"");
__asm__(".include \"asm/fn/deletelink.s\"");
__asm__(".include \"asm/fn/deletepad.s\"");
__asm__(".include \"asm/fn/newlink.s\"");
__asm__(".include \"asm/fn/findlink.s\"");
__asm__(".include \"asm/fn/padGetLinkNum.s\"");
__asm__(".include \"asm/fn/findpadslinked2pad.s\"");

int padvalid(Pad *p) {
    int ok = 0;
    if (p && (p->flags & 1) && p->extref != -1) {
        ok = 1;
    }
    return ok;
}

__asm__(".include \"asm/fn/createlink.s\"");
__asm__(".include \"asm/fn/counthallpads.s\"");
__asm__(".include \"asm/fn/padFlagsToString.s\"");

void padTogglePadFlag(Pad *p, int flag) {
    if (p->flags & flag) {
        p->flags &= ~flag;
    } else {
        p->flags |= flag;
    }
}

__asm__(".include \"asm/fn/padInfoGfx.s\"");

void padDisplayPads(void) {
}

void padGfx(void) {
}

int padNumFromExtref(int extref) {
    int i;
    for (i = 0; i < numpads; i++) {
        if (levelpads[i].extref == extref) {
            return i;
        }
    }
    return -1;
}

void linkEnable(int idx) {
    levellinks[idx].flags |= 1;
}

void linkDisable(int idx) {
    levellinks[idx].flags &= 0xfffffffe;
}

__asm__(".include \"asm/fn/findTwinPlugPad.s\"");
__asm__(".include \"asm/fn/padLinkTileSetPads.s\"");
__asm__(".include \"asm/fn/padAddTilePads.s\"");
__asm__(".include \"asm/fn/padLoad.s\"");
__asm__(".include \"asm/fn/padSetRoomNums.s\"");
__asm__(".include \"asm/fn/padCheckLinks.s\"");
__asm__(".include \"asm/fn/padSave.s\"");
__asm__(".include \"asm/fn/editTranslate.s\"");
__asm__(".include \"asm/fn/editRotate.s\"");

__asm__(".include \"asm/fn/hr_initroutes.s\"");

__asm__(".include \"asm/fn/hr_addroute.s\"");
__asm__(".include \"asm/fn/hr_findroute.s\"");
__asm__(".include \"asm/fn/hr_findroutetohall.s\"");
__asm__(".include \"asm/fn/hr_deleteroute.s\"");
__asm__(".include \"asm/fn/hr_calcestcost.s\"");

int hr_calclinkcost(int *link) {
    return hr_calcestcost(link[1], link[2]);
}

__asm__(".include \"asm/fn/hr_addnewroutes.s\"");
__asm__(".include \"asm/fn/hallrouteCalc.s\"");

__asm__(".include \"asm/fn/r_initroutes.s\"");

__asm__(".include \"asm/fn/r_addroute.s\"");
__asm__(".include \"asm/fn/r_findroute.s\"");
__asm__(".include \"asm/fn/r_deleteroute.s\"");
__asm__(".include \"asm/fn/r_calcestcost.s\"");

int r_calclinkcost(int *link) {
    return r_calcestcost(link[1], link[2]);
}

__asm__(".include \"asm/fn/r_addnewroutes.s\"");
__asm__(".include \"asm/fn/routeCalc.s\"");
__asm__(".include \"asm/fn/closestpad.s\"");
__asm__(".include \"asm/fn/closestpadinlist.s\"");
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
__asm__(
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.align 3\n"
    "\t.popsection\n"
    ".include \"asm/data/pad/pad.c.0/rodata.0068_0180.s\""
);

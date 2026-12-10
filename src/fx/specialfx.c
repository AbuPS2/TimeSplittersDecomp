/* TimeSplitters (USA) v2.00, fx/specialfx.c. */

void specialfxRestart(void);
void spawnfxTick(void);
void specialfxGroupsTick(void);

typedef struct {
    unsigned char pad[92];
} SpecialFxGroup;

extern SpecialFxGroup fxgroups[];

__asm__(".include \"asm/data/fx/specialfx.c.0/data.s\"");
__asm__(".include \"asm/data/fx/specialfx.c.0/rodata.s\"");
__asm__(".include \"asm/data/fx/specialfx.c.0/lit4.s\"");
__asm__(".include \"asm/data/fx/specialfx.c.0/sbss.s\"");

__asm__(".include \"asm/fn/specialfxPreload.s\"");
__asm__(".include \"asm/fn/specialfxRestart.s\"");
void specialfxReset(void) {
    specialfxRestart();
}

void specialfxFree(int idx);
void specialfxEnd(void) {
    int i;
    for (i = 0; i < 56; i++) {
        specialfxFree(i);
    }
}
__asm__(".include \"asm/fn/specialfxCreate.s\"");
__asm__(".include \"asm/fn/specialfxNew.s\"");
void specialfxFreePtr(void *p) {
    int i;
    if (p != 0) {
        for (i = 0; i < 56; i++) {
            if (p == &fxgroups[i]) {
                specialfxFree(i);
                return;
            }
        }
    }
}
__asm__(".include \"asm/fn/specialfxFree.s\"");
__asm__(".include \"asm/fn/quadRenderAligned.s\"");
__asm__(".include \"asm/fn/specialfxTimeSplitterRadiusGfx.s\"");
__asm__(".include \"asm/fn/specialfxTimeSplitterHandsGfx.s\"");
__asm__(".include \"asm/fn/specialfxBlastRadius.s\"");
__asm__(".include \"asm/fn/specialfxGfx.s\"");
__asm__(".include \"asm/fn/spawnfxTick.s\"");
__asm__(".include \"asm/fn/specialfxBlastShardTick.s\"");
__asm__(".include \"asm/fn/specialfxOccasionalRocketSmokeTick.s\"");
__asm__(".include \"asm/fn/specialfxPlanetSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxPlanetSpawnGlowTick.s\"");
__asm__(".include \"asm/fn/specialfxRotateSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxBlastSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxRingSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxSphereSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxPickupSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxTimesplitterRadiusTick.s\"");
__asm__(".include \"asm/fn/specialfxTimesplitterHandsTick.s\"");
__asm__(".include \"asm/fn/specialfxGroupsTick.s\"");
void specialfxTick(void) {
    spawnfxTick();
    specialfxGroupsTick();
}

__asm__(".include \"asm/fn/specialfxNewSpawn.s\"");
void specialfxFreeSpawn(int *p) {
    if (p != 0) {
        *p = -1;
    }
}

__asm__(".include \"asm/fn/specialfxIsOutdoors.s\"");
__asm__(".include \"asm/fn/specialfxCalcDistSqFromWall.s\"");
__asm__(".include \"asm/fn/specialfxIsSpace.s\"");
__asm__(".include \"asm/fn/specialfxGetBestSpawnType.s\"");
__asm__(".include \"asm/fn/specialfxUpdatePos.s\"");

/* TimeSplitters (USA) v2.00, prop/prop.c. */

typedef struct {
    void *fn;
    int unk4;
    void *data;
} PropHandler;

typedef struct {
    int type;
    void *ob;
    char *name;
    int obnum;
    int unk10[2];
    int flags;
} PropDef;

typedef struct {
    unsigned char pad0[20];
    int locked;
    int open;
} DoorData;

typedef struct {
    unsigned char pad0[28];
    unsigned int flags;
    unsigned char pad20[320];
    DoorData *door;
    unsigned char pad164[4];
    PropHandler handlers[4];
} Prop;

extern int controlPanelActivated;
extern int s_PropWallMem[];
extern PropDef proptable[];
extern Prop *doors[];

void pickupposRestart(void);
void propRestartWallMem(void);
void preloadAddOb(int obnum, int arg);
int propNumBallelsNotBlownUp(void);

__asm__(".include \"asm/data/prop/prop.c.0/data.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/rodata.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/lit4.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/sdata.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/sbss.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/bss.s\"");

int propControlPanelActivated(void) {
    return controlPanelActivated;
}

__asm__(".include \"asm/fn/propRestartWallMem.s\"");
void propResetWallMem(void) {
    s_PropWallMem[0] = 0;
    propRestartWallMem();
}
__asm__(".include \"asm/fn/propAllocWallMem.s\"");
__asm__(".include \"asm/fn/propGetOriginalWalls.s\"");
__asm__(".include \"asm/fn/propGetOriginalFloors.s\"");
__asm__(".include \"asm/fn/propDump.s\"");
__asm__(".include \"asm/fn/propRestart.s\"");
__asm__(".include \"asm/fn/propReset.s\"");
__asm__(".include \"asm/fn/propEnd.s\"");
char *propGetName(int type) {
    return proptable[type].name;
}

void propSetOb(int type, void *ob) {
    proptable[type].ob = ob;
}

void propSetHandler(Prop *p, int idx, void *fn, void *data) {
    p->handlers[idx].data = data;
    p->handlers[idx].fn = fn;
}

int getPropType(int type) {
    return proptable[type].type;
}

__asm__(".include \"asm/fn/propAddPreLoad.s\"");
__asm__(".include \"asm/fn/propGetAimProp.s\"");
__asm__(".include \"asm/fn/propCalculateWalls.s\"");
__asm__(".include \"asm/fn/propCalculateFloors.s\"");
__asm__(".include \"asm/fn/propCalculateWallsFloorsOriginal.s\"");
__asm__(".include \"asm/fn/propCalculateCentrePos.s\"");
__asm__(".include \"asm/fn/propAllocateWallsFloors.s\"");
__asm__(".include \"asm/fn/propNeedsWallsFloorsCalculating.s\"");
__asm__(".include \"asm/fn/propNeedsBoundsCalculating.s\"");
int propDoCollisionsCanNotPush(int type) {
    return proptable[type].flags & 0x10;
}
__asm__(".include \"asm/fn/propDoCollisionsCanPush.s\"");
__asm__(".include \"asm/fn/propPutPropInCollisionList.s\"");
__asm__(".include \"asm/fn/getfreehead.s\"");
__asm__(".include \"asm/fn/freehead.s\"");
__asm__(".include \"asm/fn/propNew.s\"");
__asm__(".include \"asm/fn/initDamagedProps.s\"");
__asm__(".include \"asm/fn/getPropViewportDrawFlags.s\"");
__asm__(".include \"asm/fn/WritePropKeyFile.s\"");
__asm__(".include \"asm/fn/propEditSave.s\"");
__asm__(".include \"asm/fn/propGetNewExtref.s\"");
__asm__(".include \"asm/fn/propDelete.s\"");
__asm__(".include \"asm/fn/propRemovePropFromCollisionList.s\"");
__asm__(".include \"asm/fn/remoteGetPivoteOffset.s\"");
__asm__(".include \"asm/fn/remoteGetPivotePos.s\"");
__asm__(".include \"asm/fn/remotePropNew.s\"");
__asm__(".include \"asm/fn/doorNewInVolume.s\"");
void doorActivate(Prop *p) {
    p->flags |= 1;
}
__asm__(".include \"asm/fn/doorNew.s\"");
__asm__(".include \"asm/fn/gunNew.s\"");
__asm__(".include \"asm/fn/propCalcRooms.s\"");
__asm__(".include \"asm/fn/propSetRoom.s\"");
__asm__(".include \"asm/fn/propUpdate.s\"");
__asm__(".include \"asm/fn/propUpdateRooms.s\"");
__asm__(".include \"asm/fn/propChrCanPickupBag.s\"");
__asm__(".include \"asm/fn/lobsterPropTick.s\"");
__asm__(".include \"asm/fn/pickupPropTick.s\"");
__asm__(".include \"asm/fn/propDropBagOnDrop.s\"");
__asm__(".include \"asm/fn/bagSecuredMessage.s\"");
__asm__(".include \"asm/fn/headPropNew.s\"");
__asm__(".include \"asm/fn/headPropTick.s\"");
__asm__(".include \"asm/fn/doorPropTick.s\"");
void doorLock(int idx) {
    doors[idx]->door->locked = 1;
}

void doorUnlock(int idx) {
    doors[idx]->door->locked = 0;
}

void doorOpen(int idx) {
    doors[idx]->door->open = 1;
}

void doorClose(int idx) {
    doors[idx]->door->open = 0;
}
__asm__(".include \"asm/fn/remoteGetStandPos.s\"");
__asm__(".include \"asm/fn/remoteGetStandAngle.s\"");
__asm__(".include \"asm/fn/remotePropTick.s\"");
__asm__(".include \"asm/fn/chrPropTick.s\"");
__asm__(".include \"asm/fn/chrPropTickAfter.s\"");
__asm__(".include \"asm/fn/corpsePropTick.s\"");
void gunPropTick(void) {
}

__asm__(".include \"asm/fn/droppingPickupPropTick.s\"");
__asm__(".include \"asm/fn/propDrop.s\"");
__asm__(".include \"asm/fn/propUnattach.s\"");
__asm__(".include \"asm/fn/propTickBefore.s\"");
__asm__(".include \"asm/fn/propTickAfter.s\"");
__asm__(".include \"asm/fn/propTickPlayer.s\"");
__asm__(".include \"asm/fn/propGfxRoomPreproc.s\"");
__asm__(".include \"asm/fn/propGfxRoom.s\"");
__asm__(".include \"asm/fn/propAttachUpdate.s\"");
__asm__(".include \"asm/fn/propSetAttached.s\"");
__asm__(".include \"asm/fn/propSetMtxRoll.s\"");
__asm__(".include \"asm/fn/propGetNext.s\"");
__asm__(".include \"asm/fn/propGetNum.s\"");
__asm__(".include \"asm/fn/propLineTestRoom.s\"");
__asm__(".include \"asm/fn/MoveTestPropWalls.s\"");
__asm__(".include \"asm/fn/propMoveTestRoom.s\"");
__asm__(".include \"asm/fn/propFindFloorHeightRoom.s\"");
__asm__(".include \"asm/fn/propSwipeTest.s\"");
__asm__(".include \"asm/fn/propDamage.s\"");
__asm__(".include \"asm/fn/propKill.s\"");
__asm__(".include \"asm/fn/propInPropList.s\"");
__asm__(".include \"asm/fn/propNewPickupOnPadExtref.s\"");
__asm__(".include \"asm/fn/pickupposPreload.s\"");
__asm__(".include \"asm/fn/pickupposRestart.s\"");
void pickupposReset(void) {
    pickupposRestart();
}

__asm__(".include \"asm/fn/pickupposAdd.s\"");
__asm__(".include \"asm/fn/pickupposGfx.s\"");
__asm__(".include \"asm/fn/pickupGetExtraHeight.s\"");
__asm__(".include \"asm/fn/propNewPickup.s\"");
__asm__(".include \"asm/fn/pickupPropDelete.s\"");
__asm__(".include \"asm/fn/propNewCorpse.s\"");
__asm__(".include \"asm/fn/propDeleteCorpse.s\"");
__asm__(".include \"asm/fn/propMakeVisible.s\"");
__asm__(".include \"asm/fn/animMtxTick.s\"");
__asm__(".include \"asm/fn/propMovingPropInRange.s\"");
__asm__(".include \"asm/fn/allocateOverridePointers.s\"");
__asm__(".include \"asm/fn/nullOverridePointers.s\"");
__asm__(".include \"asm/fn/getOverrideChunk.s\"");
__asm__(".include \"asm/fn/allocateOverrideChunk.s\"");
__asm__(".include \"asm/fn/drumDamage.s\"");
__asm__(".include \"asm/fn/crateDamage.s\"");
void metalcrateDamage(void) {
}

__asm__(".include \"asm/fn/baseDamage.s\"");
__asm__(".include \"asm/fn/autogunDamage.s\"");
__asm__(".include \"asm/fn/deergunDamage.s\"");
__asm__(".include \"asm/fn/controlActivate.s\"");
__asm__(".include \"asm/fn/explosionDamage.s\"");
__asm__(".include \"asm/fn/propNumBallelsNotBlownUp.s\"");
int propAllBallelsBlownUp(void) {
    return propNumBallelsNotBlownUp() == 0;
}

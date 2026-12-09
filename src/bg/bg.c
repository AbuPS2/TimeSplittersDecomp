/* TimeSplitters (USA) v2.00, bg/bg.c. */

int bgAmountGlassLeft(void);

__asm__(".include \"asm/data/bg/bg.c.0/data.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/rodata.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/lit4.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/sdata.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/sbss.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/bss.s\"");

__asm__(".include \"asm/fn/bgLoad.s\"");
__asm__(".include \"asm/fn/isroomvisible.s\"");
__asm__(".include \"asm/fn/isRoomVisibleByAnyPlayer.s\"");
__asm__(".include \"asm/fn/bgRoomBBIntersectionNumRooms.s\"");
__asm__(".include \"asm/fn/bgCalcRoomArray.s\"");
__asm__(".include \"asm/fn/bgIsAnyRoomsVisibleByPlayer.s\"");
__asm__(".include \"asm/fn/bgVolumeTransform.s\"");
__asm__(".include \"asm/fn/bgFloorTransform.s\"");
__asm__(".include \"asm/fn/bgWallTransform.s\"");
__asm__(".include \"asm/fn/bgGlassTransform.s\"");
__asm__(".include \"asm/fn/bgRoombbTransform.s\"");
__asm__(".include \"asm/fn/bgPortalTransform.s\"");
__asm__(".include \"asm/fn/bgTileLoad.s\"");
__asm__(".include \"asm/fn/bgTileSetRoomNums.s\"");
__asm__(".include \"asm/fn/bgTileSetPortalNums.s\"");
__asm__(".include \"asm/fn/bgTileSetTextureNums.s\"");
__asm__(".include \"asm/fn/bgTileLoadLevel.s\"");
__asm__(".include \"asm/fn/bgRoomInitBB.s\"");
__asm__(".include \"asm/fn/bgPortalInitBB.s\"");
__asm__(".include \"asm/fn/bgPreload.s\"");
__asm__(".include \"asm/fn/bgPreloadTextures.s\"");
__asm__(".include \"asm/fn/bgCreateRoomProps.s\"");
__asm__(".include \"asm/fn/bgTileSetCreateRoomProps.s\"");
__asm__(".include \"asm/fn/bgRestart.s\"");
__asm__(".include \"asm/fn/bgReset.s\"");
__asm__(".include \"asm/fn/bgEnd.s\"");
__asm__(".include \"asm/fn/bgGfx.s\"");
__asm__(".include \"asm/fn/bgGetRoomsTick.s\"");
__asm__(".include \"asm/fn/bgRoomGetLevel.s\"");
__asm__(".include \"asm/fn/bgRoomBBIntersection.s\"");
__asm__(".include \"asm/fn/bgFloorBBIntersection.s\"");
__asm__(".include \"asm/fn/bgFloorBBIntersectionXZ.s\"");
__asm__(".include \"asm/fn/bgWallBBIntersection.s\"");
__asm__(".include \"asm/fn/bgPortalBBIntersection.s\"");
__asm__(".include \"asm/fn/bgGetNeighbours.s\"");
__asm__(".include \"asm/fn/bgGetFloors.s\"");
__asm__(".include \"asm/fn/bgGetWalls.s\"");
__asm__(".include \"asm/fn/bgGetGlass.s\"");
__asm__(".include \"asm/fn/bgGetVolume.s\"");
__asm__(".include \"asm/fn/bgPortalCalcInit.s\"");
__asm__(".include \"asm/fn/bgPortalDisable.s\"");
__asm__(".include \"asm/fn/bgPortalEnable.s\"");
__asm__(".include \"asm/fn/bgGetPortalFromRooms.s\"");
__asm__(".include \"asm/fn/bgPortalDisableFromRooms.s\"");
__asm__(".include \"asm/fn/bgPortalEnableFromRooms.s\"");
__asm__(".include \"asm/fn/bgPortalBackFaceTest.s\"");
__asm__(".include \"asm/fn/bgPortalCalcBackFace.s\"");
__asm__(".include \"asm/fn/bgPortalCalcRoomDepth.s\"");
__asm__(".include \"asm/fn/bgRoomCalcClip.s\"");
__asm__(".include \"asm/fn/bgPortalCalcOutCode.s\"");
__asm__(".include \"asm/fn/bgPortalPlaneClip.s\"");
__asm__(".include \"asm/fn/bgPortalCalcPos.s\"");
__asm__(".include \"asm/fn/bgPortalTick.s\"");
void bgPortalGfx(void) {
}

void bgPortalGfxRoom(void) {
}

void bgPortalRectGfx(void) {
}

void bgPortalRectGfxRoom(void) {
}

void bgVolumeGfx(void) {
}

void bgFloorGfx(void) {
}

void bgFloorGfxRoom(void) {
}

void bgWallGfx(void) {
}

void bgWallGfxRoom(void) {
}

__asm__(".include \"asm/fn/bgGlassGfxRoom.s\"");
__asm__(".include \"asm/fn/bgPortalCrossed.s\"");
__asm__(".include \"asm/fn/bgLineTest.s\"");
__asm__(".include \"asm/fn/bgHittestDistGlass.s\"");
__asm__(".include \"asm/fn/bgSmashGlass.s\"");
__asm__(".include \"asm/fn/bgGlassSwipeTestRoom.s\"");
__asm__(".include \"asm/fn/bgGlassMoveTestRoom.s\"");
__asm__(".include \"asm/fn/bgGlassLineTestRoom.s\"");
__asm__(".include \"asm/fn/bgProcessGlasshits.s\"");
__asm__(".include \"asm/fn/bgAmountGlassLeft.s\"");
int bgAllGlassBroken(void) {
    return bgAmountGlassLeft() == 0;
}

__asm__(".include \"asm/fn/bgTick.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

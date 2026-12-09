/* TimeSplitters (USA) v2.00, prop/prop.c. */

void pickupposRestart(void);

__asm__(".include \"asm/data/prop/prop.c.0/data.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/rodata.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/lit4.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/sdata.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/sbss.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/bss.s\"");

__asm__(".include \"asm/fn/propControlPanelActivated.s\"");
__asm__(".include \"asm/fn/propRestartWallMem.s\"");
__asm__(".include \"asm/fn/propResetWallMem.s\"");
__asm__(".include \"asm/fn/propAllocWallMem.s\"");
__asm__(".include \"asm/fn/propGetOriginalWalls.s\"");
__asm__(".include \"asm/fn/propGetOriginalFloors.s\"");
__asm__(".include \"asm/fn/propDump.s\"");
__asm__(".include \"asm/fn/propRestart.s\"");
__asm__(".include \"asm/fn/propReset.s\"");
__asm__(".include \"asm/fn/propEnd.s\"");
__asm__(".include \"asm/fn/propGetName.s\"");
__asm__(".include \"asm/fn/propSetOb.s\"");
__asm__(".include \"asm/fn/propSetHandler.s\"");
__asm__(".include \"asm/fn/getPropType.s\"");
__asm__(".include \"asm/fn/propAddPreLoad.s\"");
__asm__(".include \"asm/fn/propGetAimProp.s\"");
__asm__(".include \"asm/fn/propCalculateWalls.s\"");
__asm__(".include \"asm/fn/propCalculateFloors.s\"");
__asm__(".include \"asm/fn/propCalculateWallsFloorsOriginal.s\"");
__asm__(".include \"asm/fn/propCalculateCentrePos.s\"");
__asm__(".include \"asm/fn/propAllocateWallsFloors.s\"");
__asm__(".include \"asm/fn/propNeedsWallsFloorsCalculating.s\"");
__asm__(".include \"asm/fn/propNeedsBoundsCalculating.s\"");
__asm__(".include \"asm/fn/propDoCollisionsCanNotPush.s\"");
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
__asm__(".include \"asm/fn/doorActivate.s\"");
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
__asm__(".include \"asm/fn/doorLock.s\"");
__asm__(".include \"asm/fn/doorUnlock.s\"");
__asm__(".include \"asm/fn/doorOpen.s\"");
__asm__(".include \"asm/fn/doorClose.s\"");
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
__asm__(".include \"asm/fn/propAllBallelsBlownUp.s\"");

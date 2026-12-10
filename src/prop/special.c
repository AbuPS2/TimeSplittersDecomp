/* TimeSplitters (USA) v2.00, prop/special.c. */

extern int restart;
extern void *levelspecials;

__asm__(".include \"asm/data/prop/special.c.0/data.s\"");
__asm__(".include \"asm/data/prop/special.c.0/rodata.s\"");
__asm__(".include \"asm/data/prop/special.c.0/lit4.s\"");
__asm__(".include \"asm/data/prop/special.c.0/sdata.s\"");
__asm__(".include \"asm/data/prop/special.c.0/sbss.s\"");

__asm__(".include \"asm/fn/specialPreload.s\"");
__asm__(".include \"asm/fn/specialRestart.s\"");
__asm__(".include \"asm/fn/specialReset.s\"");
void specialEnd(void) {
    if (!restart) {
        levelspecials = 0;
    }
}
__asm__(".include \"asm/fn/specialPropNew.s\"");
__asm__(".include \"asm/fn/specialPropDelete.s\"");
__asm__(".include \"asm/fn/vtxlistWaterxyzPre.s\"");
__asm__(".include \"asm/fn/vtxlistWaterxyz.s\"");
__asm__(".include \"asm/fn/vtxlistWaterst.s\"");
__asm__(".include \"asm/fn/waterPropNew.s\"");
__asm__(".include \"asm/fn/waterPropTick.s\"");
__asm__(".include \"asm/fn/streamersPropTick.s\"");
__asm__(".include \"asm/fn/reflectionsPropTick.s\"");
__asm__(".include \"asm/fn/scannerPropTick.s\"");
__asm__(".include \"asm/fn/fanPropTick.s\"");
__asm__(".include \"asm/fn/fanshadowPropTick.s\"");
__asm__(".include \"asm/fn/fanscifiPropTick.s\"");
__asm__(".include \"asm/fn/fanChinesePropTick.s\"");
__asm__(".include \"asm/fn/mallfan1PropTick.s\"");
__asm__(".include \"asm/fn/mallfan2PropTick.s\"");
__asm__(".include \"asm/fn/calculateClockTime.s\"");
__asm__(".include \"asm/fn/clockPropTick.s\"");
__asm__(".include \"asm/fn/mallclockPropTick.s\"");
__asm__(".include \"asm/fn/getSwingDirectionMultiplier.s\"");
__asm__(".include \"asm/fn/pubsignDamage.s\"");
__asm__(".include \"asm/fn/boatsignDamage.s\"");
__asm__(".include \"asm/fn/gongDamage.s\"");
__asm__(".include \"asm/fn/bannerDamage.s\"");
__asm__(".include \"asm/fn/lanternDamage.s\"");
__asm__(".include \"asm/fn/chandelierDamage.s\"");
__asm__(".include \"asm/fn/pubsignPropTick.s\"");
__asm__(".include \"asm/fn/boatsignPropTick.s\"");
__asm__(".include \"asm/fn/gongPropTick.s\"");
__asm__(".include \"asm/fn/bannerPropTick.s\"");
__asm__(".include \"asm/fn/lanternPropTick.s\"");
__asm__(".include \"asm/fn/chandelierPropTick.s\"");
__asm__(".include \"asm/fn/swingProp.s\"");
__asm__(".include \"asm/fn/polePropTick.s\"");
__asm__(".include \"asm/fn/electricityPropTick.s\"");
__asm__(".include \"asm/fn/outerwheelsPropTick.s\"");
__asm__(".include \"asm/fn/innerwheelsPropTick.s\"");
__asm__(".include \"asm/fn/spaceship1PropTick.s\"");
__asm__(".include \"asm/fn/spaceship2PropTick.s\"");
__asm__(".include \"asm/fn/spaceship3PropTick.s\"");
__asm__(".include \"asm/fn/bigshipPropTick.s\"");
__asm__(".include \"asm/fn/greenthingPropTick.s\"");
__asm__(".include \"asm/fn/waterfallPropTick.s\"");
__asm__(".include \"asm/fn/hologramPropTick.s\"");
__asm__(".include \"asm/fn/laserPropTick.s\"");
__asm__(".include \"asm/fn/liftPropTick.s\"");
__asm__(".include \"asm/fn/planetspawnPropTick.s\"");

void planetspawn2PropTick(void) {
}

__asm__(".include \"asm/fn/rotatespawnPropTick.s\"");
__asm__(".include \"asm/fn/blastspawnPropTick.s\"");
__asm__(".include \"asm/fn/ringspawnPropTick.s\"");
__asm__(".include \"asm/fn/splitterdomePropTick.s\"");
__asm__(".include \"asm/fn/tombtorchPropTick.s\"");
__asm__(".include \"asm/fn/specialPropTick.s\"");

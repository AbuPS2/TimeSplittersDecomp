/* TimeSplitters (USA) v2.00, timer/timers.c. */
unsigned char timers[0x708] __attribute__((section(".data"))) = {0};
static int numtimers __attribute__((section(".sdata"))) = 0;

void timerRestart(void)
{
	numtimers = 0;
}

void timerReset(void)
{
	timerRestart();
}

__asm__(".include \"asm/fn/timerNew.s\"");
__asm__(".include \"asm/fn/timerTick.s\"");

void timerEnd(void)
{
}

typedef struct {
    unsigned char pad[24];
} Timer;

void timerRelease(int idx) {
    if (idx != numtimers - 1) {
        ((Timer *)timers)[idx] = ((Timer *)timers)[numtimers - 1];
    }
    numtimers--;
}

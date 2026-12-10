/* TimeSplitters (USA) v2.00, util/profile.c. */
typedef struct {
	int active;
	int timing;
	float time;
	int unk0c;
	int unk10;
	const char *name;
	unsigned int col;
} Profile;

extern float timeGet(void);

Profile profdata[20] __attribute__((section(".data"))) = {{0}};
int profilenumtiming __attribute__((section(".sdata"))) = 0;

void profileMake(void)
{
}

void profileRestart(void)
{
	int i;
	for (i = 0; i < 20; i++) {
		profdata[i].active = 0;
		profdata[i].name = 0;
	}
}

void profileReset(void)
{
	profileRestart();
}

void profileTick(void)
{
	Profile *entry = profdata;
	do {
		if (entry->active) {
			entry->time = 0.0f;
		}
		entry++;
	} while ((int)entry < (int)(profdata + 20));
}

static const float lit4_sim __attribute__((section(".lit4"))) = 0.1f;
__asm__(".include \"asm/fn/profileSimpleTimeBar.s\"");

void profileGfx(void)
{
}

void profileEnd(void)
{
}

void profileStartTiming(void)
{
}

void profileStopTiming(void)
{
}

float profileTimeGet(void)
{
	return timeGet();
}

void profileStart(int n, const char *name, unsigned int col)
{
	profdata[n].active = 1;
	profdata[n].timing = 0;
	profdata[n].time = 0.0f;
	profdata[n].name = name;
	profdata[n].col = col;
}

void profileFinish(int n)
{
	profdata[n].active = 0;
}

void profileTimeStart(int n)
{
	if (!profilenumtiming) {
		profileStartTiming();
	}
	profilenumtiming++;
	if (!profdata[n].active) {
		profileStart(n, "untitled", 0xff00007f);
	}
	profdata[n].timing = 1;
	profdata[n].time -= profileTimeGet();
}

__asm__(".include \"asm/fn/profileTimeEnd.s\"");

static const float lit4_bar __attribute__((section(".lit4"))) = 0.1f;
__asm__(".include \"asm/fn/profileTimeBar.s\"");

__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .rodata,\"a\",@progbits\n\t.p2align 3\n\t.popsection");

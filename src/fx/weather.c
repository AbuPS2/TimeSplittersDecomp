/* TimeSplitters (USA) v2.00, fx/weather.c. */
typedef struct {
	int unk00;
	void *def;
	float unk08;
	int unk0c;
	float unk10;
	float unk14;
	int unk18;
	float unk1c;
	float unk20;
	int unk24;
	float unk28;
	float unk2c;
	float xscale;
	float yscale;
	float zscale;
	float time;
} Weather;

extern void *memset(void *s, int c, unsigned int n);

float defaultweather[15] __attribute__((section(".data"))) = {
	0.0f, 0.0f, 0.0f, 0.0f,
	0.3f, 0.3f, 0.3f, 0.3f,
	1.0f, 50.0f, 50.0f, 50.0f,
	0.7f, 0.7f, 0.2f
};

Weather weather __attribute__((section(".data"))) = {0};

void weatherPreload(void)
{
}

void weatherRestart(void)
{
	memset(&weather, 0, sizeof(weather));
}

void weatherReset(void)
{
	weatherRestart();
}

void weatherSet(void)
{
	weather.def = defaultweather;
	weather.time = 0.0f;
	weather.unk0c = 0;
	weather.unk18 = 0;
	weather.unk24 = 0;
	weather.xscale = 9.0f;
	weather.yscale = 9.0f;
	weather.zscale = 9.0f;
}

float weatherCalcPositionalTime(float *pos)
{
	return pos[0] / weather.xscale + pos[1] / weather.yscale + pos[2] / weather.zscale;
}

static const double rodata_pi __attribute__((section(".rodata"))) = 3.141592653589793;
static const double rodata_0025 __attribute__((section(".rodata"))) = (double)0.025f;
static const double rodata_rad __attribute__((section(".rodata"))) = (double)325.94931f;
static const double rodata_04 __attribute__((section(".rodata"))) = (double)0.4f;
static const double rodata_03 __attribute__((section(".rodata"))) = (double)0.3f;
static const double rodata_035 __attribute__((section(".rodata"))) = (double)0.35f;
static const float lit4_06 __attribute__((section(".lit4"))) = 0.6f;
static const float lit4_tick __attribute__((section(".lit4"))) = 1.0f / 60.0f;

void weatherCalcWindAtTime(float *out, float time);
__asm__(".include \"asm/fn/weatherCalcWindAtTime.s\"");

void weatherGetWindAtPosition(float *pos, int unused, float *out)
{
	weatherCalcWindAtTime(out, weather.time + weatherCalcPositionalTime(pos));
}

float weatherCalcWindStrengthInDir(float *pos, int unused, float *dir)
{
	float wind[3];
	weatherCalcWindAtTime(wind, weather.time + weatherCalcPositionalTime(pos));
	return wind[0] * dir[0] + wind[1] * dir[1] + wind[2] * dir[2];
}

__asm__(".include \"asm/fn/weatherTick.s\"");

void weatherGfx(void)
{
}

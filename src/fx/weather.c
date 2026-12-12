/* TimeSplitters (USA) v2.00, fx/weather.c. */
#ifdef VERSION_US_1_1
typedef struct {
	int unk00;
	void *def;
	float unk08;
	float unk0c;
	float unk10;
	float unk14;
	float cur[3];
	float unk24;
	float unk28;
	float unk2c;
	float unk30;
} Weather;
#else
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
#endif

extern void *memset(void *s, int c, unsigned int n);
extern int newrnd(void);
extern float updateframesf;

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

#ifdef VERSION_US_1_1
void weatherSet(void)
{
	weather.def = defaultweather;
	weather.unk0c = 0;
	weather.cur[0] = 0.0f;
	weather.unk24 = 0;
	weather.unk30 = 0.5f;
}

void weatherGetWindAtPosition(float *pos, int unused, float *out)
{
	out[0] = weather.cur[0];
	out[1] = weather.cur[1];
	out[2] = weather.cur[2];
}

float weatherCalcWindStrengthInDir(float *pos, int unused, float *dir)
{
	return weather.cur[2];
}

void weatherTick(void)
{
	float diff[3];
	float t;
	if (weather.unk30 >= 0.5f) {
		weather.unk0c = weather.unk24;
		weather.unk10 = weather.unk28;
		weather.unk14 = weather.unk2c;
		weather.unk30 = 0.0f;
		weather.unk24 = (((float)(unsigned int)newrnd() * 2.3283064e-10f) - 0.5f) * 2.0f * 0.3f;
		weather.unk28 = 0.0f;
		weather.unk2c = (((float)(unsigned int)newrnd() * 2.3283064e-10f) - 0.5f) * 2.0f * 0.3f;
	}
	t = weather.unk30 * 2.0f;
	diff[0] = weather.unk24 - weather.unk0c;
	diff[1] = weather.unk28 - weather.unk10;
	diff[2] = weather.unk2c - weather.unk14;
	weather.cur[0] = weather.unk0c + t * diff[0];
	weather.cur[1] = weather.unk10 + t * diff[1];
	weather.cur[2] = weather.unk14 + t * diff[2];
	weather.unk30 += updateframesf / 60.0f;
}
#else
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

#ifdef VERSION_US_2_0
static const double rodata_pi __attribute__((section(".rodata"))) = 3.141592653589793;
static const double rodata_0025 __attribute__((section(".rodata"))) = (double)0.025f;
static const double rodata_rad __attribute__((section(".rodata"))) = (double)325.94931f;
static const double rodata_04 __attribute__((section(".rodata"))) = (double)0.4f;
static const double rodata_03 __attribute__((section(".rodata"))) = (double)0.3f;
static const double rodata_035 __attribute__((section(".rodata"))) = (double)0.35f;
#endif
static const float lit4_06 __attribute__((section(".lit4"))) = 0.6f;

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

void weatherTick(void)
{
#ifdef VERSION_EU
	weather.time += updateframesf * (1.0f / 50.0f);
#else
	weather.time += updateframesf * (1.0f / 60.0f);
#endif
	weatherCalcWindAtTime(&weather.xscale, weather.time);
	weather.xscale *= 14.0f;
	weather.zscale *= 14.0f;
	if (weather.xscale >= 0.0f) {
		weather.xscale = weather.xscale < 9.0f ? 9.0f : weather.xscale;
	} else {
		weather.xscale = weather.xscale > -9.0f ? -9.0f : weather.xscale;
	}
	weather.yscale = weather.yscale < 9.0f ? 9.0f : weather.yscale;
	if (weather.xscale >= 0.0f) {
		weather.zscale = weather.zscale < 9.0f ? 9.0f : weather.zscale;
	} else {
		weather.zscale = weather.zscale > -9.0f ? -9.0f : weather.zscale;
	}
}
#endif

void weatherGfx(void)
{
}

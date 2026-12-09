/* TimeSplitters (USA) v2.00, window/window.c. */
typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
	int sx0, sx1, sxc, sw, shw;
	int sy0, sy1, syc, sh, shh;
	float xscale, yscale;
	int xwide, ywide;
} Window;

Window window __attribute__((section(".data"))) = {0};
Window windowsave __attribute__((section(".bss")));

void windowMake(void)
{
	window.sx0 = 0;
	window.sx1 = 639;
	window.sxc = 320;
	window.sw = 640;
	window.shw = 320;
	window.sy0 = 0;
	window.sy1 = 223;
	window.syc = 112;
	window.sh = 224;
	window.shh = 112;
}

void windowRestart(void)
{
	window.x0 = window.sx0;
	window.x1 = window.sx1;
	window.xc = window.sxc;
	window.w = window.sw;
	window.hw = window.shw;
	window.xscale = (float)window.sw / (float)window.sw;
	window.xwide = 0;
	window.y0 = window.sy0;
	window.y1 = window.sy1;
	window.yc = window.syc;
	window.h = window.sh;
	window.hh = window.shh;
	window.yscale = (float)window.sh / (float)window.sh;
	window.ywide = 0;
}

void windowReset(void)
{
	windowRestart();
}

void windowEnd(void)
{
}

__asm__(".include \"asm/fn/windowSet.s\"");

void windowSave(void)
{
	windowsave = window;
}

void windowSwitch(void)
{
	Window tmp = window;
	window = windowsave;
	windowsave = tmp;
}

void windowTick(void)
{
}

static const float windowGfxLit __attribute__((section(".lit4"))) = -32767.0f;
__asm__(".include \"asm/fn/windowGfx.s\"");

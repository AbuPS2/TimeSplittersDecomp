typedef struct {
	int unk00[16];
	void *prop;
	int unk44[7];
} Cartridge;

typedef struct {
	Cartridge items[10];
	int next;
	int num;
	int pad[2];
} CartridgeGroup;

extern void *memset(void *s, int c, unsigned int n);
extern void propDelete(void *prop);

CartridgeGroup cartridge_groups[1] __attribute__((section(".data"))) = {{0}};

const int cartridge_table[4] __attribute__((section(".rodata"))) = {0xda, 0xdb, 0xdc, 0xdd};
static const double rodata_001 __attribute__((section(".rodata.p1"))) = 0.01;
static const double rodata_pad __attribute__((section(".rodata.p1"))) = 0.0;
#ifdef VERSION_EU
static const float lit4_vals[7] __attribute__((section(".lit4"))) = {
	3.14159274f, 0.03f, 3.14159274f, 1.2f, 0.97f, 3.14159274f, 0.0039200001f
};
#else
static const float lit4_vals[6] __attribute__((section(".lit4"))) = {
	3.14159274f, 0.03f, 3.14159274f, 0.97f, 3.14159274f, 0.00272222236f
};
#endif

void cartridgesRestart(void)
{
	memset(cartridge_groups, 0, sizeof(CartridgeGroup));
}

void cartridgesReset(void)
{
	cartridgesRestart();
}

void cartridgesEnd(void)
{
	int i, j;
	for (i = 0; i < 1; i++) {
		for (j = 0; j < 10; j++) {
			Cartridge *c = &cartridge_groups[i].items[j];
			if (c->prop) {
				propDelete(c->prop);
				c->prop = 0;
			}
		}
	}
}

__asm__(".include \"asm/fn/addCartridge.s\"");
__asm__(".include \"asm/fn/cartridgesTick.s\"");

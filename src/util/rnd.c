/* TimeSplitters (USA) v2.00, util/rnd.c. */
unsigned long long newrndseedval __attribute__((section(".sdata"))) = 0x21454a53ULL;
int rndcount __attribute__((section(".sdata"))) = 0;

extern unsigned int newrnd2(void);

__asm__(".include \"asm/fn/newrnd2.s\"");

unsigned int newrnd(void)
{
	unsigned int n = rndcount + 1;
	rndcount = n;
	return newrnd2();
}

void newrndseed(unsigned int seed)
{
	rndcount = 0;
	newrndseedval = (unsigned long long)seed + 1;
}

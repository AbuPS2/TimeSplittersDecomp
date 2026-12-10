/* TimeSplitters (USA) v2.00, mem/mem.c. */
int mem_eternal_at __attribute__((section(".sdata"))) = 0;
int mem_eternal_end __attribute__((section(".sdata"))) = 0;
int mem_eternal_free __attribute__((section(".sdata"))) = 0;
int mem_level_at __attribute__((section(".sdata"))) = 0;
int mem_level_end __attribute__((section(".sdata"))) = 0;
int mem_level_free __attribute__((section(".sdata"))) = 0;
int mem_local_at __attribute__((section(".sdata"))) = 0;
int mem_allow_eter __attribute__((section(".sdata"))) = 1;
unsigned char *memBuffer __attribute__((section(".sdata"))) = 0;
int memBufferSize __attribute__((section(".sdata"))) = 0;

extern int restart;

void memMark(unsigned char *from, unsigned char *to)
{
	while (from < to) {
#ifdef VERSION_US110
		from[0] = 0;
		from[1] = 0;
		from[2] = 0;
		from[3] = 0;
		from[4] = 0;
		from[5] = 0;
		from[6] = 0;
		from[7] = 0;
#else
		from[0] = 'm';
		from[1] = 'e';
		from[2] = 'm';
		from[3] = '_';
		from[4] = 'm';
		from[5] = 'a';
		from[6] = 'r';
		from[7] = 'k';
#endif
		from += 8;
	}
}

__asm__(".include \"asm/fn/memCheck.s\"");
__asm__(".include \"asm/fn/memMake.s\"");

void memRestart(void)
{
}

__asm__(".include \"asm/fn/memReset.s\"");

void memEnd(void)
{
	if (!restart) {
		mem_level_at = 0;
		mem_level_end = 0;
		mem_level_free = 0;
		mem_local_at = 0;
	}
}

__asm__(".include \"asm/fn/memAlloc.s\"");
__asm__(".include \"asm/fn/memAllocAlign64.s\"");
__asm__(".include \"asm/fn/memFree.s\"");

void memLocalFree(void)
{
	int freed = mem_level_end - mem_local_at;
	mem_local_at = mem_level_end;
	mem_level_free += freed;
}

int memGetFreeLevel(void)
{
	return mem_level_end - mem_level_at;
}

int memGetFreeEter(void)
{
	return mem_eternal_end - mem_eternal_at;
}

void memPrintFree(void)
{
}

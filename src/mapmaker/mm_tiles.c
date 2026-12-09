/* TimeSplitters (USA) v2.00, mapmaker/mm_tiles.c. */
typedef struct {
	int w, h, d;
	unsigned char *rows[4];
	int numdoors;
	unsigned char doors[80];
	void *rot;
} Tile;

extern void *memAlloc(int size, int eter);
extern void *memset(void *s, int c, unsigned int n);

Tile *tiles[21] __attribute__((section(".data"))) = {0};
int numtiles __attribute__((section(".sdata"))) = 0;
unsigned char *tilemem __attribute__((section(".sbss")));
int tilemem_pos __attribute__((section(".sbss")));

void mmResetTiles(void)
{
	tilemem = memAlloc(9744, 1);
	memset(tilemem, 0, 9744);
	tilemem_pos = 0;
}

void mmClearTiles(void)
{
	memset(tiles, 0, 84);
	numtiles = 0;
}

__asm__(".include \"asm/fn/mmAllocTile.s\"");
__asm__(".include \"asm/fn/mmMakeTileRotations.s\"");
__asm__(".include \"asm/fn/mmLoadTiles.s\"");
__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");

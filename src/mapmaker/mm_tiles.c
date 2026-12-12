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

Tile *mmAllocTile(int w, int h, int d)
{
	int size = (w * h * d + 119) & 0xfffffffc;
	Tile *t = (Tile *)(tilemem + tilemem_pos);
	int i;
	t->rows[0] = (unsigned char *)t + 116;
	for (i = 1; i < d; i++) {
		t->rows[i] = t->rows[i - 1] + w * h;
	}
	tilemem_pos += size;
	return t;
}

__asm__(".include \"asm/fn/mmMakeTileRotations.s\"");
__asm__(".include \"asm/fn/mmLoadTiles.s\"");
__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");

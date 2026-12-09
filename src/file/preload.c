/* TimeSplitters (USA) v2.00, file/preload.c. */
typedef struct Preload {
	int type;
	struct Preload *next;
	int sector;
	void *name;
	void *arg;
	int loaded;
} Preload;

typedef struct PreloadPass2 {
	int texnum;
	int arg1;
	int arg2;
	struct PreloadPass2 *next;
} PreloadPass2;

extern int fileGetSector(void *name);
extern int strcmp(const char *s1, const char *s2);
extern void emLoadTextureNum(int num, int arg1, int loaded);

int numpreload __attribute__((section(".sdata"))) = 0;
int numpreloadpass2 __attribute__((section(".sbss")));
Preload *preloadhead __attribute__((section(".sbss")));
PreloadPass2 *preloadpass2head __attribute__((section(".sbss")));
Preload preload[500] __attribute__((section(".bss")));
PreloadPass2 preloadpass2[1000] __attribute__((section(".bss")));

Preload *preloadGetFile(void *name);
Preload *preloadGetOb(void *name);
Preload *preloadGetTexName(void *name);
Preload *preloadGetTexNum(int num);

void preloadReset(void)
{
	int i;
	for (i = 0; i < 500; i++) {
		preload[i].type = 0;
		preload[i].name = 0;
		preload[i].arg = 0;
		preload[i].loaded = 0;
	}
	numpreload = 0;
	numpreloadpass2 = 0;
	preloadhead = 0;
	preloadpass2head = 0;
}

__asm__(".include \"asm/fn/preloadInsert.s\"");

void preloadAddFile(void *name, void *arg)
{
	Preload *p;
	if (preloadGetFile(name)) {
		return;
	}
	p = &preload[numpreload++];
	p->name = name;
	p->arg = arg;
	p->type = 0;
	p->next = 0;
	preloadInsert(p);
}

void preloadAddOb(void *name, void *arg)
{
	Preload *p;
	if (preloadGetOb(name)) {
		return;
	}
	p = &preload[numpreload++];
	p->type = 1;
	p->sector = fileGetSector(name);
	p->name = name;
	p->arg = arg;
	p->next = 0;
	preloadInsert(p);
}

void preloadAddTexName(void *name, void *arg)
{
	Preload *p;
	if (preloadGetTexName(name)) {
		return;
	}
	p = &preload[numpreload++];
	p->type = 2;
	p->sector = fileGetSector(name);
	p->name = name;
	p->arg = arg;
	p->next = 0;
	preloadInsert(p);
}

void preloadAddTexNum(int num, void *arg)
{
	Preload *p;
	if (preloadGetTexNum(num)) {
		return;
	}
	p = &preload[numpreload++];
	p->name = (void *)num;
	p->arg = arg;
	p->type = 3;
	p->sector = 0;
	p->next = 0;
	preloadInsert(p);
}

Preload *preloadGetFile(void *name)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 0 && strcmp((const char *)p->name, (const char *)name) == 0) {
			return p;
		}
	}
	return 0;
}

Preload *preloadGetOb(void *name)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 1 && strcmp((const char *)p->name, (const char *)name) == 0) {
			return p;
		}
	}
	return 0;
}

Preload *preloadGetTexName(void *name)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 2 && strcmp((const char *)p->name, (const char *)name) == 0) {
			return p;
		}
	}
	return 0;
}

Preload *preloadGetTexNum(int num)
{
	int i;
	for (i = 0; i < numpreload; i++) {
		Preload *p = &preload[i];
		if (p->type == 3 && (int)p->name == num) {
			return p;
		}
	}
	return 0;
}

__asm__(".include \"asm/fn/preloadExec.s\"");

__asm__(".include \"asm/fn/preloadPass2Insert.s\"");

void preloadPass2AddTexNum(int texnum, int arg1, int arg2)
{
	int n = numpreloadpass2;
	PreloadPass2 *p = &preloadpass2[n];
	numpreloadpass2 = n + 1;
	p->texnum = texnum;
	p->arg1 = arg1;
	p->arg2 = arg2;
	p->next = 0;
	preloadPass2Insert(p);
}

void preloadPass2Exec(void)
{
	PreloadPass2 *p = preloadpass2head;
	while (p) {
		emLoadTextureNum(p->texnum, p->arg1, p->arg2);
		p = p->next;
	}
}

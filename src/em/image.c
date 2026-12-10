/* TimeSplitters (USA) v2.00, em/image.c. */
typedef struct {
	unsigned short magic;
	unsigned short type;
	unsigned short dim;
	unsigned short xsize;
	unsigned short ysize;
	unsigned short zsize;
	unsigned char *rle_buf;
	int pad[5];
	unsigned int *rowstart;
	unsigned int *rowsize;
} RGBHeader;

typedef struct {
	unsigned short w;
	unsigned short h;
	int pow2w;
	int unk08;
	int unk0c;
	int unk10;
	void *data;
	int unk18;
	void *palette;
	int unk20;
	unsigned char flags;
	unsigned char mipmaps;
} Image;

extern int PowerOf2(int x);
extern int fileSize(const char *filename);
extern void fileLoadTo(const char *filename, void *buf, int size);
extern void bcopy(const void *src, void *dst, int len);
extern void exit(int status);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *s, int c, unsigned int n);
extern void *memAlloc(unsigned int size, int align);
extern void memFree(void *ptr);
extern int sscanf(const char *str, const char *fmt, ...);

extern unsigned char scratchbuffer[];
static unsigned char *bigbuffer = 0;
static unsigned char *downloadbuffer = 0;
static unsigned char palettebuffer[1024];

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/MakeCSM1Palette.s\"\n"
	"\t.popsection\n"
);

unsigned char *FindRawData(unsigned char *p) {
    int n = 0;
    if (p < bigbuffer + 32) {
        do {
            if (*p == '\n') {
                n++;
            }
            p++;
        } while (n < 3 && p < bigbuffer + 32);
    }
    return p;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/OpenXPM.s\"\n"
	"\t.popsection\n"
);

void RGBGetRow(RGBHeader *hdr, unsigned char *dst, int y, int z) {
	if ((hdr->type & 0xff00) == 256) {
		int idx = y + z * hdr->ysize;
		unsigned char *src;
		unsigned char *optr;
		memcpy(hdr->rle_buf, bigbuffer + hdr->rowstart[idx], hdr->rowsize[idx]);
		src = hdr->rle_buf;
		optr = dst;
		while (1) {
			unsigned char pixel = *src++;
			int count = pixel & 0x7f;
			if (!count) {
				return;
			}
			if (pixel & 0x80) {
				while (count--) {
					*optr++ = *src++;
				}
			} else {
				pixel = *src++;
				while (count--) {
					*optr++ = pixel;
				}
			}
		}
	} else {
		memcpy(dst, &bigbuffer[z * hdr->xsize * hdr->ysize + y * hdr->xsize + 512], hdr->xsize);
	}
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/OpenRGB.s\"\n"
	"\t.popsection\n"
);

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.asciz \"\\n%hu\\n%hu\\n%d\"\n"
	"\t.p2align 3\n"
	"\t.asciz \"Q8\\n%hu %hu\\n%d %c %d\"\n"
	"\t.p2align 3\n"
	"\t.asciz \"M6\\n%hd %hd\\n%d %c\"\n"
	"\t.p2align 3\n"
	"\t.asciz \"M8\\n%hd %hd\\n%d %c %d %c\"\n"
	"\t.p2align 3\n"
	"\t.quad 0\n"
	"\t.word OpenXPM + 0x58, OpenXPM + 0x13c, OpenXPM + 0x58, OpenXPM + 0x88\n"
	"\t.word OpenXPM + 0xc0, OpenXPM + 0xf4, 0, 0\n"
	"\t.popsection\n"
);

extern void OpenXPM(char *filename, Image *img, int fmt);
extern void OpenRGB(char *filename, Image *img);

int GetFormat(unsigned short *hdr) {
	if (*hdr == 474 || *hdr == 0xda01) {
		return 1;
	}
	switch (*hdr) {
		case 13904:
			return 2;
		case 14416:
			return 3;
		case 13905:
			return 4;
		case 14417:
			return 5;
		case 13901:
			return 6;
		case 14413:
			return 7;
		default:
			return 0;
	}
}

int ImageGetDetails(char *filename) {
	bigbuffer = scratchbuffer;
	downloadbuffer = scratchbuffer + 0x10480;
	fileLoadTo(filename, bigbuffer, fileSize(filename));
	return GetFormat((unsigned short *)bigbuffer);
}

void ImageLoad(char *filename, Image *img) {
	int fmt = ImageGetDetails(filename);
	*(int *)img = 0;
	img->mipmaps = 1;
	switch (fmt) {
		case 1:
			OpenRGB(filename, img);
			break;
		case 2:
		case 4:
		case 5:
		case 6:
		case 7:
			OpenXPM(filename, img, fmt);
			break;
		case 0:
		case 3:
		default:
			exit(1);
			break;
	}
}

int ImageGetDetailsFromMem(void *data) {
	bigbuffer = scratchbuffer;
	downloadbuffer = scratchbuffer + 0x10480;
	bcopy(data, bigbuffer, 0x10480);
	return GetFormat((unsigned short *)bigbuffer);
}

void ImageLoadFromMem(void *data, Image *img) {
	int fmt = ImageGetDetailsFromMem(data);
	*(int *)img = 0;
	img->mipmaps = 1;
	switch (fmt) {
		case 1:
			OpenRGB("mem", img);
			break;
		case 2:
		case 4:
		case 5:
		case 6:
		case 7:
			OpenXPM("mem", img, fmt);
			break;
		case 0:
		case 3:
		default:
			exit(1);
			break;
	}
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);

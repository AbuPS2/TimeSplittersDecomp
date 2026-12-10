/* TimeSplitters (USA) v2.00, cam/cam.c. */
extern int cammode;

float pm[8][16] = { { 0 } };
float mvm[8][16] = { { 0 } };
float mvpm[8][16] = { { 0 } };
float imvm[8][16] = { { 0 } };
int flexcam[6] = { 0 };

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.align 0\n"
#ifndef VERSION_US_2_0
	"\t.word 0x00000000, 0x3f800000, 0x00000000, 0x00000000\n"
#endif
	"\t.word (camTick + 0xbf0), (camTick + 0xa30), (camTick + 0xa48), (camTick + 0xc30)\n"
	"\t.word (camTick + 0x1d4), (camTick + 0x254), (camTick + 0x8b8), (camTick + 0xba8)\n"
	"\t.word (camTick + 0xb78), (camTick + 0x684), 0x00000000, 0x40768000\n"
	"\t.word 0x00000000, 0x40768000, 0x00000000, 0x40768000\n"
	"\t.word 0x00000000, 0x40768000, 0x00000000, 0x40768000\n"
	"\t.word 0x00000000, 0x40768000, 0x66666666, 0x3fe66666\n"
#ifdef VERSION_US_1_1
	"\t.asciz \"Hero (Health - 10)\"\n"
	"\t.p2align 3\n"
#endif
	"\t.popsection\n"
	".pushsection .lit4,\"aw\",@progbits\n"
	"\t.align 0\n"
#ifdef VERSION_EU
	"\t.word 0x3f088888, 0x40490fdb, 0x40490fdb, 0x3eb851ec\n"
#else
	"\t.word 0x3eeeeeef, 0x40490fdb, 0x40490fdb, 0x3e99999a\n"
#endif
	"\t.word 0x40490fdb\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl cammode\n"
	"cammode:\n"
	"\t.word 0x00000000\n"
	"\t.globl mnum\n"
	"mnum:\n"
	"\t.word 0x00000000\n"
	"\t.globl near.105\n"
	"near.105:\n"
	"\t.word 0x3e19999a\n"
	"\t.globl far.106\n"
	"far.106:\n"
	"\t.word 0x447a0000\n"
	"\t.globl viewprop_mode\n"
	"viewprop_mode:\n"
#ifdef VERSION_US_2_0
	"\t.word 0x00000000, 0xff7fffff, 0x00000000, 0x25207325\n"
	"\t.word 0x00000073\n"
#else
	"\t.word 0x00000000\n"
#endif
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl viewprop_dirx\n"
	"viewprop_dirx:\n"
	"\t.space 4\n"
	"\t.globl viewprop_diry\n"
	"viewprop_diry:\n"
	"\t.space 4\n"
	"\t.globl viewprop_dist\n"
	"viewprop_dist:\n"
	"\t.space 4\n"
	"\t.globl viewprop_side\n"
	"viewprop_side:\n"
	"\t.space 4\n"
	"\t.globl viewprop_height\n"
	"viewprop_height:\n"
#ifdef VERSION_US_1_1
	"\t.space 8\n"
#else
	"\t.space 4\n"
#endif
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl lastcampos.107\n"
	"lastcampos.107:\n"
	"\t.space 16\n"
	"\t.globl lastproppos.108\n"
	"lastproppos.108:\n"
	"\t.space 16\n"
	"\t.popsection\n"
);

void camRestart(void) {
	cammode = 0;
}

void camReset(void) {
	camRestart();
}

void camEnd(void) {
}

void camSetMode(int mode) {
	cammode = mode;
}

int camGetMode(void) {
	return cammode;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/camTick.s\"\n"
	"\t.popsection\n"
);

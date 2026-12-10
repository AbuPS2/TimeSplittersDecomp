/* TimeSplitters (USA) v2.00, util/matrix.c. */
extern void sceVu0UnitMatrix(float m[4][4]);
extern void sceVu0CopyMatrix(float dst[4][4], float src[4][4]);
extern float sinf(float x);
extern float cosf(float x);
extern void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz);

void matrixRotX(float m[4][4], float ang)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ang);
	c = cosf(ang);
	m[1][2] = s;
	m[1][1] = c;
	m[2][2] = c;
	m[2][1] = -s;
}

void matrixRotY(float m[4][4], float ang)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ang);
	c = cosf(ang);
	m[2][0] = s;
	m[2][2] = c;
	m[0][0] = c;
	m[0][2] = -s;
}

void matrixRotZ(float m[4][4], float ang)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ang);
	c = cosf(ang);
	m[0][1] = s;
	m[0][0] = c;
	m[1][1] = c;
	m[1][0] = -s;
}

__asm__(".include \"asm/fn/matrixRotZXY.s\"");
__asm__(".include \"asm/fn/matrixTransRotY.s\"");
__asm__(".include \"asm/fn/matrixTransRotZXY.s\"");

void matrixTrans(float m[4][4], float x, float y, float z)
{
	sceVu0UnitMatrix(m);
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
}

void matrixSetTrans(float m[4][4], float x, float y, float z)
{
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
}

void matrixScale(float m[4][4], float s)
{
	sceVu0UnitMatrix(m);
	m[0][0] = s;
	m[1][1] = s;
	m[2][2] = s;
}

void matrixDoScaleX(float m[4][4], float s)
{
	m[0][0] *= s;
	m[1][0] *= s;
	m[2][0] *= s;
	m[3][0] *= s;
}

void matrixScaleSet(float m[4][4], float sx, float sy, float sz)
{
	sceVu0UnitMatrix(m);
	m[0][0] = sx;
	m[1][1] = sy;
	m[2][2] = sz;
}

__asm__(".include \"asm/fn/matrixLook.s\"");
void matrixLookAt(float m[4][4], float eye[3], float target[3], float up[3])
{
	matrixLook(m, eye[0], eye[1], eye[2],
		target[0] - eye[0], target[1] - eye[1], target[2] - eye[2],
		up[0], up[1], up[2]);
}
__asm__(".include \"asm/fn/matrixPerspective.s\"");
__asm__(".include \"asm/fn/matrixOrtho.s\"");

__asm__(".include \"asm/fn/matrixVecMul.s\"");
__asm__(".include \"asm/fn/matrixVecMulAligned.s\"");
void matrixVec3Mul4(float m[4][4], float v[3], float out[4])
{
	int i;
	float *m0 = &m[0][0];
	float *m1 = &m[1][0];
	float *m2 = &m[2][0];
	float *m3 = &m[3][0];
	for (i = 0; i < 4; i++) {
		out[i] = v[0] * m0[i] + v[1] * m1[i] + v[2] * m2[i] + m3[i];
	}
}
__asm__(".include \"asm/fn/matrixVec3Mul4Aligned.s\"");
__asm__(".include \"asm/fn/matrixVecRot.s\"");

__asm__(".include \"asm/fn/matrixVecRotAligned.s\"");

void matrixVecTrans(float m[4][4], float v[3])
{
	int i;
	for (i = 0; i < 3; i++) {
		v[i] += m[3][i];
	}
}

void matrixPrintf(float m[4][4])
{
	int i, j;
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++) {
		}
	}
}

__asm__(".include \"asm/fn/matrixToQuaternion.s\"");
__asm__(".include \"asm/fn/matrixToQuaternionNew.s\"");

void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t)
{
	float tmp[16];
	sceVu0CopyMatrix(out, m2);
}

__asm__(".include \"asm/fn/matrixroll.s\"");
__asm__(".include \"asm/fn/matrixLerp.s\"");
__asm__(".include \"asm/fn/matrix2Euler.s\"");

#ifndef VERSION_US
static const int matrix_rodata_pad[4] __attribute__((section(".rodata"))) = { 1, 2, 0, 0 };
#endif

__asm__(
	"\t.section .lit4\n"
	"\t.word 0x40490fdb\n"
);

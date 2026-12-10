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

void matrixRotZXY(float m[4][4], float rx, float ry, float rz)
{
	float sx = sinf(rx);
	float cx = cosf(rx);
	float sy = sinf(ry);
	float cy = cosf(ry);
	float sz = sinf(rz);
	float cz = cosf(rz);
	float sxsy = sx * sy;
	float sxcy = sx * cy;
	m[0][0] = cz * cy + sz * sxsy;
	m[0][1] = sz * cx;
	m[0][2] = cz * (-sy) + sz * sxcy;
	m[0][3] = 0.0f;
	m[1][0] = (-sz) * cy + cz * sxsy;
	m[1][1] = cz * cx;
	m[1][2] = sz * sy + cz * sxcy;
	m[1][3] = 0.0f;
	m[2][0] = cx * sy;
	m[2][1] = -sx;
	m[2][2] = cx * cy;
	m[2][3] = 0.0f;
	m[3][0] = 0.0f;
	m[3][1] = 0.0f;
	m[3][2] = 0.0f;
	m[3][3] = 1.0f;
}

void matrixTransRotY(float m[4][4], float tx, float ty, float tz, float ry)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ry);
	c = cosf(ry);
	m[3][2] = tz;
	m[3][0] = tx;
	m[3][1] = ty;
	m[2][0] = s;
	m[2][2] = c;
	m[0][2] = -s;
	m[0][0] = c;
}

void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz)
{
	float sx = sinf(rx);
	float cx = cosf(rx);
	float sy = sinf(ry);
	float cy = cosf(ry);
	float sz = sinf(rz);
	float cz = cosf(rz);
	float sxsy = sx * sy;
	float sxcy = sx * cy;
	m[0][0] = cz * cy + sz * sxsy;
	m[0][1] = sz * cx;
	m[0][2] = cz * (-sy) + sz * sxcy;
	m[0][3] = 0.0f;
	m[1][0] = (-sz) * cy + cz * sxsy;
	m[1][1] = cz * cx;
	m[1][2] = sz * sy + cz * sxcy;
	m[1][3] = 0.0f;
	m[2][0] = cx * sy;
	m[2][1] = -sx;
	m[2][2] = cx * cy;
	m[2][3] = 0.0f;
	m[3][0] = tx;
	m[3][1] = ty;
	m[3][2] = tz;
	m[3][3] = 1.0f;
}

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
void matrixPerspective(float m[4][4], float aspect, float fovy, float near, float far)
{
	float half = fovy * 0.5f;
	float df = far - near;
	float cot = cosf(half) / sinf(half);
	m[3][3] = 0.0f;
	m[2][3] = -1.0f;
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[0][3] = 0.0f;
	m[1][0] = 0.0f;
	m[1][1] = cot;
	m[1][2] = 0.0f;
	m[1][3] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[3][0] = 0.0f;
	m[3][1] = 0.0f;
	m[0][0] = cot / aspect;
	m[2][2] = -(near + far) / df;
	m[3][2] = -(near * far * 2.0f) / df;
}

void matrixOrtho(float m[4][4], float l, float b, float r, float t, float n, float f)
{
	m[0][0] = 2.0f / (r - l);
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[0][3] = 0.0f;
	m[1][0] = 0.0f;
	m[1][1] = 2.0f / (t - b);
	m[1][2] = 0.0f;
	m[1][3] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = 2.0f / (n - f);
	m[2][3] = 0.0f;
	m[3][0] = (r + l) / (l - r);
	m[3][1] = (t + b) / (b - t);
	m[3][2] = (f + n) / (n - f);
	m[3][3] = 1.0f;
}

void matrixVecMul(float m[4][4], float v[3])
{
	float tmp[3];
	float *m0 = &m[0][0];
	float *m1 = &m[1][0];
	float *m2 = &m[2][0];
	float *m3 = &m[3][0];
	int i;
	for (i = 0; i < 3; i++) {
		tmp[i] = v[0] * m0[i] + v[1] * m1[i] + v[2] * m2[i] + m3[i];
	}
	for (i = 0; i < 3; i++) {
		v[i] = tmp[i];
	}
}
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
void matrixVecRot(float m[4][4], float v[3])
{
	float tmp[3];
	float *m0 = &m[0][0];
	float *m1 = &m[1][0];
	float *m2 = &m[2][0];
	int i;
	for (i = 0; i < 3; i++) {
		tmp[i] = v[0] * m0[i] + v[1] * m1[i] + v[2] * m2[i];
	}
	for (i = 0; i < 3; i++) {
		v[i] = tmp[i];
	}
}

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
void matrixLerp(float m1[4][4], float m2[4][4], float out[4][4], float t)
{
	float s = 1.0f - t;
	out[0][0] = s * m1[0][0] + t * m2[0][0];
	out[1][0] = s * m1[1][0] + t * m2[1][0];
	out[2][0] = s * m1[2][0] + t * m2[2][0];
	out[3][0] = s * m1[3][0] + t * m2[3][0];
	out[0][1] = s * m1[0][1] + t * m2[0][1];
	out[1][1] = s * m1[1][1] + t * m2[1][1];
	out[2][1] = s * m1[2][1] + t * m2[2][1];
	out[3][1] = s * m1[3][1] + t * m2[3][1];
	out[0][2] = s * m1[0][2] + t * m2[0][2];
	out[1][2] = s * m1[1][2] + t * m2[1][2];
	out[2][2] = s * m1[2][2] + t * m2[2][2];
	out[3][2] = s * m1[3][2] + t * m2[3][2];
	out[0][3] = s * m1[0][3] + t * m2[0][3];
	out[1][3] = s * m1[1][3] + t * m2[1][3];
	out[2][3] = s * m1[2][3] + t * m2[2][3];
	out[3][3] = s * m1[3][3] + t * m2[3][3];
}
extern float asinf(float x);
extern double sqrt(double x);

void matrix2Euler(float m[4][4], float euler[3])
{
	float s = -m[1][3];
	euler[0] = asinf(s);
	if (s == 1.0f) {
		float c;
		float inv;
		s *= s;
		c = 1.0f - s;
		inv = 1.0 / sqrt((double)c);
		euler[1] = asinf(m[2][3] * inv);
		euler[2] = asinf(m[1][2] * inv);
	} else {
		euler[1] = asinf(-m[3][2]);
		euler[2] = 0.0f;
	}
}

#ifndef VERSION_US_2_0
static const int matrix_rodata_pad[4] __attribute__((section(".rodata"))) = { 1, 2, 0, 0 };
#endif

__asm__(
	"\t.section .lit4\n"
	"\t.word 0x40490fdb\n"
);

/* TimeSplitters (USA) v2.00, util/quaternion.c. */
extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

void rotx2fquat(float *q, float ang)
{
	float half = ang * 0.5f;
	q[0] = cosf(half);
	q[1] = sinf(half);
	q[2] = 0.0f;
	q[3] = 0.0f;
}

void roty2fquat(float *q, float ang)
{
	float half = ang * 0.5f;
	q[0] = cosf(half);
	q[1] = 0.0f;
	q[2] = sinf(half);
	q[3] = 0.0f;
}

void rotz2fquat(float *q, float ang)
{
	float half = ang * 0.5f;
	q[0] = cosf(half);
	q[1] = 0.0f;
	q[2] = 0.0f;
	q[3] = sinf(half);
}

void rot2fquat(float *angles, float *q)
{
	float sx, cx, sy, cy, sz, cz;
	float sxsy, cxsy, sxcy, cxcy;
	float hx = angles[0] * 0.5f;
	float hy = angles[1] * 0.5f;
	float hz = angles[2] * 0.5f;
	sx = sinf(hx);
	cx = cosf(hx);
	sy = sinf(hy);
	cy = cosf(hy);
	sz = sinf(hz);
	cz = cosf(hz);
	cxcy = cx * cy;
	cxsy = cx * sy;
	sxcy = sx * cy;
	sxsy = sx * sy;
	q[0] = cxcy * cz + sxsy * sz;
	q[1] = sxcy * cz - cxsy * sz;
	q[2] = cxsy * cz + sxcy * sz;
	q[3] = cxcy * sz - sxsy * cz;
}

void quaternionToMatrix(float m[4][4], float *q)
{
	float x = q[0], y = q[1], z = q[2], w = q[3];
	float s = 2.0f / (x * x + y * y + z * z + w * w);
	float xs = x * s, ys = y * s, zs = z * s;
	float wx = w * xs, wy = w * ys, wz = w * zs;
	float xx = x * xs, xy = x * ys, xz = x * zs;
	float yy = y * ys, yz = y * zs, zz = z * zs;
	m[0][0] = 1.0f - (yy + zz);
	m[0][1] = xy + wz;
	m[0][2] = xz - wy;
	m[1][0] = xy - wz;
	m[1][1] = 1.0f - (xx + zz);
	m[1][2] = yz + wx;
	m[2][0] = xz + wy;
	m[2][1] = yz - wx;
	m[2][2] = 1.0f - (xx + yy);
	m[0][3] = m[1][3] = m[2][3] = 0.0f;
	m[3][0] = m[3][1] = m[3][2] = 0.0f;
	m[3][3] = 1.0f;
}

static const float halfpi1 __attribute__((section(".lit4"))) = 1.57079637f;
static const float halfpi2 __attribute__((section(".lit4"))) = 1.57079637f;

__asm__(".include \"asm/fn/quaternionSlerp.s\"");
__asm__(".include \"asm/fn/quaternionSlerp2.s\"");

void quaternionLerp(float *q1, float *q2, float *out, float t)
{
	float s = 1.0f - t;
	out[0] = s * q1[0] + t * q2[0];
	out[1] = s * q1[1] + t * q2[1];
	out[2] = s * q1[2] + t * q2[2];
	out[3] = s * q1[3] + t * q2[3];
}

void quaternionMul(float *out, float *q1, float *q2)
{
	out[0] = q1[3] * q2[0] + q1[0] * q2[3] + q1[1] * q2[2] - q1[2] * q2[1];
	out[1] = q1[3] * q2[1] + q1[1] * q2[3] + q1[2] * q2[0] - q1[0] * q2[2];
	out[2] = q1[3] * q2[2] + q1[2] * q2[3] + q1[0] * q2[1] - q1[1] * q2[0];
	out[3] = q1[3] * q2[3] - q1[0] * q2[0] - q1[1] * q2[1] - q1[2] * q2[2];
}

void quaternionInvert(float *out, float *in)
{
	out[0] = -in[0];
	out[1] = -in[1];
	out[2] = -in[2];
	out[3] = in[3];
}

void quaternionNormalise(float *q)
{
	float inverseLength = 1.0f / sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
	q[0] *= inverseLength;
	q[1] *= inverseLength;
	q[2] *= inverseLength;
	q[3] *= inverseLength;
}
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");

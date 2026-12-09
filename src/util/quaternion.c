/* TimeSplitters (USA) v2.00, util/quaternion.c. */
extern float sinf(float x);
extern float cosf(float x);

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

__asm__(".include \"asm/fn/rot2fquat.s\"");
__asm__(".include \"asm/fn/quaternionToMatrix.s\"");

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

__asm__(".include \"asm/fn/quaternionNormalise.s\"");
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");

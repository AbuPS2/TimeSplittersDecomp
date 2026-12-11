/* TimeSplitters (USA) v2.00, hittest/hittest.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);

#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/hittest/hittest.c.0/rodata.s\"");
#endif
/* .lit4 (-1e-5f, 1e-5f) and .sdata (FLT_MAX) hold only the constants of hittestMoveCircleToPoint. */

float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm) {
    float ex = px - x1;
    float ey = py - y1;
    float cross = ey * dx - ex * dy;
    float s;
    float t;
    float inv;

    if (cross > r || -cross > r) {
        return 3.4028235e38f;
    }
    t = ex * dx + ey * dy;
    s = sqrtf((r + cross) * (r - cross));
    t -= s;
    if (t > -1e-5f && t < 0.0f) {
        t = 0.0f;
    }
    if (t < 0.0f) {
        if (norm) {
            norm[0] = -dx;
            norm[1] = -dy;
        }
        if (t * t + cross * cross < r * r - 1e-5f) {
            return 0.0f;
        }
        return 3.4028235e38f;
    }
    if (norm) {
        norm[0] = -(s * dx) + cross * dy;
        norm[1] = -(s * dy) + cross * -dx;
        inv = 1.0f / sqrtf(norm[0] * norm[0] + norm[1] * norm[1]);
        norm[0] *= inv;
        norm[1] *= inv;
    }
    return t;
}
__asm__(".include \"asm/fn/hittestMoveCircleToLine.s\"");

float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);

float hittestMoveCircleToCircle(float x, float y, float radius, float dx,
        float dy, float otherX, float otherY, float otherRadius, float *normal) {
    float inverseLength = 1.0f / sqrtf(dx * dx + dy * dy);
    float distance = hittestMoveCircleToPoint(x, y, radius + otherRadius,
            dx * inverseLength, dy * inverseLength, otherX, otherY, normal);

    if (distance >= 1.0f) {
        return 1.0f;
    }
    if (distance <= 0.0f) {
        return 0.0f;
    }
    return distance * inverseLength;
}

int hittestBoxBox(float *min1, float *max1, float *min2, float *max2) {
    if (min1[0] > max2[0] || max1[0] < min2[0] ||
        min1[1] > max2[1] || max1[1] < min2[1] ||
        min1[2] > max2[2] || max1[2] < min2[2]) {
        return 0;
    }
    return 1;
}

__asm__(".include \"asm/fn/hittestLineBox.s\"");
__asm__(".include \"asm/fn/hittestLineTri.s\"");
__asm__(".include \"asm/fn/hittestLinePoly.s\"");
__asm__(".include \"asm/fn/hittestLineCyl.s\"");
__asm__(".include \"asm/fn/HitTestLineCylinder.s\"");
int HitTestLineSphere(const float origin[3], const float direction[3], const float center[3],
        float radiusSquared, float intersection[3], float normal[3]) {
    float offset[3];
    float point[3];
    float projection;
    float distanceSquared;
    float discriminant;

    offset[0] = origin[0] - center[0];
    offset[1] = origin[1] - center[1];
    offset[2] = origin[2] - center[2];
    projection = offset[0] * direction[0] + offset[1] * direction[1] + offset[2] * direction[2];
    distanceSquared = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
    discriminant = projection * projection - (distanceSquared - radiusSquared);
    if (discriminant >= 0.0f) {
        if (intersection || normal) {
            float root, time;

            root = sqrtf(discriminant);
            time = -projection - root;
            point[0] = origin[0] + time * direction[0];
            point[1] = origin[1] + time * direction[1];
            point[2] = origin[2] + time * direction[2];
            if (intersection) {
                intersection[0] = point[0];
                intersection[1] = point[1];
                intersection[2] = point[2];
            }
            if (normal) {
                normal[0] = point[0] - center[0];
                normal[1] = point[1] - center[1];
                normal[2] = point[2] - center[2];
            }
        }
        return 1;
    }
    return 0;
}

int HitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm) {
    int inside = 1;
    int quadrant[3];
    int i;
    int whichPlane;
    float maxT[3];
    float candidatePlane[3];
    float dummy[3];
    float *hit = coord ? coord : dummy;

    for (i = 0; i < 3; i++) {
        if (origin[i] < minB[i]) {
            quadrant[i] = 1;
            candidatePlane[i] = minB[i];
            inside = 0;
        } else if (origin[i] > maxB[i]) {
            quadrant[i] = 0;
            candidatePlane[i] = maxB[i];
            inside = 0;
        } else {
            quadrant[i] = 2;
        }
    }
    if (inside) {
        hit[0] = origin[0];
        hit[1] = origin[1];
        hit[2] = origin[2];
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (quadrant[i] != 2 && dir[i] != 0.0f) {
            maxT[i] = (candidatePlane[i] - origin[i]) / dir[i];
        } else {
            maxT[i] = -1.0f;
        }
    }
    whichPlane = 0;
    for (i = 1; i < 3; i++) {
        if (maxT[whichPlane] < maxT[i]) {
            whichPlane = i;
        }
    }
    if (maxT[whichPlane] < 0.0f) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (whichPlane != i) {
            hit[i] = origin[i] + maxT[whichPlane] * dir[i];
            if (hit[i] < minB[i] || hit[i] > maxB[i]) {
                return 0;
            }
        } else {
            hit[i] = candidatePlane[i];
            if (norm) {
                norm[0] = norm[1] = norm[2] = 0.0f;
                norm[i] = (candidatePlane[i] == minB[i]) ? -1.0f : 1.0f;
            }
        }
    }
    return 1;
}

float HitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest) {
    float diff[3];
    float proj[3];
    float t;
    diff[0] = pt[0] - lp[0];
    diff[1] = pt[1] - lp[1];
    diff[2] = pt[2] - lp[2];
    t = diff[0] * ld[0] + diff[1] * ld[1] + diff[2] * ld[2];
    proj[0] = t * ld[0];
    proj[1] = t * ld[1];
    proj[2] = t * ld[2];
    if (closest) {
        closest[0] = lp[0] + proj[0];
        closest[1] = lp[1] + proj[1];
        closest[2] = lp[2] + proj[2];
    }
    diff[0] -= proj[0];
    diff[1] -= proj[1];
    diff[2] -= proj[2];
    return diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
}

float HitTestDistancePointToLineSegmentSquared(const float point[3],
        const float start[3], const float end[3], float closest[3]) {
    float offset[3];
    float segment[3];
    float fraction;
    float lengthSquared;

    offset[0] = point[0] - start[0];
    offset[1] = point[1] - start[1];
    offset[2] = point[2] - start[2];
    segment[0] = end[0] - start[0];
    segment[1] = end[1] - start[1];
    segment[2] = end[2] - start[2];
    fraction = offset[0] * segment[0] + offset[1] * segment[1] + offset[2] * segment[2];

    if (fraction <= 0.0f) {
        fraction = 0.0f;
    } else {
        lengthSquared = segment[0] * segment[0] + segment[1] * segment[1] + segment[2] * segment[2];
        if (fraction >= lengthSquared) {
            fraction = 1.0f;
            offset[0] -= segment[0];
            offset[1] -= segment[1];
            offset[2] -= segment[2];
        } else {
            /* Keep the R5900 division out of the branch delay slot. */
            __asm__ volatile ("");
            fraction /= lengthSquared;
            offset[0] -= fraction * segment[0];
            offset[1] -= fraction * segment[1];
            offset[2] -= fraction * segment[2];
        }
    }
    if (closest) {
        closest[0] = start[0] + fraction * segment[0];
        closest[1] = start[1] + fraction * segment[1];
        closest[2] = start[2] + fraction * segment[2];
    }
    return offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
}

__asm__(".include \"asm/fn/HitTestDistanceLineSegmentToPlane.s\"");
__asm__(".include \"asm/fn/HitTestDistanceLineSegmentToLineSegmentSquared.s\"");
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

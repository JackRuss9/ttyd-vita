/* The matrix library's most used functions for the Cortex-A9. Paper Cut's (extern/aurora/lib/dolphin/mtx) give the
 * GameCube's own rounding, with fused multiply-adds the A9 does not have (made in software: a fifth of the game's time
 * went to PSVECDistance). These give the plain result, off by a unit in the last place at most; the port has no online
 * play, which is what needs the same bits everywhere. vita-app.cmake renames the library's. */
#include <arm_neon.h>
#include <math.h>

typedef float Mtx[3][4];
typedef float Mtx44[4][4];
typedef struct { float x, y, z; } Vec;
typedef unsigned int u32;

float PSVECSquareMag(const Vec* v) { return v->x * v->x + v->y * v->y + v->z * v->z; }
float PSVECMag(const Vec* v) { return __builtin_sqrtf(PSVECSquareMag(v)); }

float PSVECSquareDistance(const Vec* a, const Vec* b) {
    const float x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    return x * x + y * y + z * z;
}

float PSVECDistance(const Vec* a, const Vec* b) { return __builtin_sqrtf(PSVECSquareDistance(a, b)); }

void PSVECNormalize(const Vec* src, Vec* unit) {
    const float scale = 1.0f / __builtin_sqrtf(PSVECSquareMag(src));
    unit->x = src->x * scale;
    unit->y = src->y * scale;
    unit->z = src->z * scale;
}

void C_MTXConcat(const Mtx a, const Mtx b, Mtx ab) {
    const float32x4_t b0 = vld1q_f32(b[0]), b1 = vld1q_f32(b[1]), b2 = vld1q_f32(b[2]);
    const uint32x4_t last = {0, 0, 0, 0xFFFFFFFFu};
    float32x4_t row[3];
    int i;
    for (i = 0; i < 3; i++) {
        const float32x4_t r = vld1q_f32(a[i]);
        float32x4_t s = vmulq_lane_f32(b0, vget_low_f32(r), 0);
        s = vmlaq_lane_f32(s, b1, vget_low_f32(r), 1);
        s = vmlaq_lane_f32(s, b2, vget_high_f32(r), 0);
        row[i] = vaddq_f32(s, vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(r), last)));
    }
    vst1q_f32(ab[0], row[0]);
    vst1q_f32(ab[1], row[1]);
    vst1q_f32(ab[2], row[2]);
}

void C_MTXCopy(const Mtx src, Mtx dst) {
    const float32x4_t a = vld1q_f32(src[0]), b = vld1q_f32(src[1]), c = vld1q_f32(src[2]);
    vst1q_f32(dst[0], a);
    vst1q_f32(dst[1], b);
    vst1q_f32(dst[2], c);
}

void C_MTXMultVec(const Mtx m, const Vec* src, Vec* dst) {
    const float x = src->x, y = src->y, z = src->z;
    dst->x = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    dst->y = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    dst->z = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
}

void C_MTXMultVecArray(const Mtx m, const Vec* src, Vec* dst, u32 count) {
    /* the matrix by columns: a point is x * c0 + y * c1 + z * c2 + c3 */
    const float32x4x2_t t0 = vtrnq_f32(vld1q_f32(m[0]), vld1q_f32(m[1]));
    const float32x4x2_t t1 = vtrnq_f32(vld1q_f32(m[2]), vdupq_n_f32(0.0f));
    const float32x4_t c0 = vcombine_f32(vget_low_f32(t0.val[0]), vget_low_f32(t1.val[0]));
    const float32x4_t c1 = vcombine_f32(vget_low_f32(t0.val[1]), vget_low_f32(t1.val[1]));
    const float32x4_t c2 = vcombine_f32(vget_high_f32(t0.val[0]), vget_high_f32(t1.val[0]));
    const float32x4_t c3 = vcombine_f32(vget_high_f32(t0.val[1]), vget_high_f32(t1.val[1]));
    for (; count != 0; count--, src++, dst++) {
        const float32x2_t xy = vld1_f32(&src->x);
        float32x4_t s = vmlaq_lane_f32(c3, c0, xy, 0);
        s = vmlaq_lane_f32(s, c1, xy, 1);
        s = vmlaq_n_f32(s, c2, src->z);
        vst1_f32(&dst->x, vget_low_f32(s));
        vst1q_lane_f32(&dst->z, s, 2);
    }
}

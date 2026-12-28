/* The matrix product, a row at a time in the vector unit: the same sums in the same order as Aurora's mtx.c, whose own
 * is built under another name (CMakeLists.txt, headless_mtx). A frame of the town does some 2,000. */
#include <string.h>
typedef float V4 __attribute__((vector_size(16), aligned(4)));
typedef float F4 __attribute__((vector_size(16)));

void C_MTXConcat(const float a[3][4], const float b[3][4], float ab[3][4]) {
    const F4 b0 = *(const V4*)b[0], b1 = *(const V4*)b[1], b2 = *(const V4*)b[2];
    F4 out[3];
    int i;
    for (i = 0; i < 3; i++) {
        const F4 last = {0.0f, 0.0f, 0.0f, a[i][3]};
        out[i] = last + (a[i][2] * b2 + (a[i][0] * b0 + a[i][1] * b1));
    }
    memcpy(ab, out, sizeof out);
}

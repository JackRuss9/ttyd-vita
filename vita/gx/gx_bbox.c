/* The GX bounding box (GXClearBoundingBox / GXReadBoundingBox): the game sizes its paper captures with it.
 * Paper Cut's own for the platform that draws nothing (port/src/headless/gx/gx_bbox_pc.c), beside the GX that draws:
 * what the game sets reaches both (the overlay headers, port/include/aurora_overlay/dolphin/gx), and the vertices only
 * between a clear and a read. It is all the game's thread's: nothing waits for the drawing. */
#define TTYD_BBOX_SELF
#include <dolphin/gx.h>
/* the names of the state calls, as this file's own */
#undef GXSetVtxDesc
#undef GXSetVtxAttrFmt
#undef GXLoadPosMtxImm
#undef GXClearBoundingBox
#undef GXReadBoundingBox
#undef GXSetArray
#define GXBegin boxBegin
#define GXClearVtxDesc boxClearVtxDesc
#define GXSetVtxDesc boxSetVtxDesc
#define GXSetVtxDescv boxSetVtxDescv
#define GXSetVtxAttrFmt boxSetVtxAttrFmt
#define GXSetVtxAttrFmtv boxSetVtxAttrFmtv
#define GXSetArray boxSetArray
#define GXLoadPosMtxImm boxLoadPosMtxImm
#define GXSetCurrentMtx boxSetCurrentMtx
#define GXClearBoundingBox portGXClearBoundingBox
#define GXReadBoundingBox portGXReadBoundingBox
#define GXBeginDisplayList boxBeginDisplayList
#define GXEndDisplayList boxEndDisplayList
#define GXCallDisplayList boxCallDisplayList
static PPCWGPipe sNoSlots[1];
const PPCWGPipe* portGXFifoSlots(u32* count) { *count = 0; return sNoSlots; }
void portGXFifoReset(void) {}
int gBoxArmed; /* the headers' test: a box is open */
#include PORT_BBOX_SOURCE

static u8 sBoxFmt;

void portBoxBegin(int fmt) { sBoxFmt = (u8)fmt; }
void portBoxIndex(unsigned idx) {
    f32 p[3];
    if (sUnknown) {
        return;
    }
    if (!arrayPosition(idx, &sVat[sBoxFmt][GX_VA_POS], p)) {
        sUnknown = TRUE;
        return;
    }
    addPosition(p, sCurrentPnMtx);
}
void portBoxFloat(f32 x, f32 y, f32 z) {
    const f32 p[3] = {x, y, z};
    if (!sUnknown) {
        addPosition(p, sCurrentPnMtx);
    }
}
void portBoxFixed(int x, int y, int z) {
    const f32 scale = 1.0f / (f32)(1u << sVat[sBoxFmt][GX_VA_POS].frac);
    portBoxFloat((f32)x * scale, (f32)y * scale, (f32)z * scale);
}
void portBoxProjection(const f32 m[4][4], int ortho) {
    f32 p[6];
    p[0] = m[0][0];
    p[2] = m[1][1];
    p[4] = m[2][2];
    p[5] = m[2][3];
    p[1] = ortho ? m[0][3] : m[0][2];
    p[3] = ortho ? m[1][3] : m[1][2];
    portGXBboxProjection(p, ortho);
}

/* What the game asks of GX and Aurora does not have, or has otherwise (after Paper Cut's port/src/aurora/sdk_aurora.c). */
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <stdlib.h>
#include "gx_glue.h"

/* Draw sync: the game sets a token and waits until it comes back before it frees or moves what those draws read. */
static u16 sToken;
void GXSetDrawSync(u16 token) {
    portGxDrain();
    sToken = token;
}
u16 GXReadDrawSync(void) { return sToken; }

/* The box of what was drawn since the clear: not measured yet, the whole scissor (never too small).
 * vita/gx: Aurora's own GXReadBoundingBox has another order of arguments, see gx_glue_names.h. */
void portGXClearBoundingBox(void) {}
void portGXReadBoundingBox(u16* left, u16* top, u16* right, u16* bottom) {
    u32 x, y, w, h;
    GXGetScissor(&x, &y, &w, &h);
    *left = (u16)x;
    *top = (u16)y;
    *right = (u16)(x + (w ? w - 1 : 0));
    *bottom = (u16)(y + (h ? h - 1 : 0));
}

void GXPeekARGB(u16 x, u16 y, u32* color) { /* (the splash of a paper wave: how bright the picture is there) */
    (void)x, (void)y;
    *color = 0xFFFFFFFFu;
}

#undef GXCopyDisp
/* The Vita shows the EFB itself, and a copy to the screen clears it: this game copies at the end of its frame, so the
 * copy waits for the start of the next one (where The Wind Waker makes it, and the renderer leaves it out). */
static int sCopyAsked;
static void* sCopyDest;
static GXBool sCopyClear;
void portGXCopyDisp(void* dest, GXBool clear) {
    if (getenv("TTYD_COPY_AT_END") != NULL) { /* tests on a PC: as the game does it */
        GXCopyDisp(dest, clear);
        return;
    }
    sCopyAsked = 1;
    sCopyDest = dest;
    sCopyClear = clear;
}
void portGxCopyNow(void) {
    if (sCopyAsked) {
        sCopyAsked = 0;
        GXCopyDisp(sCopyDest, sCopyClear);
    }
}

void GXAliasCopyTex(const void* src, const void* dest) { portGxAliasCopy(src, dest); }

void* GXGetFifoBase(const GXFifoObj* fifo) { (void)fifo; return NULL; }
u32 GXGetFifoSize(const GXFifoObj* fifo) { (void)fifo; return 0; }
u32 GXGetOverflowCount(void) { return 0; }
u32 GXResetOverflowCount(void) { return 0; }
void GXResetWriteGatherPipe(void) {}
void GXAbortFrame(void) {}
void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1) { (void)perf0, (void)perf1; }
void GXClearGPMetric(void) {}
void GXReadXfRasMetric(u32* a, u32* b, u32* c, u32* d) { *a = *b = *c = *d = 0; }
void __GXSetIndirectMask(u32 mask) { (void)mask; }

/* TMEM: Aurora keeps the textures itself. */
void GXInitTexPreLoadRegion(GXTexRegion* r, u32 a, u32 b, u32 c, u32 d) { (void)r, (void)a, (void)b, (void)c, (void)d; }
void GXPreLoadEntireTexture(GXTexObj* o, GXTexRegion* r) { (void)o, (void)r; }
void GXLoadTexObjPreLoaded(GXTexObj* o, GXTexRegion* r, GXTexMapID id) { (void)r; GXLoadTexObj(o, id); }

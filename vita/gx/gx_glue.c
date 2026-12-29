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
    static int atEnd = -1;
    if (atEnd < 0) {
        atEnd = getenv("TTYD_COPY_AT_END") != NULL;
    }
    if (atEnd) { /* tests on a PC: as the game does it */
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

/* what widescreen_aurora.c asks of parts of Aurora's build that are not here */
int portTheatreFrameMattes(const float in[2], const float out[2], const int on[2]) { (void)in, (void)out, (void)on; return 0; }
int portMarioHouseInside(void) { return 0; }

void* volatile gPortDispNow; /* dispdrv.c: the draw function running now (vita_times.c) */

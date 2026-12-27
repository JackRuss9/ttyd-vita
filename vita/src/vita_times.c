/* Where the game's own thread spends a frame, for the log: the linker (--wrap, vita-app.cmake) puts these around the
 * game's functions. Inclusive times: "drawing" has the characters' in it, "logic" the scripts', effects' and so on. */
#include <psp2/kernel/processmgr.h>
#include <stdio.h>
#include "driver/animdrv.h"
#include "driver/hitdrv.h"

enum { LOGIC, DRAWING, SCRIPTS, NPCS, EFFECTS, ANIMATIONS, CHARACTERS, WALLS, WAITS, KINDS };
static const char* const kNames[KINDS] = {"logic", "drawing", "scripts", "npcs", "effects", "animations", "characters", "walls", "waits"};
static volatile unsigned sUs[KINDS], sCalls[KINDS];

static inline unsigned now(void) { return (unsigned)sceKernelGetProcessTimeWide(); }
static inline void add(int kind, unsigned from) {
    sUs[kind] += now() - from;
    sCalls[kind]++;
}

#define TIMED(name, kind)      \
    void __real_##name(void);  \
    void __wrap_##name(void) { \
        const unsigned t = now(); \
        __real_##name();       \
        add(kind, t);          \
    }
TIMED(marioStMain, LOGIC)
TIMED(marioStDisp, DRAWING)
TIMED(evtmgrMain, SCRIPTS)
TIMED(npcMain, NPCS)
TIMED(effMain, EFFECTS)
TIMED(animMain, ANIMATIONS)
TIMED(portGxDrain, WAITS)

void __real_animPoseDrawMtx(s32 poseId, Mtx matrix, s32 xluMode, f32 rotY, f32 scale);
void __wrap_animPoseDrawMtx(s32 poseId, Mtx matrix, s32 xluMode, f32 rotY, f32 scale) {
    const unsigned t = now();
    __real_animPoseDrawMtx(poseId, matrix, xluMode, rotY, scale);
    add(CHARACTERS, t);
}

HitEntry* __real_hitCheckVecFilter(HitCheckQuery* query, HitFilterCallback callback);
HitEntry* __wrap_hitCheckVecFilter(HitCheckQuery* query, HitFilterCallback callback) {
    const unsigned t = now();
    HitEntry* const hit = __real_hitCheckVecFilter(query, callback);
    add(WALLS, t);
    return hit;
}

void portVitaTimes(unsigned frames) {
    int i;
    if (frames == 0) {
        frames = 1;
    }
    printf("[vita] us a frame:");
    for (i = 0; i < KINDS; i++) {
        const unsigned us = sUs[i], calls = sCalls[i];
        sUs[i] = sCalls[i] = 0;
        printf(" %s %u (%u)%s", kNames[i], us / frames, calls / frames, i + 1 < KINDS ? "," : "\n");
    }
}

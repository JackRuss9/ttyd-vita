/* Where the game's own thread and the renderer's spend their time, for the log. The linker (--wrap, vita-app.cmake)
 * puts a mark around the game's functions below, the renderer marks its own work (lib/gx/vita_zones.hpp), and a thread
 * looks about a thousand times a second at where each one is: the innermost mark counts, waits too. */
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <stdio.h>
#include <string.h>
#include "driver/animdrv.h"
#include "driver/hitdrv.h"

/* test 19: and what the frames that were late had, on their own: a drop of half a second is lost in the mean of five */
#define PLAIN(X)                                                                                                          \
    X(marioStMain) X(marioStDisp) X(animMain) X(battleMain) X(camMain) X(mapMain) X(hitMain) X(evtmgrMain) X(mapDisp)      \
    X(marioMain) X(mobjMain) X(npcMain) X(fadeMain) X(lightMain) X(itemMain) X(caseMain) X(iconMain) X(extMain) X(winMain) \
    X(statusWinMain) X(effMain) X(shadowMain) X(windowMain) X(portGxFrameEnd) X(portGxFrameBegin) X(portGxDrain) \
    X(portGxSettle)
#define LATE_US 17800
#define OTHER(X) X(animPoseDrawMtx) X(hitCheckVecFilter) X(GXCallDisplayList) X(GXLoadTexObj) X(portGxMesh) X(animPoseMain)
#define ID(name) Z_##name,
#define NAME(name) #name,
enum { Z_REST, PLAIN(ID) OTHER(ID) ZONES };
static const char* const kNames[ZONES] = {"rest", PLAIN(NAME) OTHER(NAME)};
static const char* const kWorker[] = {"idle",     "dispatch", "bp",        "cp",        "xf",        "native_xf", "texobj",
                                      "aurora",   "replay",   "patch",     "prepared",  "arrays",    "pipe_memo", "pipe_fill",
                                      "pipe_find", "pipe_miss", "textures", "bind",     "uniforms",  "record",    "gx_draw",
                                      "quads",    "quad_verts", "immediate", "task",    "split",     "cull",      "lock"};
enum { WORKER = sizeof kWorker / sizeof *kWorker };

extern volatile unsigned aurora_vita_zone;
static volatile unsigned sZone;
static unsigned sGame[ZONES], sWork[WORKER], sTaken, sSince;

#define MARK(name, call)              \
    const unsigned before = sZone;    \
    sZone = Z_##name;                 \
    call;                             \
    sZone = before
static void frameMark(void);
#define WRAP(name)             \
    void __real_##name(void);  \
    void __wrap_##name(void) { \
        MARK(name, __real_##name()); \
        if (Z_##name == Z_portGxFrameEnd) { \
            frameMark(); \
        } \
    }
PLAIN(WRAP)

void __real_animPoseDrawMtx(s32 poseId, Mtx matrix, s32 xluMode, f32 rotY, f32 scale);
void __wrap_animPoseDrawMtx(s32 poseId, Mtx matrix, s32 xluMode, f32 rotY, f32 scale) {
    MARK(animPoseDrawMtx, __real_animPoseDrawMtx(poseId, matrix, xluMode, rotY, scale));
}
HitEntry* __real_hitCheckVecFilter(HitCheckQuery* query, HitFilterCallback callback);
HitEntry* __wrap_hitCheckVecFilter(HitCheckQuery* query, HitFilterCallback callback) {
    HitEntry* hit;
    MARK(hitCheckVecFilter, hit = __real_hitCheckVecFilter(query, callback));
    return hit;
}
void __real_GXCallDisplayList(const void* list, u32 size);
void __wrap_GXCallDisplayList(const void* list, u32 size) { MARK(GXCallDisplayList, __real_GXCallDisplayList(list, size)); }
void __real_GXLoadTexObj(const void* obj, int id);
void __wrap_GXLoadTexObj(const void* obj, int id) { MARK(GXLoadTexObj, __real_GXLoadTexObj(obj, id)); }
void __real_portGxMesh(const void* mesh);
void __wrap_portGxMesh(const void* mesh) { MARK(portGxMesh, __real_portGxMesh(mesh)); }

void __real_animPoseMain(s32 poseId);
void __wrap_animPoseMain(s32 poseId) { MARK(animPoseMain, __real_animPoseMain(poseId)); }

/* what of marioStDisp is no zone of its own, by the draw function (as its distance from portVitaTimes: tools/disp_names.py) */
extern void* volatile gPortDispNow;
#define FNS 64
static struct {
    void* fn;
    unsigned n;
} sFns[FNS];
void portVitaTimes(unsigned frames);

/* this frame's, and the late frames' together */
static struct {
    unsigned short game[ZONES], work[WORKER], fn[FNS];
} sNow;
static unsigned sLateGame[ZONES], sLateWork[WORKER], sLateFn[FNS], sLate, sLateSamples, sLateUs, sLateLongest;
static volatile unsigned sNowSamples;
static void frameMark(void) {
    static unsigned last;
    const unsigned now = sceKernelGetProcessTimeLow(), took = now - last;
    int i;
    if (last != 0 && took > LATE_US && took < 400000) {
        for (i = 0; i < ZONES; i++) {
            sLateGame[i] += sNow.game[i];
        }
        for (i = 0; i < (int)WORKER; i++) {
            sLateWork[i] += sNow.work[i];
        }
        for (i = 0; i < FNS; i++) {
            sLateFn[i] += sNow.fn[i];
        }
        sLate++;
        sLateSamples += sNowSamples;
        sLateUs += took;
        sLateLongest = took > sLateLongest ? took : sLateLongest;
    }
    memset(&sNow, 0, sizeof sNow);
    sNowSamples = 0;
    last = now;
}

static int sampler(SceSize size, void* arg) {
    (void)size;
    (void)arg;
    for (;;) {
        const unsigned game = sZone, work = aurora_vita_zone;
        sGame[game < ZONES ? game : 0]++;
        sWork[work < WORKER ? work : 0]++;
        sNow.game[game < ZONES ? game : 0]++;
        sNow.work[work < WORKER ? work : 0]++;
        sNowSamples++;
        sTaken++;
        if (game == Z_marioStDisp) {
            void* fn = gPortDispNow;
            int i;
            for (i = 0; i < FNS && sFns[i].n != 0 && sFns[i].fn != fn; i++) {
            }
            if (i < FNS) {
                sFns[i].fn = fn;
                sFns[i].n++;
                sNow.fn[i]++;
            }
        }
        sceKernelDelayThread(930); /* (no divisor of a frame) */
    }
    return 0;
}

static void print(const char* title, const unsigned* counts, const char* const* names, int n, float each) {
    unsigned left[64];
    int i, k;
    memcpy(left, counts, n * sizeof *left);
    printf("[vita] %s, us a frame:", title);
    for (k = 0; k < 14; k++) {
        int best = 0;
        for (i = 1; i < n; i++) {
            best = left[i] > left[best] ? i : best;
        }
        if (left[best] == 0) {
            break;
        }
        printf(" %s %u", names[best], (unsigned)(left[best] * each));
        left[best] = 0;
    }
    printf("\n");
}

void portVitaTimes(unsigned frames) { /* every 5 s, by the log's thread */
    const unsigned now = sceKernelGetProcessTimeLow();
    if (sSince == 0) {
        const SceUID t = sceKernelCreateThread("ttyd_samples", sampler, 156, 0x1000, 0, SCE_KERNEL_CPU_MASK_USER_2, NULL);
        if (t >= 0) {
            sceKernelStartThread(t, 0, NULL);
        }
    } else if (sTaken != 0 && frames != 0) {
        const float each = (float)(now - sSince) / sTaken / frames;
        print("game", sGame, kNames, ZONES, each);
        print("renderer", sWork, kWorker, WORKER, each);
        if (sLate != 0 && sLateSamples != 0) {
            const float one = (float)sLateUs / sLateSamples / sLate;
            printf("[vita] %u late frames, %u us each, the longest %u; by function:", sLate, sLateUs / sLate, sLateLongest);
            for (int k = 0; k < 6; k++) {
                int best = 0;
                for (int i = 1; i < FNS; i++) {
                    best = sLateFn[i] > sLateFn[best] ? i : best;
                }
                if (sLateFn[best] == 0) {
                    break;
                }
                printf(" %d:%u", sFns[best].fn != NULL ? (int)((char*)sFns[best].fn - (char*)portVitaTimes) : 0, (unsigned)(sLateFn[best] * one));
                sLateFn[best] = 0;
            }
            printf("\n");
            print("late, game", sLateGame, kNames, ZONES, one);
            print("late, renderer", sLateWork, kWorker, WORKER, one);
        }
        memset(sLateGame, 0, sizeof sLateGame);
        memset(sLateWork, 0, sizeof sLateWork);
        memset(sLateFn, 0, sizeof sLateFn);
        sLate = sLateSamples = sLateUs = sLateLongest = 0;
        printf("[vita] marioStDisp by function:");
        for (int k = 0; k < 10; k++) {
            int best = 0;
            for (int i = 1; i < FNS; i++) {
                best = sFns[i].n > sFns[best].n ? i : best;
            }
            if (sFns[best].n == 0) {
                break;
            }
            printf(" %d:%u", sFns[best].fn != NULL ? (int)((char*)sFns[best].fn - (char*)portVitaTimes) : 0, (unsigned)(sFns[best].n * each));
            sFns[best].n = 0;
        }
        printf("\n");
    }
    memset(sGame, 0, sizeof sGame);
    memset(sWork, 0, sizeof sWork);
    memset(sFns, 0, sizeof sFns);
    sTaken = 0;
    sSince = now;
}

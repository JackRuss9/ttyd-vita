// The picture: tww-vita's renderer (Aurora with a GXM backend; OpenGL ES on a PC, to look at it there).
#include <aurora/aurora.h>
#include <aurora/fatal.hpp>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <utility>
#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#else
#include <unistd.h>
#endif
#include "gx_glue.h"

// the renderer's own (lib/gx/fifo.hpp, lib/gx/gx.cpp, lib/gfx/common.hpp)
namespace aurora::gfx {
uint32_t current_frame() noexcept;
}
namespace aurora::gx {
void alias_copy_texture(const void* src, const void* dest) noexcept;
void forget_static_textures() noexcept;
namespace fifo {
void drain();
void wait_ended_frames();
unsigned long long worker_busy_us();
void enqueue_task_fn(std::function<void()>* task);
} // namespace fifo
} // namespace aurora::gx

static void log_line(AuroraLogLevel level, const char* module, const char* message, unsigned len) {
    static const char* const names[] = {"debug", "info", "warning", "error", "fatal"};
    printf("[gx] %s %s: %.*s\n", unsigned(level) < 5 ? names[unsigned(level)] : "?", module ? module : "", int(len), message);
}

#ifdef __vita__
extern "C" {
void portVitaPicture(void);
void aurora_vita_set_gx_thread(int mode);
void aurora_vita_set_render_thread(int on);
void aurora_vita_set_async_offscreen(int on);
void aurora_vita_set_publish_batch(int bytes);
void aurora_vita_set_room_arrays(int on);
void aurora_vita_set_prepared_shapes(int on);
void aurora_vita_set_native_room(int mode);
void aurora_vita_set_cmpr_bc1(int on);
void aurora_vita_set_static_texture_reuse(int on);
void aurora_vita_set_material_bindings(int on);
void aurora_vita_render_thread_stats(unsigned long long* waitUs, unsigned long long* busyUs, unsigned long long* waits);
void aurora_vita_texture_residency(unsigned* used, unsigned* size, unsigned* main, unsigned* phycont, unsigned* textures, unsigned* retired);
void aurora_vita_world_geometry_stats(uint32_t* stats);
extern unsigned gMeshCounts[4];
extern volatile int aurora_vita_show_fps;
void aurora_vita_request_title_probe();
int tww_vita_core3 = 0;                                     // (the renderer's hooks into tww-vita)
unsigned tww_vita_helper_cpu_mask() { return 0x10000 | 0x40000; } // cores 0 and 2
void tww_vita_thread_register(const char*) {}
void tww_vita_begin_host_alloc() {}
void tww_vita_end_host_alloc() {}
}
namespace aurora::gxm { std::atomic<bool> g_vitaGpuCapRecording{false}; }
static void fatal(const char* what) {
    printf("[gx] fatal: %s\n", what);
    fflush(stdout);
}
#endif

extern "C" unsigned aurora_ttyd_counts[8]; // draws, vertices, copies, their pixels, waits (the renderer's and portGxDrain's)
extern "C" int aurora_ttyd_auto_end, aurora_ttyd_texture_rest;
extern "C" unsigned aurora_ttyd_texture_writes, aurora_ttyd_texture_rests;
extern "C" void GXVitaAutoImmediateStats(uint32_t* out25);
extern "C" void aurora_VILockAspectRatio(int width, int height);
extern "C" void portGxForgetTextures(void);
static bool sParallel;
extern "C" void portGxSettle(void);
static bool sStarted, sInFrame;
static unsigned sFrames;
static volatile unsigned sEndUs, sWaitUs; // drawing at the frame's end, and waiting for the graphics chip
#ifdef __vita__
static unsigned long long portGxWorkerUs() { // since the last call
    static unsigned long long last;
    const unsigned long long now = aurora::gx::fifo::worker_busy_us(), d = now - last;
    last = now;
    return d;
}
// a line for the log: what a frame of the last seconds asked for and what each part took
extern "C" void portGxReport(char* out, size_t size, unsigned frames) {
    static unsigned long long lastBusy;
    static unsigned lastCalls;
    unsigned long long wait, busy, waits;
    unsigned used, arena, main, phycont, textures, retired;
    uint32_t w[7];
    unsigned* c = aurora_ttyd_counts;
    if (!sStarted || frames == 0) {
        out[0] = 0;
        return;
    }
    aurora_vita_render_thread_stats(&wait, &busy, &waits);
    aurora_vita_texture_residency(&used, &arena, &main, &phycont, &textures, &retired);
    aurora_vita_world_geometry_stats(w);
    snprintf(out, size,
             "a frame: draws %u, vertices %u, copies %u.%u (%u px), waits %u, lists %u, immediate %u, meshes %u; render thread %u us; "
             "worker %u us; textures %u KB of %u, %u main, %u phycont, %u of them; mesh memory %u KB native, %u KB lists, %u KB arrays; "
             "meshes made %u, refused %u",
             c[0] / frames, c[1] / frames, c[2] / frames, c[2] * 10 / frames % 10, c[3] / frames, c[4] / frames, c[5] / frames,
             c[6] / frames, (gMeshCounts[2] - lastCalls) / frames, unsigned((busy - lastBusy) / frames),
             unsigned(portGxWorkerUs() / frames), used, arena, main, phycont, textures, w[6] / 1024, w[5] / 1024, w[4] / 1024, w[1], w[2]);
    for (int i = 0; i < 8; ++i)
        c[i] = 0;
    lastBusy = busy, lastCalls = gMeshCounts[2];
}
#endif
// native draws (and their quads) and the ones drawn as always, by reason (command_processor.cpp vita_native_immediate)
extern "C" unsigned GXTtydFastModels();
extern "C" unsigned gPartsSent, gMapBatches[4]; // animdrv.c, mapdrv.c
extern "C" unsigned gRemembered[3];
extern "C" int aurora_ttyd_solid; // command_processor.cpp SOLID DRAWS
extern "C" void aurora_ttyd_solid_stats(unsigned* out);
extern "C" void GXTtydRememberStats(unsigned* out); // command_processor.cpp
extern "C" unsigned gShadowBatches[2], gCrowdBatches[2]; // shadowdrv.c, extdrv.c
extern "C" unsigned aurora_ttyd_xf_skipped(void);
static void shadowStats() {
    printf("[stats] shadows %u in %u rounds; crowd %u in %u; registers not repeated %u; textures written %u, rested %u\n", gShadowBatches[0], gShadowBatches[1], gCrowdBatches[0], gCrowdBatches[1], aurora_ttyd_xf_skipped(), aurora_ttyd_texture_writes, aurora_ttyd_texture_rests);
    gShadowBatches[0] = gShadowBatches[1] = gCrowdBatches[0] = gCrowdBatches[1] = 0;
}
extern "C" unsigned gPosePlans[4]; // animdrv.c: walks kept, made, parts drawn, parts outside the picture
extern "C" int aurora_ttyd_fast_models;
extern "C" void portGxNativeReport(char* out, size_t size, unsigned frames) {
    uint32_t n[25];
    GXVitaAutoImmediateStats(n);
    int len = snprintf(out, size, "native draws %u (%u quick) of %u quads, %u not:", n[0] / (frames ? frames : 1), GXTtydFastModels() / (frames ? frames : 1), n[2] / (frames ? frames : 1), n[1] / (frames ? frames : 1));
    for (int r = 0; r < 20; ++r) {
        const uint32_t c = r < 16 ? n[3 + r] : n[21 + r - 16];
        if (c != 0 && len > 0 && size_t(len) < size)
            len += snprintf(out + len, size - len, " %d:%.1f", r, double(c) / (frames ? frames : 1));
    }
}
extern "C" void portGxTimes(unsigned* endUs, unsigned* waitUs) {
    *endUs = sEndUs, *waitUs = sWaitUs;
    sEndUs = sWaitUs = 0;
}

extern "C" int portGxStart(int argc, char** argv) {
    AuroraConfig config{};
    config.appName = "Paper Mario TTYD";
#ifdef __vita__
    config.userPath = "ux0:data/ttyd/";
    config.cachePath = config.userPath;
    config.resourcesPath = "app0:/";
    config.desiredBackend = BACKEND_GXM;
    config.windowWidth = 960;
    config.windowHeight = 544;
#else
    config.userPath = "./";
    config.cachePath = config.userPath;
    config.desiredBackend = BACKEND_OPENGLES;
    config.windowWidth = 960;
    config.windowHeight = 544;
#endif
    config.logLevel = LOG_INFO;
    config.logCallback = log_line;
#ifdef __vita__
    aurora::fatal_handler = fatal;
    // As The Wind Waker: the game on core 0, its GX commands read on core 1 and given to the graphics chip on core 2.
    const bool threads = getenv("TTYD_NO_THREADS") == nullptr;
    const char* fps = getenv("TTYD_SHOW_FPS");
    aurora_vita_show_fps = fps != nullptr && fps[0] == '1';
    // 2: the frame's commands may still be being read while the next one's are given (portGxSettle).
    sParallel = threads && getenv("TTYD_NO_PARALLEL") == nullptr;
    aurora_vita_set_gx_thread(!threads ? 0 : sParallel ? 2 : 1);
    aurora_vita_set_render_thread(threads);
    aurora_vita_set_async_offscreen(1);
    aurora_vita_set_publish_batch(16 * 1024);
    aurora_vita_set_room_arrays(1); // the maps' meshes stay in the chip's memory (gx_mesh.c)
    aurora_vita_set_prepared_shapes(1);
    aurora_vita_set_native_room(3);
    // As The Wind Waker's: CMPR textures stay compressed (a fourth to an eighth of the memory), and a texture found once
    // is not looked for again because of a copy elsewhere.
    const bool textures = getenv("TTYD_NO_FAST_TEXTURES") == nullptr;
    aurora_vita_set_cmpr_bc1(textures);
    aurora_vita_set_static_texture_reuse(textures);
    aurora_vita_set_material_bindings(textures);
#endif
    aurora_ttyd_texture_rest = getenv("TTYD_NO_FAST_TEXTURES") == nullptr; // (not all looked at again each frame)
    // characters, pictures and letters as native draws (a native draw is a short message to the renderer's thread)
    aurora_ttyd_auto_end = getenv("TTYD_NO_NATIVE_DRAWS") == nullptr;
    aurora_ttyd_solid = getenv("TTYD_NO_SOLID") == nullptr;
    // ...and what they share worked out once
    aurora_ttyd_fast_models = getenv("TTYD_NO_FAST_MODELS") == nullptr;
    if (const char* wide = getenv("TTYD_WIDESCREEN"); wide != nullptr && wide[0] == '1')
        aurora_VILockAspectRatio(1778, 1000); // (made of that size from the start; then widescreen_aurora.c)
    const AuroraInfo info = aurora_initialize(argc, argv, &config);
    if (info.initializationStatus != AURORA_INITIALIZATION_SUCCESS) {
        printf("[gx] the picture did not start: %s\n", info.initializationError ? info.initializationError : "?");
        return -1;
    }
    printf("[gx] started\n");
#ifdef __vita__
    portVitaPicture();
#endif
    sStarted = true;
    portGxFrameBegin();
    return 0;
}

extern "C" void portGxFrameEnd(void) {
    if (!sInFrame)
        return;
    sInFrame = false;
    ++sFrames;
    portGxSettle(); // (nothing to wait for by now: the place the commands were in is used again)
#ifdef __vita__
    if (sFrames == 300)
        aurora_vita_request_title_probe(); // (the log says how much of the screen is not black, three times)
#endif
#ifndef __vita__
    // $TTYD_GX_STATS: what a frame asks for, every 60
    static const bool stats = getenv("TTYD_GX_STATS") != nullptr;
    if (stats && sFrames % 60 == 0) {
        unsigned* c = aurora_ttyd_counts;
        printf("[stats] frame %u: draws %u, vertices %u, copies %.1f (%u px), waits %.1f, lists %u, immediate %u\n", sFrames, c[0] / 60, c[1] / 60,
               c[2] / 60.0, c[3] / 60, c[4] / 60.0, c[5] / 60, c[6] / 60);
        char native[300];
        portGxNativeReport(native, sizeof native, 60);
        printf("[stats] %s; plans %u kept %u made, parts %u (%u sent whole) and %u outside; map batches %u of %u parts\n", native, gPosePlans[0], gPosePlans[1], gPosePlans[2], gPartsSent, gPosePlans[3], gMapBatches[0], gMapBatches[1]);
        shadowStats();
        {
            unsigned r[4];
            GXTtydRememberStats(r);
            printf("[stats] remembered: game %u from what is kept, %u to keep, %u as always; renderer %u, %u, %u not possible, %u not alike\n", gRemembered[0] / 60, gRemembered[1], gRemembered[2] / 60, r[0] / 60, r[1], r[2], r[3]);
            gRemembered[0] = gRemembered[1] = gRemembered[2] = 0;
            aurora_ttyd_solid_stats(r);
            printf("[stats] solid: %u draws of characters and curtains with a test, %u with none\n", r[0] / 60, r[1] / 60);
        }
        gPartsSent = gMapBatches[0] = gMapBatches[1] = gMapBatches[2] = 0;
        gPosePlans[0] = gPosePlans[1] = gPosePlans[2] = gPosePlans[3] = 0;
        for (int i = 0; i < 8; ++i) c[i] = 0;
    }
    // $TTYD_GX_SHOTS=N: every Nth frame as a picture (PC, to look at it)
    static const unsigned every = getenv("TTYD_GX_SHOTS") ? unsigned(atoi(getenv("TTYD_GX_SHOTS"))) : 0;
    if (every != 0 && sFrames % every == 0) {
        char path[64];
        snprintf(path, sizeof path, "shot%06u.bmp", sFrames);
        aurora_request_frame_capture(aurora::gfx::current_frame() + 1, path);
    }
#endif
#ifdef __vita__
    const uint64_t from = sceKernelGetSystemTimeWide();
    aurora_end_frame();
    sEndUs += unsigned(sceKernelGetSystemTimeWide() - from);
#else
    aurora_end_frame();
#endif
}

#ifdef __vita__
// Animations leave a texture for each of their pictures: well before the graphics chip's memory is full, what is no
// longer drawn is let go (what still is, is read again: one slow frame, seldom).
extern "C" int gVitaTrim; // vita_menu.c TEXTURE CLEANING
static void trimTextures() {
    static unsigned last;
    unsigned used = 0, arena = 0, main = 0, phycont = 0, textures = 0, retired = 0;
    if (!gVitaTrim || sFrames % 30 != 0 || sFrames - last < 300)
        return;
    aurora_vita_texture_residency(&used, &arena, &main, &phycont, &textures, &retired);
    if (used - retired < 38u << 10 && main + phycont == 0)
        return;
    last = sFrames;
    printf("[gx] textures let go: %u KB in %u\n", used, textures);
    portGxForgetTextures();
}
#endif

extern "C" uint32_t aurora_ttyd_vtx_epoch;
extern "C" void aurora_ttyd_xf_filter(int on);
extern "C" unsigned aurora_ttyd_xf_skipped(void);
extern "C" void portGxFrameBegin(void) {
    static const int filter = getenv("TTYD_NO_XF_FILTER") == nullptr;
    aurora_ttyd_xf_filter(filter); // (what the renderer has is not taken for known from one frame to the next)
    ++aurora_ttyd_vtx_epoch; // (a mesh's formats are set again each frame)
    if (!sStarted || sInFrame)
        return;
#ifdef __vita__
    const uint64_t from = sceKernelGetSystemTimeWide();
#endif
    for (int i = 0; i < 5000; ++i) {
        aurora_update();
        if (aurora_begin_frame()) {
            sInFrame = true;
            portGxCopyNow();
#ifdef __vita__
            trimTextures();
            sWaitUs += unsigned(sceKernelGetSystemTimeWide() - from);
#endif
            return;
        }
#ifdef __vita__
        sceKernelDelayThread(500);
#else
        usleep(500);
#endif
    }
    printf("[gx] no frame could begin\n");
}

extern "C" void aurora_VIConfigure(const void* rm); // Aurora's VIConfigure (renamed: gx-glue.cmake)
extern "C" void portGxVIConfigure(const void* rm) {
    if (sStarted)
        aurora_VIConfigure(rm);
}

#ifndef __vita__
namespace aurora::gl { bool g_vitaNoCompile = false, g_vitaUnreadyFailed = false; }
#endif

extern "C" AuroraWindowSize aurora_get_window_size(void) {
    AuroraWindowSize s{};
    s.width = s.fb_width = s.native_fb_width = 960;
    s.height = s.fb_height = s.native_fb_height = 544;
    s.scale = 1.0f;
    return s;
}

/* The game's own order: draw frame N, run the logic, wait for the graphics chip (GXDrawDone), draw N + 1. The chip reads
 * the models' arrays and the textures from the game's memory, so the logic already leaves alone what is being drawn. The
 * wait moves to after the drawing of N + 1, before its logic: until then only the drawing writes, and what it writes for
 * the chip goes in memory of its own (animdrv.c's scratch) or waits with sysWaitDrawSync. */
extern "C" int portGxParallel(void) { return sParallel; }
extern "C" void portGxSettle(void) {
    if (sStarted && sParallel)
        aurora::gx::fifo::wait_ended_frames();
}

extern "C" void portGxDrain(void) {
    ++aurora_ttyd_counts[4];
    if (sStarted)
        aurora::gx::fifo::drain();
}

extern "C" void portGxForgetTextures(void) {
    if (!sStarted)
        return;
    std::function<void()> task = [] { aurora::gx::forget_static_textures(); };
    aurora::gx::fifo::enqueue_task_fn(&task);
    aurora::gx::fifo::drain();
}

extern "C" void portGxAliasCopy(const void* src, const void* dest) {
    if (!sStarted || src == nullptr || dest == nullptr || src == dest)
        return;
    std::function<void()> task = [=] { aurora::gx::alias_copy_texture(src, dest); };
    aurora::gx::fifo::enqueue_task_fn(&task);
}

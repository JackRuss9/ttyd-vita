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
namespace fifo {
void drain();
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

static bool sStarted, sInFrame;
static unsigned sFrames;
static volatile unsigned sEndUs, sWaitUs; // drawing at the frame's end, and waiting for the graphics chip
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
#endif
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
#ifdef __vita__
    if (sFrames == 300)
        aurora_vita_request_title_probe(); // (the log says how much of the screen is not black, three times)
#endif
#ifndef __vita__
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

extern "C" void portGxFrameBegin(void) {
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
extern "C" { int aurora_vita_native_ropes = 0; }
namespace aurora::gl { bool g_vitaNoCompile = false, g_vitaUnreadyFailed = false; }
#endif

extern "C" void portGxDrain(void) {
    if (sStarted)
        aurora::gx::fifo::drain();
}

extern "C" void portGxAliasCopy(const void* src, const void* dest) {
    if (!sStarted || src == nullptr || dest == nullptr || src == dest)
        return;
    std::function<void()> task = [=] { aurora::gx::alias_copy_texture(src, dest); };
    aurora::gx::fifo::enqueue_task_fn(&task);
}

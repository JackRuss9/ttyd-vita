/* The PS Vita's start: memory, clocks, the log, the disc image, and a screen that says how the game is doing
 * (this build draws nothing of the game yet). Then Paper Cut's own main. */
#include <dirent.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <malloc.h>
#include <sys/stat.h>
#include <unistd.h>
#include <psp2/io/stat.h>
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>
#include "font8x16.h"
#include "vita_port.h"

#define DATA "ux0:data/ttyd"

unsigned int _pthread_stack_default_user = 512 * 1024;
int _newlib_heap_size_user = 160 * 1024 * 1024;
unsigned int sceUserMainThreadStackSize = 4 * 1024 * 1024;

int ttyd_headless_main(int argc, char** argv);
int seqGetSeq(void);

/* ------------------------------------------------------------- what the console's C library leaves out */
int timespec_get(struct timespec* ts, int base) {
    return clock_gettime(CLOCK_REALTIME, ts) == 0 ? base : 0;
}

int sigaltstack(const stack_t* in, stack_t* out) {
    (void)in;
    (void)out;
    return -1;
}

/* A thread made without a stack size gets 32 KB here, too little for code written for a PC (-Wl,--wrap). */
int __real_pthread_create(pthread_t* t, const pthread_attr_t* a, void* (*f)(void*), void* p);
int __wrap_pthread_create(pthread_t* t, const pthread_attr_t* a, void* (*f)(void*), void* p) {
    pthread_attr_t own;
    size_t size = 0;
    int detach = PTHREAD_CREATE_JOINABLE, rc;
    if (a != NULL) {
        pthread_attr_getstacksize(a, &size);
        pthread_attr_getdetachstate(a, &detach);
    }
    if (size >= 512 * 1024) {
        return __real_pthread_create(t, a, f, p);
    }
    pthread_attr_init(&own);
    pthread_attr_setstacksize(&own, 512 * 1024);
    pthread_attr_setdetachstate(&own, detach);
    rc = __real_pthread_create(t, &own, f, p);
    pthread_attr_destroy(&own);
    return rc;
}

/* ------------------------------------------------------------- the screen */
enum { W = 960, H = 544, STRIDE = 960, COLS = W / 8, ROWS = H / 16 };
static unsigned* sFb;
static SceUID sFbBlock = -1;

static void screenInit(void) {
    SceUID m = sceKernelAllocMemBlock("ttyd_screen", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, 2 * 1024 * 1024 + 256 * 1024, NULL);
    SceDisplayFrameBuf fb;
    void* p = NULL;
    if (m < 0 || sceKernelGetMemBlockBase(m, &p) < 0) {
        return;
    }
    sFbBlock = m;
    sFb = (unsigned*)p;
    memset(sFb, 0, STRIDE * H * 4);
    memset(&fb, 0, sizeof fb);
    fb.size = sizeof fb;
    fb.base = sFb;
    fb.pitch = STRIDE;
    fb.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
    fb.width = W;
    fb.height = H;
    sceDisplaySetFrameBuf(&fb, SCE_DISPLAY_SETBUF_NEXTFRAME);
}

static void line(int row, unsigned color, const char* format, ...) {
    char text[COLS + 1];
    va_list args;
    int c, x, y;
    if (sFb == NULL || row >= ROWS) {
        return;
    }
    va_start(args, format);
    vsnprintf(text, sizeof text, format, args);
    va_end(args);
    for (c = 0; c < COLS; c++) {
        const unsigned char ch = c < (int)strlen(text) ? (unsigned char)text[c] : ' ';
        const unsigned char* g = kFont[ch >= 32 && ch < 127 ? ch - 32 : 0];
        for (y = 0; y < 16; y++) {
            unsigned* d = sFb + (row * 16 + y) * STRIDE + c * 8;
            for (x = 0; x < 8; x++) {
                d[x] = g[y] >> (7 - x) & 1 ? color : 0xff201008u;
            }
        }
    }
}

/* ------------------------------------------------------------- the log: stdout and stderr, and its last lines on the screen */
/* Each line was a write to the memory card on the thread that said it, some 6 ms: the 180 lines of a list stopped the game for a
 * second. The lines are kept here and a thread of its own writes them, ten times a second. */
#define LOG_ROOM 0x8000
static struct {
    int fd;
    unsigned in, out; /* (they only grow) */
    char text[LOG_ROOM];
} sLog[2];
static SceUID sLogLock = -1;

static _ssize_t logKeep(struct _reent* r, void* cookie, const char* text, size_t n) {
    const unsigned at = cookie == (void*)&sLog[1];
    size_t i;
    (void)r;
    sceKernelLockMutex(sLogLock, 1, NULL);
    for (i = 0; i < n && sLog[at].in - sLog[at].out < LOG_ROOM; i++) { /* (no room: lost, the game does not wait) */
        sLog[at].text[sLog[at].in++ % LOG_ROOM] = text[i];
    }
    sceKernelUnlockMutex(sLogLock, 1);
    return (_ssize_t)n;
}

static void logWrite(void) {
    unsigned i;
    for (i = 0; i < 2; i++) {
        for (;;) {
            unsigned in, from, n;
            sceKernelLockMutex(sLogLock, 1, NULL);
            in = sLog[i].in;
            sceKernelUnlockMutex(sLogLock, 1);
            from = sLog[i].out % LOG_ROOM;
            n = in - sLog[i].out;
            n = n < LOG_ROOM - from ? n : LOG_ROOM - from;
            if (n == 0) {
                break;
            }
            write(sLog[i].fd, sLog[i].text + from, n);
            sLog[i].out += n;
        }
    }
}

static int logThread(SceSize size, void* arg) {
    (void)size;
    (void)arg;
    for (;;) {
        logWrite();
        sceKernelDelayThread(100 * 1000);
    }
    return 0;
}

static void logStart(void) {
    /* each start begins clean: nothing of an earlier run is left to be mistaken for this one */
    static const char* const old[] = {"ttyd.log", "ttyd-errors.log", "ttyd-previous.log", "discover.txt"};
    char path[128];
    unsigned i;
    for (i = 0; i < sizeof old / sizeof *old; i++) {
        snprintf(path, sizeof path, DATA "/%s", old[i]);
        remove(path);
    }
    freopen(DATA "/ttyd.log", "w", stdout);
    freopen(DATA "/ttyd-errors.log", "w", stderr);
    setvbuf(stdout, NULL, _IOLBF, 4096);
    setvbuf(stderr, NULL, _IOLBF, 1024);
    sLogLock = sceKernelCreateMutex("ttyd_log", 0, 0, NULL);
    for (i = 0; i < 2; i++) {
        FILE* f = i == 0 ? stdout : stderr;
        sLog[i].fd = fileno(f);
        if (sLogLock >= 0) {
            f->_cookie = &sLog[i];
            f->_write = logKeep;
        }
    }
    {
        const SceUID t = sceKernelCreateThread("ttyd_log", logThread, 0x10000100 + 20, 0x4000, 0, SCE_KERNEL_CPU_MASK_USER_2, NULL);
        if (t >= 0) {
            sceKernelStartThread(t, 0, NULL);
        }
    }
}

/* ------------------------------------------------------------- the game's frames (vi_pc.c) */
static volatile unsigned sFrames;
static volatile unsigned sBusyUs, sWorstUs; /* since the last look */
static uint64_t sFrameStart;
static const char* volatile sStage = "starting";

void portVitaFrameEnd(void) { /* the game's work for this frame is done: it waits for the next */
    if (sFrameStart != 0) {
        const unsigned us = (unsigned)(sceKernelGetProcessTimeWide() - sFrameStart);
        sBusyUs += us;
        if (us > sWorstUs) {
            sWorstUs = us;
        }
    }
    sFrames++;
}

void portVitaFrameBegin(void) {
    sFrameStart = sceKernelGetProcessTimeWide();
}

static volatile int sPicture; /* the game draws: the screen is its own */
void portVitaPicture(void) { sPicture = 1; }

void portGxTimes(unsigned* endUs, unsigned* waitUs); /* vita/gx/gx_aurora.cpp */

void portGxReport(char* out, size_t size, unsigned frames);
void portGxNativeReport(char* out, size_t size, unsigned frames);
void portVitaAudioTimes(unsigned* makeUs, unsigned* late); /* vita_audio.c */
unsigned portVitaAudioPeak(void);
int portVitaAudioRefused(void);
void portVitaTimes(unsigned frames); /* vita_times.c */
void portVitaMenuStart(void); /* vita_menu.c */
int portVitaMenuPad(unsigned buttons);

unsigned portDrawnCount(void); /* undrawn_pc.c */
extern unsigned gPosePlans[4], gPartsSent, gMapBatches[4]; /* animdrv.c, mapdrv.c */
extern unsigned int gPoseKeeps[3], gPaperKept[2]; /* animdrv.c */
extern unsigned gShadowBatches[2], gCrowdBatches[2]; /* shadowdrv.c, extdrv.c */
unsigned aurora_ttyd_xf_skipped(void);
void aurora_vita_light_quad_stats(unsigned* out3); /* of the native draws: the whole program, the small one, with its test */
extern unsigned aurora_ttyd_texture_writes;
void aurora_ttyd_merged_stats(unsigned* whole_parts);
extern unsigned gRemembered[3];
void GXTtydRememberStats(unsigned* kept_made_not_alike);
void aurora_ttyd_solid_stats(unsigned* with_a_test_without);
static int statusThread(SceSize size, void* arg) {
    static const char* const seqs[] = {"logo", "title", "game", "map change", "battle", "game over", "load"};
    unsigned last = 0, tick = 0, shown = 0;
    (void)size;
    (void)arg;
    for (;;) {
        const struct mallinfo mi = mallinfo();
        const unsigned now = sFrames, n = now - last, busy = sBusyUs, worst = sWorstUs;
        const int seq = now != 0 ? seqGetSeq() : -1;
        unsigned gxEnd = 0, gxWait = 0, drawn;
        portGxTimes(&gxEnd, &gxWait);
        sBusyUs = 0;
        sWorstUs = 0;
        last = now;
        {
            static unsigned lastDrawn;
            const unsigned d = portDrawnCount();
            drawn = d - lastDrawn;
            lastDrawn = d;
        }
        if (!sPicture) {
            line(1, 0xff60d0ffu, " Paper Mario: The Thousand-Year Door for the PS Vita");
            line(2, 0xffb0b0b0u, " Starting (the first picture can take a while). Log: " DATA "/ttyd.log");
            line(4, 0xffffffffu, " State: %s", sStage);
            line(5, 0xffffffffu, " Game frames: %u (%u in the last second)", now, n);
            line(6, 0xffffffffu, " Processor time per game frame: %u.%02u ms, the longest %u.%02u ms", n ? busy / n / 1000 : 0,
                 n ? busy / n % 1000 / 10 : 0, worst / 1000, worst % 1000 / 10);
            line(7, 0xffffffffu, " Sequence: %d (%s)", seq, seq >= 0 && seq < (int)(sizeof seqs / sizeof seqs[0]) ? seqs[seq] : "-");
            line(8, 0xffffffffu, " Memory: %u KB in use of %u KB", (unsigned)mi.uordblks / 1024, _newlib_heap_size_user / 1024);
            line(10, 0xffb0b0b0u, " The buttons reach the game. Start + Select + L + R closes it.");
        } else if (sFb != NULL && now > 120) { /* (shown no more) */
            sFb = NULL;
            sceKernelFreeMemBlock(sFbBlock);
        }
        shown += n;
        if (++tick % 5 == 0) {
            char report[640];
            unsigned make = 0, late = 0;
            int refused;
            portGxReport(report, sizeof report, shown);
            portVitaAudioTimes(&make, &late);
            printf("[vita] %s; sound %u us a second, late %u, loudest %u\n", report, make / 5, late, portVitaAudioPeak());
            if ((refused = portVitaAudioRefused()) != 0) {
                printf("[audio] the console refuses the sound: 0x%08x\n", refused);
            }
            unsigned merged[2], programs[3];
            static unsigned written;
            const unsigned writes = aurora_ttyd_texture_writes - written;
            written += writes;
            aurora_vita_light_quad_stats(programs);
            aurora_ttyd_merged_stats(merged);
            portGxNativeReport(report, sizeof report, shown);
            printf("[vita] %s; walks %u kept %u made, parts %u (%u sent whole) and %u outside; map batches %u (%u of one mesh) of %u parts, drawn %u times whole and %u part by part; shadows %u in %u rounds; crowd %u in %u; %u registers not repeated; programs %u whole, %u small, %u with a test; textures looked at after %u writes\n", report, gPosePlans[0] / (shown ? shown : 1), gPosePlans[1] / (shown ? shown : 1),
                   gPosePlans[2] / (shown ? shown : 1), gPartsSent / (shown ? shown : 1), gPosePlans[3] / (shown ? shown : 1),
                   gMapBatches[0] / (shown ? shown : 1), gMapBatches[2] / (shown ? shown : 1), gMapBatches[1] / (shown ? shown : 1),
                   merged[0] / (shown ? shown : 1), merged[1] / (shown ? shown : 1),
                   gShadowBatches[0] / (shown ? shown : 1), gShadowBatches[1] / (shown ? shown : 1),
                   gCrowdBatches[0] / (shown ? shown : 1), gCrowdBatches[1] / (shown ? shown : 1), aurora_ttyd_xf_skipped() / (shown ? shown : 1), programs[0] / (shown ? shown : 1), programs[1] / (shown ? shown : 1), programs[2] / (shown ? shown : 1), writes);
            {
                unsigned r[4];
                const unsigned d = shown ? shown : 1;
                GXTtydRememberStats(r);
                printf("[vita] map draws remembered: %u a frame from what is kept, %u as always; kept %u anew, %u not possible", gRemembered[0] / d, gRemembered[2] / d, r[1], r[2]);
                aurora_ttyd_solid_stats(r);
                printf("; %u draws of characters with a test, %u with none; %u parts of characters from what is kept (%u stages, %u kept anew); paper captures %u measured, %u known\n", r[0] / d, r[1] / d,
                       gPoseKeeps[0] / d, gPoseKeeps[1] / d, gPoseKeeps[2], gPaperKept[0], gPaperKept[1]);
                gPoseKeeps[0] = gPoseKeeps[1] = gPoseKeeps[2] = gPaperKept[0] = gPaperKept[1] = 0;
                gRemembered[0] = gRemembered[1] = gRemembered[2] = 0;
            }
            gShadowBatches[0] = gShadowBatches[1] = gCrowdBatches[0] = gCrowdBatches[1] = 0;
            gPartsSent = gMapBatches[0] = gMapBatches[1] = gMapBatches[2] = 0;
            gPosePlans[0] = gPosePlans[1] = gPosePlans[2] = gPosePlans[3] = 0;
            {
                extern unsigned gPaceGiven;
                static unsigned given;
                if (gPaceGiven != given) {
                    printf("[vita] the game gave way to the screen %u times\n", gPaceGiven - given);
                    given = gPaceGiven;
                }
            }
            portVitaTimes(shown);
            shown = 0;
            printf("[vita] frame %u, %u a second (%u shown), %u us of processor per frame, longest %u us (end of the drawing %u, wait for the GPU %u), sequence %d, heap %u KB\n", now, n, drawn,
                   n ? busy / n : 0, worst, n ? gxEnd / n : 0, n ? gxWait / n : 0, seq, (unsigned)mi.uordblks / 1024);
            fflush(stdout);
        }
        sceKernelDelayThread(1000 * 1000);
    }
    return 0;
}

/* ------------------------------------------------------------- the controller (pad_pc.c) */
void portVitaReadPad(PADStatus* s) {
    static const struct { unsigned vita; unsigned short gc; } map[] = {
        {SCE_CTRL_CROSS, PAD_BUTTON_A}, {SCE_CTRL_CIRCLE, PAD_BUTTON_B}, {SCE_CTRL_SQUARE, PAD_BUTTON_X},
        {SCE_CTRL_TRIANGLE, PAD_BUTTON_Y}, {SCE_CTRL_START, PAD_BUTTON_START}, {SCE_CTRL_SELECT, PAD_TRIGGER_Z},
        {SCE_CTRL_UP, PAD_BUTTON_UP}, {SCE_CTRL_DOWN, PAD_BUTTON_DOWN}, {SCE_CTRL_LEFT, PAD_BUTTON_LEFT},
        {SCE_CTRL_RIGHT, PAD_BUTTON_RIGHT}, {SCE_CTRL_LTRIGGER, PAD_TRIGGER_L}, {SCE_CTRL_RTRIGGER, PAD_TRIGGER_R}};
    const unsigned quit = SCE_CTRL_START | SCE_CTRL_SELECT | SCE_CTRL_LTRIGGER | SCE_CTRL_RTRIGGER;
    SceCtrlData c;
    unsigned i;
    memset(&c, 0, sizeof c);
    c.lx = c.ly = c.rx = c.ry = 128;
    sceCtrlPeekBufferPositive(0, &c, 1);
    if ((c.buttons & quit) == quit) {
        printf("[vita] closed with the buttons\n");
        fflush(stdout);
        sceKernelDelayThread(300 * 1000); /* (the log's thread) */
        sceKernelExitProcess(0);
    }
    if (portVitaMenuPad(c.buttons)) {
        return; /* (the menu has the pad) */
    }
    for (i = 0; i < sizeof map / sizeof map[0]; i++) {
        if (c.buttons & map[i].vita) {
            s->button |= map[i].gc;
        }
    }
    s->stickX = (s8)(c.lx - 128);
    s->stickY = (s8)(127 - c.ly);
    s->substickX = (s8)(c.rx - 128);
    s->substickY = (s8)(127 - c.ry);
    s->triggerLeft = c.buttons & SCE_CTRL_LTRIGGER ? 255 : 0;
    s->triggerRight = c.buttons & SCE_CTRL_RTRIGGER ? 255 : 0;
}

/* ------------------------------------------------------------- the disc image: the .ciso, .iso or .gcm of the
 * folder that is this program's release (each release is a program of its own) */
static char sOther[7]; /* a disc of another release found instead */

static int discId(const char* path, char id[7]) {
    unsigned char head[9];
    FILE* f = fopen(path, "rb");
    int ok = 0;
    memset(id, 0, 7);
    if (f == NULL) {
        return 0;
    }
    if (fread(head, 1, sizeof head, f) == sizeof head) {
        if (memcmp(head, "CISO", 4) != 0) {
            memcpy(id, head, 6);
            ok = 1;
        } else if (head[8] != 0 && fseek(f, 0x8000, SEEK_SET) == 0) {
            ok = fread(id, 1, 6, f) == 6;
        }
    }
    fclose(f);
    return ok && memcmp(id, "G8M", 3) == 0;
}

static int findDisc(char* out, size_t size) {
    static const char* const kinds[] = {".ciso", ".iso", ".gcm"};
    DIR* d = opendir(DATA);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while ((e = readdir(d)) != NULL) {
        const size_t n = strlen(e->d_name);
        unsigned k;
        for (k = 0; k < sizeof kinds / sizeof kinds[0]; k++) {
            const size_t m = strlen(kinds[k]);
            char id[7];
            if (n <= m || strcasecmp(e->d_name + n - m, kinds[k]) != 0) {
                continue;
            }
            snprintf(out, size, DATA "/%s", e->d_name);
            if (!discId(out, id)) {
                printf("[vita] %s: not a disc of this game\n", out);
                continue;
            }
            printf("[vita] %s: %s\n", out, id);
            if (strcmp(id, PORT_GAME_ID) == 0) {
                closedir(d);
                return 1;
            }
            memcpy(sOther, id, sizeof sOther);
        }
    }
    closedir(d);
    return 0;
}

static const char* region(const char* id) {
    return id[3] == 'E' ? "American" : id[3] == 'P' ? "European" : id[3] == 'J' ? "Japanese" : "unknown";
}

/* What Paper Cut kept of its own beside the save (its achievements, albums, area maps, notes...: extras whose pages this
 * port does not have) is no longer written (port/src/common/file_pc.c): what earlier tests left is taken away. */
static void removeTree(const char* path) {
    char inside[384];
    struct dirent* e;
    DIR* d = opendir(path);
    if (d == NULL) {
        return;
    }
    while ((e = readdir(d)) != NULL) {
        snprintf(inside, sizeof inside, "%s/%s", path, e->d_name);
        if (remove(inside) != 0) {
            removeTree(inside);
        }
    }
    closedir(d);
    rmdir(path);
}

static void removeOldExtras(void) {
    static const char* const names[] = {"Achievements", "AreaMaps", "friends_private", "Recap", "Recipes", "ShopLedger", "Stats", "Stickers",
                                        "TattleCounts", "env.txt", "friends.txt", "guard_notes.txt"};
    char path[128];
    unsigned i;
    int n;
    for (i = 0; i < sizeof names / sizeof *names; i++) {
        snprintf(path, sizeof path, DATA "/%s", names[i]);
        if (remove(path) != 0) {
            removeTree(path);
        }
    }
    for (i = 0; i < 3; i++) {
        static const char* const versions[] = {"us", "eu", "jp"};
        for (n = 1; n <= 4; n++) {
            snprintf(path, sizeof path, DATA "/gameplus_%s_file%d.txt", versions[i], n);
            remove(path);
        }
        snprintf(path, sizeof path, DATA "/gameplus_%s_seen.txt", versions[i]);
        remove(path);
    }
    remove(DATA "/music/tracks.txt"); /* (the folder only if nothing of the player's is in it) */
    rmdir(DATA "/music");
}

static void stop(const char* what) {
    printf("[vita] %s\n", what);
    fflush(stdout);
    sStage = what;
    for (;;) {
        SceCtrlData c;
        sceCtrlPeekBufferPositive(0, &c, 1);
        if (c.buttons & SCE_CTRL_START) {
            sceKernelExitProcess(0);
        }
        sceKernelDelayThread(50 * 1000);
    }
}

int main(void) {
    static char disc[512];
    char* argv[3] = {(char*)"ttyd", disc, NULL};
    static char why[200];
    SceUID t;
    int rc;
    mkdir("ux0:data", 0777);
    mkdir(DATA, 0777);
    logStart();
    removeOldExtras();
    scePowerSetArmClockFrequency(444);
    scePowerSetBusClockFrequency(222);
    scePowerSetGpuClockFrequency(222);
    scePowerSetGpuXbarClockFrequency(166);
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
    screenInit();
    printf("[vita] Paper Mario TTYD for the PS Vita, test 25 (%s), main at %p\n", PORT_GAME_ID, (void*)main);
    t = sceKernelCreateThread("ttyd_status", statusThread, 0x10000100 + 10, 0x10000, 0, SCE_KERNEL_CPU_MASK_USER_2, NULL);
    if (t >= 0) {
        sceKernelStartThread(t, 0, NULL);
    }
    if (!findDisc(disc, sizeof disc)) {
        if (sOther[0] != '\0') {
            snprintf(why, sizeof why, "this program is for the %s disc (%s); the one in " DATA " is the %s one (%s). Start closes",
                     region(PORT_GAME_ID), PORT_GAME_ID, region(sOther), sOther);
            stop(why);
        }
        stop("no .ciso, .iso or .gcm of the game in " DATA " (Start closes)");
    }
    printf("[vita] disc image: %s\n", disc);
    setenv("TTYD_USER_DIR", DATA, 1);
    setenv("TTYD_TRACE", "1", 0);
    setenv("TTYD_NO_CRASH_HANDLER", "1", 0); /* the console writes its own dump */
    portVitaMenuStart();
    {
        SceIoStat st;
        if (sceIoGetstat("ur0:data/libshacccg.suprx", &st) < 0 && sceIoGetstat("ur0:data/external/libshacccg.suprx", &st) < 0) {
            stop("libshacccg.suprx is missing in ur0:data (the shader compiler: see the README). Start closes");
        }
    }
    sceIoMkdir(DATA "/shaders", 0777);
    /* closing while a shader compiles counted against it, and after three times it was never drawn */
    remove(DATA "/shaders/compiling.txt");
    remove(DATA "/shaders/failed403.txt");
    sStage = "reading the disc";
    sFrameStart = 0;
    sStage = "running";
    rc = ttyd_headless_main(2, argv);
    snprintf(why, sizeof why, "the game stopped (%d): see ttyd.log and ttyd-errors.log. Start closes", rc);
    stop(why);
    return 0;
}

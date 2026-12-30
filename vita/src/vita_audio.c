/* The sound: MusyX's software mixer (libs/musyx, hw_pc.c), made and played by a thread of its own on core 2. */
#include <arm_neon.h>
#include <math.h>
#include <psp2/audioout.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { QUANTUM = 160, GRAIN = 640, RATE = 32000 }; /* 5 ms and 20 ms of sound */
enum { TAPS = 64, OUT = GRAIN * 3 / 2, OUT_RATE = 48000 };

/* The game's 32 kHz to the console's 48, by exactly 3/2 (hw_pc.c's own filter: 64 taps a phase, Kaiser window): the
 * MAIN port takes only 48 kHz, and the BGM one, which takes 32, is the one the system can silence or give to another
 * program (test 22: the title's music was in the mix, as loud as it should be, and was not heard). */
static float sCoef[3][TAPS] __attribute__((aligned(16)));
static float sIn[2][TAPS + GRAIN] __attribute__((aligned(16)));

static double besselI0(double x) {
    double sum = 1.0, term = 1.0;
    int k;
    for (k = 1; k < 30; k++) {
        term *= (x / (2.0 * k)) * (x / (2.0 * k));
        sum += term;
    }
    return sum;
}

static void resampleInit(void) {
    const double fc = 15200.0 / RATE, beta = 9.0, half = TAPS / 2;
    int p, j;
    for (p = 0; p < 3; p++) {
        double sum = 0.0;
        for (j = 0; j < TAPS; j++) {
            const double d = (j - (TAPS / 2 - 1)) - p / 3.0;
            const double x = 3.14159265358979 * 2.0 * fc * d;
            const double w = d / half, kaiser = (w <= -1.0 || w >= 1.0) ? 0.0 : besselI0(beta * sqrt(1.0 - w * w)) / besselI0(beta);
            const double h = (d == 0.0 ? 1.0 : sin(x) / x) * kaiser;
            sCoef[p][j] = (float)h;
            sum += h;
        }
        for (j = 0; j < TAPS; j++) {
            sCoef[p][j] = (float)(sCoef[p][j] / sum);
        }
    }
}

/* in: GRAIN stereo frames at 32 kHz; out: OUT at 48 */
static void resample(const short* in, short* out) {
    int c, i, m, j;
    for (i = 0; i < GRAIN; i++) {
        sIn[0][TAPS + i] = in[i * 2];
        sIn[1][TAPS + i] = in[i * 2 + 1];
    }
    for (c = 0; c < 2; c++) {
        for (m = 0; m < OUT; m++) {
            const float* k = sCoef[m * 2 % 3];
            const float* x = sIn[c] + m * 2 / 3 + 1;
            float32x4_t a = vdupq_n_f32(0.0f), b = a;
            float32x2_t h;
            for (j = 0; j < TAPS; j += 8) {
                a = vmlaq_f32(a, vld1q_f32(x + j), vld1q_f32(k + j));
                b = vmlaq_f32(b, vld1q_f32(x + j + 4), vld1q_f32(k + j + 4));
            }
            a = vaddq_f32(a, b);
            h = vadd_f32(vget_low_f32(a), vget_high_f32(a));
            h = vpadd_f32(h, h);
            { /* (rounded, and held to 16 bits) */
                const int v = (int)(vget_lane_f32(h, 0) + 32768.5f);
                out[m * 2 + c] = (short)((v < 0 ? 0 : v > 65535 ? 65535 : v) - 32768);
            }
        }
        memmove(sIn[c], sIn[c] + GRAIN, TAPS * sizeof(float));
    }
}

void salPcRender(short* out, unsigned frames);
int salPcStarted(void);

static int sState; /* 0 not asked, 1 running, -1 none */
static volatile unsigned sMakeUs, sLate, sPeak;
static volatile int sRefused; /* the last error of the port, 0: none */
int portVitaAudioRefused(void) {
    const int e = sRefused;
    sRefused = 0;
    return e;
}

unsigned portVitaAudioPeak(void) { /* the loudest sample since the last look (0: silence) */
    const unsigned peak = sPeak;
    sPeak = 0;
    return peak;
}

void portVitaAudioTimes(unsigned* makeUs, unsigned* late) {
    *makeUs = sMakeUs;
    *late = sLate;
    sMakeUs = sLate = 0;
}

static int audioThread(SceSize size, void* arg) {
    static short buf[GRAIN * 2] __attribute__((aligned(64)));
    static short play[2][OUT * 2] __attribute__((aligned(64)));
    const int port = *(int*)arg;
    int which = 0, i;
    (void)size;
    for (;;) {
        const SceUInt64 from = sceKernelGetProcessTimeWide();
        unsigned us;
        for (i = 0; i < GRAIN / QUANTUM; i++) {
            salPcRender(buf + i * QUANTUM * 2, QUANTUM);
        }
        resample(buf, play[which]);
        us = (unsigned)(sceKernelGetProcessTimeWide() - from);
        {
            unsigned peak = sPeak;
            for (i = 0; i < GRAIN * 2; i += 7) {
                const int v = buf[i] < 0 ? -buf[i] : buf[i];
                peak = (unsigned)v > peak ? (unsigned)v : peak;
            }
            sPeak = peak;
        }
        sMakeUs += us;
        if (us > 20000) {
            sLate++;
        }
        i = sceAudioOutOutput(port, play[which]); /* (waits for the one before) */
        if (i < 0) {
            sRefused = i;
            sceKernelDelayThread(20000);
        }
        which ^= 1;
    }
    return 0;
}

/* called once a frame by the mixer's pump: true when the sound is this thread's */
int portVitaAudio(void) {
    if (sState == 0) {
        int port, volume[2] = {SCE_AUDIO_VOLUME_0DB, SCE_AUDIO_VOLUME_0DB};
        SceUID t;
        sState = -1;
        if (getenv("TTYD_NO_SOUND") != NULL) {
            return 0;
        }
        port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, OUT, OUT_RATE, SCE_AUDIO_OUT_MODE_STEREO);
        if (port < 0) {
            printf("[audio] no sound: the port did not open (0x%08x)\n", port);
            return 0;
        }
        sceAudioOutSetVolume(port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, volume);
        resampleInit();
        t = sceKernelCreateThread("ttyd_audio", audioThread, 0x10000100 - 24, 0x40000, 0, SCE_KERNEL_CPU_MASK_USER_2, NULL);
        if (t < 0) {
            printf("[audio] no sound: no thread (0x%08x)\n", t);
            sceAudioOutReleasePort(port);
            return 0;
        }
        sceKernelStartThread(t, sizeof port, &port);
        printf("[audio] playing at %d Hz, made at %d\n", OUT_RATE, RATE);
        sState = 1;
    }
    return sState > 0;
}

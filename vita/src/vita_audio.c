/* The sound: MusyX's software mixer (libs/musyx, hw_pc.c), made and played by a thread of its own on core 2. */
#include <psp2/audioout.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { QUANTUM = 160, GRAIN = 640, RATE = 32000 }; /* 5 ms and 20 ms of sound */

void salPcRender(short* out, unsigned frames);
int salPcStarted(void);

static int sState; /* 0 not asked, 1 running, -1 none */
static volatile unsigned sMakeUs, sLate, sPeak;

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
    static short buf[2][GRAIN * 2] __attribute__((aligned(64)));
    const int port = *(int*)arg;
    int which = 0, i;
    (void)size;
    for (;;) {
        const SceUInt64 from = sceKernelGetProcessTimeWide();
        unsigned us;
        for (i = 0; i < GRAIN / QUANTUM; i++) {
            salPcRender(buf[which] + i * QUANTUM * 2, QUANTUM);
        }
        us = (unsigned)(sceKernelGetProcessTimeWide() - from);
        {
            unsigned peak = sPeak;
            for (i = 0; i < GRAIN * 2; i += 7) {
                const int v = buf[which][i] < 0 ? -buf[which][i] : buf[which][i];
                peak = (unsigned)v > peak ? (unsigned)v : peak;
            }
            sPeak = peak;
        }
        sMakeUs += us;
        if (us > 20000) {
            sLate++;
        }
        sceAudioOutOutput(port, buf[which]); /* (waits for the one before) */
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
        port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM, GRAIN, RATE, SCE_AUDIO_OUT_MODE_STEREO);
        if (port < 0) {
            printf("[audio] no sound: the port did not open (0x%08x)\n", port);
            return 0;
        }
        sceAudioOutSetVolume(port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, volume);
        t = sceKernelCreateThread("ttyd_audio", audioThread, 0x10000100 - 24, 0x40000, 0, SCE_KERNEL_CPU_MASK_USER_2, NULL);
        if (t < 0) {
            printf("[audio] no sound: no thread (0x%08x)\n", t);
            sceAudioOutReleasePort(port);
            return 0;
        }
        sceKernelStartThread(t, sizeof port, &port);
        printf("[audio] playing at %d Hz\n", RATE);
        sState = 1;
    }
    return sState > 0;
}

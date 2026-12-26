/* Forced in front of every source of the Vita build: the few POSIX names newlib leaves out. */
#ifndef TTYD_VITA_COMPAT_H
#define TTYD_VITA_COMPAT_H
#if !defined(__ASSEMBLER__)
#include <signal.h>
/* No signals: the console writes a crash dump itself (ux0:data/psp2core-*). The handlers compile and are never called. */
#ifndef SA_SIGINFO
#define SA_SIGINFO 0
#define SA_ONSTACK 0
#define SA_RESTART 0
#define si_addr si_value.sival_ptr
struct ttyd_vita_sigaction {
    void (*sa_handler)(int);
    void (*sa_sigaction)(int, siginfo_t*, void*);
    sigset_t sa_mask;
    int sa_flags;
};
static inline int ttyd_vita_sigaction(int sig, const struct ttyd_vita_sigaction* in, struct ttyd_vita_sigaction* out) {
    (void)sig;
    (void)in;
    (void)out;
    return -1;
}
#define sigaction ttyd_vita_sigaction
#endif
#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif
#endif
#endif

/* The Vita has no dynamic loader for a program's own use: every lookup fails. */
#ifndef TTYD_VITA_DLFCN_H
#define TTYD_VITA_DLFCN_H
#include <stddef.h>
#define RTLD_LAZY 1
#define RTLD_NOW 2
#define RTLD_LOCAL 0
#define RTLD_GLOBAL 4
#define RTLD_DEFAULT ((void*)0)
typedef struct {
    const char* dli_fname;
    void* dli_fbase;
    const char* dli_sname;
    void* dli_saddr;
} Dl_info;
static inline void* dlopen(const char* p, int f) { (void)p; (void)f; return NULL; }
static inline void* dlsym(void* h, const char* n) { (void)h; (void)n; return NULL; }
static inline int dlclose(void* h) { (void)h; return 0; }
static inline char* dlerror(void) { return (char*)"no dynamic loading on the Vita"; }
static inline int dladdr(const void* a, Dl_info* i) { (void)a; (void)i; return 0; }
#endif

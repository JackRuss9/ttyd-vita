// PC (OpenGL) build of the tww-vita renderer: what its Vita-only parts define.
#pragma once
#define TTYD_PC_N2D 1
#ifdef __cplusplus
#include <atomic>
#include <cstdint>
#include "/home/claude/ttyd/gxw/mh3-wii/aurora-main/lib/gx/vita_zones.hpp"
namespace aurora::gx {
inline int g_vitaWorkerProf = 0, g_vitaShaderTest = 0, g_vitaFogPerVertex = 0, g_vitaFog = 0;
namespace fifo { inline uint64_t sDrainCalls = 0; }
}
inline unsigned long long sceKernelGetProcessTimeWide() { return 0; }
inline void vita_vprof_token(int, unsigned long long) {}
namespace aurora::gx::fifo { inline std::atomic<uint32_t> s_nativeXfTokens{0}; }
#define shortTev false
#define aurora_vita_indirect_lod 0
#endif

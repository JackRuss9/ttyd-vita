# The picture: tww-vita's renderer, built apart (TTYD_GX_AURORA_BUILD: its build folder), and its shader compiler.
set(_g ${TTYD_GX_AURORA_BUILD})
target_link_directories(ttyd PRIVATE ${TTYD_VITASHARK}/lib)
target_link_options(ttyd PRIVATE -Wl,--defsym=__sce_headroom=0x4000 -Wl,-u,pthread_once -Wl,-u,pthread_cond_wait
    -Wl,-u,pthread_cond_timedwait -Wl,-u,pthread_cond_signal -Wl,-u,pthread_cond_broadcast -Wl,-u,pthread_cond_destroy)
target_link_libraries(ttyd PRIVATE -Wl,--start-group
    ${_g}/libaurora_gx.a ${_g}/libaurora_core.a ${CMAKE_BINARY_DIR}/libaurora_vi_named.a ${_g}/extern/libimgui.a
    ${_g}/_deps/fmt-build/libfmt.a ${_g}/_deps/freetype-build/libfreetype.a ${_g}/_deps/png-build/liblibpng16_static.a
    ${_g}/_deps/sdl-build/libSDL3.a ${_g}/_deps/xxhash-build/libxxhash.a ${_g}/_deps/zlib-build/libz.a
    ${_g}/_deps/zstd-build/lib/libzstd.a
    vitashark SceShaccCgExt SceShaccCg_stub_weak taihen_stub SceGxm_stub SceDisplay_stub SceCtrl_stub SceAppMgr_stub
    SceAppUtil_stub SceAudio_stub SceAudioIn_stub SceSysmodule_stub SceRazorHud_stub_weak SceIofilemgr_stub
    SceCommonDialog_stub SceTouch_stub SceHid_stub SceMotion_stub ScePower_stub SceProcessmgr_stub SceCamera_stub
    SceKernelModulemgr_stub -Wl,--end-group)

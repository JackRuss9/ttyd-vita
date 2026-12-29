# The Vita program around the game: Paper Cut's CMakeLists.txt includes this at its end when TTYD_VITA_DIR is set.
set(_v ${TTYD_VITA_DIR})
target_sources(ttyd PRIVATE ${_v}/src/vita_main.c ${_v}/src/vita_audio.c ${_v}/src/vita_menu.c ${_v}/src/vita_times.c ${_v}/src/vita_math.c)
set_source_files_properties(${_v}/src/vita_main.c TARGET_DIRECTORY ttyd PROPERTIES
    COMPILE_DEFINITIONS "PORT_GAME_ID=\"${TTYD_VERSION}\"" INCLUDE_DIRECTORIES ${_v}/src)
set_property(SOURCE ${CMAKE_SOURCE_DIR}/port/src/headless/main_headless.c APPEND PROPERTY COMPILE_DEFINITIONS
    main=ttyd_headless_main)
# pthread_cancel: libstdc++ takes a program without it for one without threads (a weak reference, which does not
# bring it in from libpthread.a), and std::thread throws.
target_link_options(ttyd PRIVATE -Wl,-T,${CMAKE_CURRENT_LIST_DIR}/ttyd.x -Wl,-u,pthread_cancel -Wl,-q -Wl,--gc-sections -Wl,-z,nocopyreloc -Wl,--wrap=pthread_create)
foreach(_f marioStMain marioStDisp animMain battleMain camMain mapMain hitMain evtmgrMain mapDisp marioMain mobjMain npcMain
        fadeMain lightMain itemMain caseMain iconMain extMain winMain statusWinMain effMain shadowMain windowMain portGxFrameEnd
        portGxFrameBegin portGxDrain animPoseDrawMtx hitCheckVecFilter GXCallDisplayList GXLoadTexObj portGxMesh portGxSettle animPoseMain)
    target_link_options(ttyd PRIVATE -Wl,--wrap=${_f}) # vita_times.c
endforeach()
target_link_libraries(ttyd PRIVATE SceDisplay_stub SceCtrl_stub ScePower_stub SceNet_stub SceNetCtl_stub SceRtc_stub
    SceSysmem_stub SceAudio_stub SceKernelThreadMgr_stub SceProcessmgr_stub SceIofilemgr_stub pthread m)
if(TARGET headless_mtx) # vita_math.c has these instead
    foreach(_f PSVECSquareMag PSVECMag PSVECSquareDistance PSVECDistance PSVECNormalize C_MTXConcat C_MTXCopy C_MTXMultVec C_MTXMultVecArray)
        target_compile_definitions(headless_mtx PRIVATE ${_f}=aurora_${_f})
    endforeach()
endif()
if(TTYD_GX_AURORA_DIR)
    include(${_v}/cmake/gx-vita.cmake)
endif()
set(_out ${CMAKE_BINARY_DIR}/ttyd-vita)
set(_art ${_v}/livearea-default)
if(TTYD_VERSION STREQUAL "G8MP01")
    set(_id TTYD00EUR)
elseif(TTYD_VERSION STREQUAL "G8ME01")
    set(_id TTYD00USA)
else()
    set(_id TTYD00JPN)
endif()
add_custom_command(OUTPUT ${_out}.vpk
    COMMAND ${VITASDK}/bin/vita-elf-create $<TARGET_FILE:ttyd> ${_out}.velf
    COMMAND ${VITASDK}/bin/vita-make-fself -c ${_out}.velf ${_out}.self
    COMMAND ${VITASDK}/bin/vita-mksfoex -s TITLE_ID=${_id} -s APP_VER=00.21 -d ATTRIBUTE2=12
        "Paper Mario TTYD" ${_out}.sfo
    COMMAND ${VITASDK}/bin/vita-pack-vpk -s ${_out}.sfo -b ${_out}.self
        -a ${_v}/shader-bank/cache.pack=shader-bank/cache.pack -a ${_v}/shader-bank/glsl.index=shader-bank/glsl.index
        -a ${_art}/icon0.png=sce_sys/icon0.png -a ${_art}/bg.png=sce_sys/livearea/contents/bg.png
        -a ${_art}/startup.png=sce_sys/livearea/contents/startup.png
        -a ${_art}/template.xml=sce_sys/livearea/contents/template.xml ${_out}.vpk
    DEPENDS ttyd VERBATIM)
add_custom_target(vpk DEPENDS ${_out}.vpk)

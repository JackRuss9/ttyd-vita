# gx_aurora.cpp, against Aurora's own headers and none of the game's
add_library(ttyd_gx STATIC ${TTYD_VITA_DIR}/gx/gx_aurora.cpp)
target_include_directories(ttyd_gx PRIVATE ${TTYD_GX_AURORA_DIR}/include ${TTYD_VITA_DIR}/gx)
target_compile_features(ttyd_gx PRIVATE cxx_std_20)
target_link_libraries(ttyd PRIVATE ttyd_gx)
# Aurora's VI, only for the picture's size: the frames are the headless platform's (its VI* renamed)
add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/libaurora_vi_named.a
    COMMAND sh -c "${CMAKE_NM} --defined-only -g ${TTYD_GX_AURORA_BUILD}/libaurora_vi.a | awk '$3 ~ /^VI/ {print $3, \"aurora_\" $3}' > vi_names.txt"
    COMMAND ${CMAKE_OBJCOPY} --redefine-syms=vi_names.txt ${TTYD_GX_AURORA_BUILD}/libaurora_vi.a libaurora_vi_named.a
    DEPENDS ${TTYD_GX_AURORA_BUILD}/libaurora_vi.a WORKING_DIRECTORY ${CMAKE_BINARY_DIR} VERBATIM)
add_custom_target(aurora_vi_named DEPENDS ${CMAKE_BINARY_DIR}/libaurora_vi_named.a)
add_dependencies(ttyd aurora_vi_named)

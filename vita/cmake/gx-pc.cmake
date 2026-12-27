# The same picture on a PC (Aurora's OpenGL ES backend), to look at it there: -DTTYD_GX_AURORA_BUILD=<Aurora's build folder>
set(_g ${TTYD_GX_AURORA_BUILD})
file(GLOB_RECURSE _dep ${_g}/_deps/*.a ${_g}/extern/*.a)
list(FILTER _dep EXCLUDE REGEX "gtest|gmock|SDL3_test")
target_link_libraries(ttyd PRIVATE -Wl,--start-group ${_g}/libaurora_gx.a ${_g}/libaurora_core.a ${CMAKE_BINARY_DIR}/libaurora_vi_named.a ${_dep}
    -Wl,--end-group sqlite3 png freetype z EGL GLESv2 dl pthread m)

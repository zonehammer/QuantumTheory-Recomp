# ---------------------------------------------------------------------------
# QtPPC: the recompiled game code (generated/ppc), compiled as one static lib.
# ---------------------------------------------------------------------------
file(GLOB QT_PPC_SOURCES CONFIGURE_DEPENDS ${QT_GENERATED_DIR}/ppc_recomp.*.cpp)
add_library(QtPPC STATIC ${QT_PPC_SOURCES} ${QT_GENERATED_DIR}/ppc_func_mapping.cpp)

target_include_directories(QtPPC PUBLIC
    ${QT_GENERATED_DIR}
    ${XR_DIR}/thirdparty/simde
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Every generated file sees our hooks first (timebase, checked indirect calls).
set(QT_HOOKS_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/include/qt_ppc_hooks.h)

if(MSVC) # clang-cl
    target_compile_options(QtPPC PUBLIC /FI${QT_HOOKS_HEADER} -msse4.1)
    # Always optimise the generated code: unoptimised it uses enormous stack frames.
    target_compile_options(QtPPC PRIVATE /W0 /O2 /clang:-fno-strict-aliasing)
else()
    target_compile_options(QtPPC PUBLIC "SHELL:-include \"${QT_HOOKS_HEADER}\"" -msse4.1)
    target_compile_options(QtPPC PRIVATE -w -O2 -fno-strict-aliasing)
endif()

# The 113k-line declarations header is included by all ~440 files.
target_precompile_headers(QtPPC PRIVATE ${QT_GENERATED_DIR}/ppc_recomp_shared.h)

# ---------------------------------------------------------------------------
# QTRecomp: the host program
# ---------------------------------------------------------------------------
find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_package(Threads REQUIRED)

file(GLOB_RECURSE QT_RUNTIME_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h)
file(GLOB_RECURSE QT_KERNEL_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/kernel/*.cpp)

# Logging stubs for every import not implemented under src/kernel.
set(QT_STUBS_CPP ${CMAKE_CURRENT_BINARY_DIR}/import_stubs.cpp)
add_custom_command(
    OUTPUT ${QT_STUBS_CPP}
    COMMAND Python3::Interpreter ${QT_ROOT}/tools/gen_import_stubs.py
            ${QT_GENERATED_DIR}/ppc_recomp_shared.h
            ${CMAKE_CURRENT_SOURCE_DIR}/src/kernel
            ${QT_STUBS_CPP}
    DEPENDS ${QT_ROOT}/tools/gen_import_stubs.py ${QT_GENERATED_DIR}/ppc_recomp_shared.h ${QT_KERNEL_SOURCES}
    COMMENT "Generating import stubs")

# The renderer bridge is compiled with Xenia's settings (C++17, its include paths).
list(FILTER QT_RUNTIME_SOURCES EXCLUDE REGEX "/src/(gpu/xenia_bridge|apu/xenia_apu_bridge)\\.cpp$")
if(QT_RENDERER)
    add_library(FrRenderer STATIC ${CMAKE_CURRENT_SOURCE_DIR}/src/gpu/xenia_bridge.cpp
                            ${CMAKE_CURRENT_SOURCE_DIR}/src/apu/xenia_apu_bridge.cpp)
    xe_target(FrRenderer)
    target_include_directories(FrRenderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${XE_TP}/stb ${QT_VERSION_INCLUDE})
    target_link_libraries(FrRenderer PUBLIC xe_gpu xe_apu)
    if(WIN32)
        target_link_libraries(FrRenderer PUBLIC xe_gpu_d3d12 dxguid)
        target_compile_definitions(FrRenderer PRIVATE QT_HAVE_D3D12=1)
    endif()
else()
    add_library(FrRenderer STATIC ${CMAKE_CURRENT_SOURCE_DIR}/renderer_stub/renderer_stub.cpp
                            ${CMAKE_CURRENT_SOURCE_DIR}/renderer_stub/apu_stub.cpp)
    target_include_directories(FrRenderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
endif()

add_executable(QTRecomp ${QT_RUNTIME_SOURCES} ${QT_STUBS_CPP})
if(WIN32)
    # The game's icon (launcher/game.ico): the exe and its window (Xenia loads MAINICON).
    target_sources(QTRecomp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/qtrecomp.rc)
    set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/qtrecomp.rc PROPERTIES
                                OBJECT_DEPENDS "${CMAKE_SOURCE_DIR}/launcher/game.ico;${CMAKE_SOURCE_DIR}/launcher/versioninfo.rc")
endif()
# XenonUtils headers come via the XenonUtils link (after QtPPC, so the generated
# ppc_context.h wins over the template of the same name).
target_include_directories(QTRecomp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${XR_DIR}/thirdparty/TinySHA1 ${QT_VERSION_INCLUDE})
target_link_libraries(QTRecomp PRIVATE QtPPC FrRenderer XenonUtils Threads::Threads)
if(QT_HAVE_SDL)
    target_link_libraries(QTRecomp PRIVATE SDL2::SDL2-static)
    target_compile_definitions(QTRecomp PRIVATE QT_HAVE_SDL=1)
endif()

if(WIN32)
    target_compile_definitions(QTRecomp PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
    if(MINGW)
        target_link_libraries(QTRecomp PRIVATE xinput1_4 winmm dxgi mfplat mfreadwrite mfuuid ole32)
        # Guest code recurses deeply; give the main thread a big stack too.
        # The map file lets tools/resolve_profile.py name profiled addresses.
        target_link_options(QTRecomp PRIVATE -Wl,--stack,16777216 -Wl,-Map=$<TARGET_FILE_DIR:QTRecomp>/QTRecomp.map)
        # A windowed app (no console window); main() stays the entry point.
        target_link_options(QTRecomp PRIVATE -Wl,--subsystem,windows)
        # Release builds drop the symbol/debug sections (the .map above keeps the names for
        # tools/resolve_profile.py); smaller exe, fewer antivirus false positives.
        target_link_options(QTRecomp PRIVATE $<$<CONFIG:Release>:-s>)
    else()
        target_link_libraries(QTRecomp PRIVATE xinput winmm dxgi mfplat mfreadwrite mfuuid ole32)
        target_link_options(QTRecomp PRIVATE /MAP:$<TARGET_FILE_DIR:QTRecomp>/QTRecomp.map /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
    endif()
endif()
if(MSVC)
    target_compile_options(QTRecomp PRIVATE /clang:-fno-strict-aliasing -Wno-unused-parameter)
    # Guest code recurses deeply; give the main thread a big stack too.
    target_link_options(QTRecomp PRIVATE /STACK:16777216)
else()
    target_compile_options(QTRecomp PRIVATE -fno-strict-aliasing -Wall -Wno-unused-parameter -Wno-unused-function)
endif()

# HD replacements for the game's button icons (assets/hd_textures, see prompts.cpp).
if(EXISTS ${CMAKE_SOURCE_DIR}/assets/hd_textures)
    add_custom_command(TARGET QTRecomp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets/hd_textures
                $<TARGET_FILE_DIR:QTRecomp>/hd_textures)
endif()

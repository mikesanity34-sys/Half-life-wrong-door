cmake_minimum_required(VERSION 3.22.1)
project(WrongDoorAndroid LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(USE_STATIC_FREEVGUI ON)

if(NOT ANDROID OR NOT ANDROID_ABI STREQUAL "arm64-v8a")
    message(FATAL_ERROR "This port is configured for Android arm64-v8a only")
endif()

# The SDK contains legacy Visual Studio 6 project files. Read their SOURCE
# entries to retain the mod's actual custom source selection on Android.
function(read_legacy_sources project_file output_var)
    file(STRINGS "${project_file}" source_lines
        REGEX "^SOURCE=.*\\.(cpp|c)$")
    get_filename_component(project_dir "${project_file}" DIRECTORY)
    set(source_files)
    foreach(line IN LISTS source_lines)
        string(REGEX REPLACE "^SOURCE=" "" source "${line}")
        string(REPLACE "\\" "/" source "${source}")
        get_filename_component(source_abs "${source}" ABSOLUTE
            BASE_DIR "${project_dir}")
        if(NOT EXISTS "${source_abs}")
            message(FATAL_ERROR "SDK project references missing source: ${source_abs}")
        endif()
        list(APPEND source_files "${source_abs}")
    endforeach()
    if(NOT source_files)
        message(FATAL_ERROR "No compilable sources found in ${project_file}")
    endif()
    set(${output_var} "${source_files}" PARENT_SCOPE)
endfunction()

# FreeVGUI replaces the SDK's unavailable prebuilt Windows-only vgui.lib.
add_subdirectory(freevgui)
if(NOT TARGET vgui)
    message(FATAL_ERROR "FreeVGUI target was not created")
endif()

read_legacy_sources("${CMAKE_CURRENT_SOURCE_DIR}/cl_dll/cl_dll.dsp" WRONG_DOOR_CLIENT_SOURCES)
read_legacy_sources("${CMAKE_CURRENT_SOURCE_DIR}/dlls/hl.dsp" WRONG_DOOR_SERVER_SOURCES)

add_library(client SHARED ${WRONG_DOOR_CLIENT_SOURCES})
target_include_directories(client PRIVATE
    cl_dll
    dlls
    dlls/wpn_shared
    common
    engine
    pm_shared
    game_shared
    network
    utils/vgui/include
)
target_compile_definitions(client PRIVATE
    CLIENT_DLL
    CLIENT_WEAPONS
    stricmp=strcasecmp
    strnicmp=strncasecmp
    _stricmp=strcasecmp
    _strnicmp=strncasecmp
    _vsnprintf=vsnprintf
    _cdecl=
    __cdecl=
    dllexport=
)
target_link_libraries(client PRIVATE vgui log android dl m)
set_target_properties(client PROPERTIES OUTPUT_NAME "client_android_arm64")

add_library(hl SHARED ${WRONG_DOOR_SERVER_SOURCES})
target_include_directories(hl PRIVATE
    dlls
    dlls/wpn_shared
    common
    engine
    pm_shared
    game_shared
    network
)
target_compile_definitions(hl PRIVATE
    QUIVER
    VOXEL
    QUAKE2
    VALVE_DLL
    CLIENT_WEAPONS
    stricmp=strcasecmp
    strnicmp=strncasecmp
    _stricmp=strcasecmp
    _strnicmp=strncasecmp
    _vsnprintf=vsnprintf
)
target_link_libraries(hl PRIVATE log android dl m)
set_target_properties(hl PROPERTIES OUTPUT_NAME "hl_android_arm64")

message(STATUS "Wrong Door client translation units: ${WRONG_DOOR_CLIENT_SOURCES}")
message(STATUS "Wrong Door server translation units: ${WRONG_DOOR_SERVER_SOURCES}")target_compile_options(client PRIVATE
    "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/utils/vgui/include/android_vgui_compat.h"
)
target_include_directories(client PRIVATE
    cl_dll
    dlls
    dlls/wpn_shared
    common
    engine
    pm_shared
    game_shared
    network
    utils/vgui/include
)
target_compile_definitions(client PRIVATE
    CLIENT_DLL
    CLIENT_WEAPONS
    stricmp=strcasecmp
    strnicmp=strncasecmp
    _stricmp=strcasecmp
    _strnicmp=strncasecmp
    _vsnprintf=vsnprintf
    _cdecl=
    __cdecl=
    dllexport=
)
target_link_libraries(client PRIVATE vgui log android dl m)
set_target_properties(client PROPERTIES OUTPUT_NAME "client_android_arm64")

add_library(hl SHARED ${WRONG_DOOR_SERVER_SOURCES})
target_include_directories(hl PRIVATE
    dlls
    dlls/wpn_shared
    common
    engine
    pm_shared
    game_shared
    network
)
target_compile_definitions(hl PRIVATE
    QUIVER
    VOXEL
    QUAKE2
    VALVE_DLL
    CLIENT_WEAPONS
    stricmp=strcasecmp
    strnicmp=strncasecmp
    _stricmp=strcasecmp
    _strnicmp=strncasecmp
    _vsnprintf=vsnprintf
)
target_link_libraries(hl PRIVATE log android dl m)
set_target_properties(hl PROPERTIES OUTPUT_NAME "hl_android_arm64")

message(STATUS "Wrong Door client translation units: ${WRONG_DOOR_CLIENT_SOURCES}")
message(STATUS "Wrong Door server translation units: ${WRONG_DOOR_SERVER_SOURCES}")

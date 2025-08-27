cmake_minimum_required(VERSION 4.0)

set(PROGRAM_VERSION "0.0.1")

set(CMAKE_CXX_STANDARD 20)
set(CPM_VERSION 0.42.0)

if (NOT EXISTS ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)
    message(STATUS "Downloading CPM.cmake")
    file(
            DOWNLOAD
            https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_VERSION}/CPM.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake
    )
endif()

include(${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)

project(NyaTrackers DESCRIPTION "Trackers system for NyaTrackers")

option(VERBOSE "Verbose mode" OFF)
if (VERBOSE)
    message(STATUS "Verbose mode enabled")
    add_definitions(-DVERBOSE)
endif()

option(ENABLE_PROFILING "Enable profiling" OFF)
add_definitions(-DLIBCONFIG_STATIC)

add_executable(NyaTrackers main.cpp)

target_compile_definitions(NyaTrackers PUBLIC ENGINE_VERSION="\"${PROGRAM_VERSION}\"")

include(CPack)

if (ENABLE_PROFILING)
    # Add Tracy package
    CPMAddPackage(
            NAME tracy
            GIT_REPOSITORY https://github.com/wolfpld/tracy.git
            GIT_TAG v0.11.1
    )

    # Include directories and link libraries
    target_include_directories(NyaTrackers PUBLIC ${tracy_SOURCE_DIR}/public/tracy)

    # Lier Tracy à game_engine
    target_link_libraries(NyaTrackers PUBLIC TracyClient)

    add_definitions(-DTRACY_ENABLE)
endif()

#message(STATUS "Installing libconfig++")
#
## Add libconfig package
#CPMAddPackage(
#        NAME libconfig
#        GIT_REPOSITORY https://github.com/hyperrealm/libconfig.git
#        GIT_TAG "v1.8.1"
#        OPTIONS
#        "BUILD_SHARED_LIB0 OFF"
#        "BUILD_EXAMPLES OFF"
#        "BUILD_TESTS OFF"
#        "LIBCONFIG_STATIC ON"
#)

# Add OpenVR package
CPMAddPackage(
        NAME OpenVRSDK
        GIT_REPOSITORY https://github.com/ValveSoftware/openvr.git
        GIT_TAG "v2.12.14"
        DOWNLOAD_ONLY YES # don’t try to add as CMake project
)

message(STATUS "Installing display manager")

# Add raylib and raylib-cpp packages
CPMAddPackage(
        NAME raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
)

CPMAddPackage(
        NAME raylib-cpp
        GIT_REPOSITORY https://github.com/RobLoach/raylib-cpp.git
        GIT_TAG v5.5.0
        #            OPTIONS "CMAKE_BUILD_TYPE=Release"
)

# Create an imported target for OpenVR
add_library(OpenVR::OpenVRSDK UNKNOWN IMPORTED)

# Headers
set_target_properties(OpenVR::OpenVRSDK PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${OpenVRSDK_SOURCE_DIR}/headers"
)

# Platform-specific library
if (WIN32)
    set_target_properties(OpenVR::OpenVRSDK PROPERTIES
            IMPORTED_LOCATION "${OpenVRSDK_SOURCE_DIR}/lib/win64/openvr_api.lib"
    )
elseif(UNIX AND NOT APPLE)
    set_target_properties(OpenVR::OpenVRSDK PROPERTIES
            IMPORTED_LOCATION "${OpenVRSDK_SOURCE_DIR}/lib/linux64/libopenvr_api.so"
    )
elseif(APPLE)
    set_target_properties(OpenVR::OpenVRSDK PROPERTIES
            IMPORTED_LOCATION "${OpenVRSDK_SOURCE_DIR}/lib/osx/libopenvr_api.dylib"
    )
endif()

# Link it to your program
# Include directories and link libraries
target_include_directories(NyaTrackers PUBLIC ${raylib_SOURCE_DIR}/src/external ${raylib-cpp_SOURCE_DIR}/include ${raylib_SOURCE_DIR}/src)
target_link_libraries(NyaTrackers PUBLIC raylib)

target_include_directories(NyaTrackers PUBLIC ${libconfig_SOURCE_DIR}/lib)
target_include_directories(NyaTrackers PUBLIC ${openvr_SOURCE_DIR}/headers)
#target_link_libraries(NyaTrackers PUBLIC config++)
target_link_libraries(NyaTrackers PUBLIC OpenVR::OpenVRSDK)

if (WIN32)
    find_program(GCC_PATH NAMES gcc.exe REQUIRED)
    get_filename_component(MINGW_BIN_DIR ${GCC_PATH} DIRECTORY)

    if (EXISTS "${MINGW_BIN_DIR}/libwinpthread-1.dll")
        message(STATUS "Installing libwinpthread-1.dll")
        install(FILES "${MINGW_BIN_DIR}/libwinpthread-1.dll" DESTINATION .)
    else ()
        message(STATUS "Could not install libwinpthread-1.dll")
    endif ()

    if (EXISTS "${MINGW_BIN_DIR}/libstdc++-6.dll")
        message(STATUS "Installing libstdc++-6.dll")
        install(FILES "${MINGW_BIN_DIR}/libstdc++-6.dll" DESTINATION .)
    else ()
        message(STATUS "Could not install libstdc++-6.dll")
    endif ()

    if (EXISTS "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll")
        message(STATUS "Installing libgcc_s_seh-1.dll")
        install(FILES "${MINGW_BIN_DIR}/libgcc_s_seh-1.dll" DESTINATION .)
    else ()
        message(STATUS "Could not install libgcc_s_seh-1.dll")
    endif ()
endif()

set(CPACK_PACKAGE_NAME "NyaTrackers")
set(CPACK_PACKAGE_VERSION "${PROGRAM_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Trackers system for NyaTrackers")
set(CPACK_PACKAGE_VENDOR "Nyaniko~")
set(CPACK_PACKAGE_CONTACT "carotte317@gmail.com")

set(CPACK_GENERATOR "ZIP")
set(CPACK_SOURCE_GENERATOR "ZIP")
set(CPACK_SOURCE_IGNORE_FILES "/build/;/\\.git/")

install(TARGETS NyaTrackers DESTINATION .)

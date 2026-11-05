cmake_minimum_required(VERSION 3.21)   # 3.21+ needed for CMakePresets.json v3
project(asteroids-raylib LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Allow configuring dependencies that declare cmake_minimum_required < 3.5
# (CMake 4.x refuses those by default).
if(NOT DEFINED CMAKE_POLICY_VERSION_MINIMUM)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "Allow configuring projects with cmake_minimum_required < 3.5" FORCE)
endif()

# ── Fetch raylib (no vcpkg, no manual install) ─────────────────────────────
# Downloading a release tarball is faster than a git clone and doesn't need
# Git installed. To upgrade: change the version in the URL, then update the hash
# (on Windows: `certutil -hashfile <file> SHA256`).
include(FetchContent)
FetchContent_Declare(
    raylib
    URL      https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    URL_HASH SHA256=aea98ecf5bc5c5e0b789a76de0083a21a70457050ea4cc2aec7566935f5e258e
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)   # don't build raylib's examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

# ── Define the executable ─────────────────────────────────────────────────
# Sources are listed explicitly. Visual Studio's "Add → New File" in the
# CMake Targets view adds entries here automatically. Headers are listed so
# they show up under the target in Solution Explorer.
add_executable(asteroids
    src/main.cpp
    src/Ship.cpp
    src/Ship.h
)

target_link_libraries(asteroids PRIVATE raylib)

target_include_directories(asteroids PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Warnings apply to our code only, not to raylib.
target_compile_options(asteroids PRIVATE
    $<IF:$<CXX_COMPILER_ID:MSVC>,/W4 /permissive-,-Wall -Wextra -Wpedantic>
)

# ── Copy assets next to the binary at build time ──────────────────────────
# Uncomment once you have files in assets/
# add_custom_command(TARGET asteroids POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_directory
#     ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:asteroids>/assets
# )

# ── Windows: suppress the console window in Release builds ────────────────
# A GUI-subsystem exe normally needs WinMain(). With MSVC we point the entry
# point back at the standard main() so no WinMain is required.
if(WIN32)
    set_target_properties(asteroids PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
    if(MSVC)
        target_link_options(asteroids PRIVATE
            $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>
        )
    endif()
endif()

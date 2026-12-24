cmake_minimum_required(VERSION 3.12)

project(
    labwork7
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 23)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(
    cpr
    GIT_REPOSITORY https://github.com/libcpr/cpr.git
    GIT_TAG 1.11.0
)
FetchContent_MakeAvailable(cpr)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

enable_testing()

add_subdirectory(lib)
add_subdirectory(bin)
add_subdirectory(tests)

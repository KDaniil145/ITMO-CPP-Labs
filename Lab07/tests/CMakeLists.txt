cmake_minimum_required(VERSION 3.12)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(unit_tests test_main.cpp)

target_link_libraries(unit_tests 
    PRIVATE 
    yandex_api_lib 
    GTest::gtest_main
    GTest::gtest
)

target_include_directories(unit_tests PRIVATE ../lib)

include(GoogleTest)
gtest_discover_tests(unit_tests)
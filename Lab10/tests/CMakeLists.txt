add_executable(db_tests
    CommandsTests.cpp
)

target_link_libraries(db_tests PRIVATE
    db_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(db_tests)
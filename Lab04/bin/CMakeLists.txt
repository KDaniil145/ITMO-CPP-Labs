add_executable(hamarc main.cpp)

target_link_libraries(hamarc PRIVATE hamarc_lib)

target_include_directories(hamarc 
    PRIVATE 
        ${CMAKE_SOURCE_DIR}/lib
)

target_compile_features(hamarc PRIVATE cxx_std_23)
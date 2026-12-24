add_executable(itmoloops main.cpp)

target_link_libraries(itmoloops PRIVATE itmoloops_lib)

target_include_directories(itmoloops 
    PRIVATE 
        ${CMAKE_SOURCE_DIR}/lib
)

target_compile_features(itmoloops PRIVATE cxx_std_23)
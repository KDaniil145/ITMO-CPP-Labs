add_library(itmoloops_lib
    effects.cpp
    effects.h
    instruments.cpp  
    instruments.h
    notes.h
    parser.cpp
    parser.h
    pattern.cpp
    pattern.h
    WavCoder.cpp
    WavCoder.h
)

target_include_directories(itmoloops_lib
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(itmoloops_lib PRIVATE cxx_std_23)
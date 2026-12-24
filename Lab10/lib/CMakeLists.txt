add_library(db_core STATIC
    CommandRegister.h
    Commands.cpp
    Commands.h
    DataBase.cpp
    DataBase.h
    DataStorage.cpp
    DataStorage.h
    InOutInterface.cpp
    InOutInterface.h
    MemoryGuard.h
    Response.h
)

target_include_directories(db_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
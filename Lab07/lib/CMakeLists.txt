add_library(yandex_api_lib STATIC
    ApiClient.cpp
    ApiClient.h
    InputManager.cpp
    InputManager.h
    StorageManager.cpp
    StorageManager.h
    RussianStringUtil.cpp
    RussianStringUtil.h
    JsonParser.cpp
    JsonParser.h
    CityManager.cpp
    CityManager.h
    OutputManager.cpp
    OutputManager.h
    Application.cpp
    Application.h
)

target_link_libraries(yandex_api_lib PUBLIC cpr::cpr nlohmann_json::nlohmann_json)

target_include_directories(yandex_api_lib PUBLIC .)
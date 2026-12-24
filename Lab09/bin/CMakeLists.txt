add_executable(
    ${PROJECT_NAME}
    main.cpp
    ../lib/TravelApp.cpp
)

target_include_directories(
    ${PROJECT_NAME}
    PRIVATE
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/lib
)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    cpr::cpr
    nlohmann_json::nlohmann_json
)
cmake_minimum_required(VERSION 3.16)
project(AirQualityMonitor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts)
find_package(cpr REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(GTest REQUIRED)

add_executable(AirQualityMonitor
    src/main.cpp
    src/api/ApiClient.cpp
    src/database/LocalDatabase.cpp
    src/logic/DataManager.cpp
    src/logic/DataAnalyzer.cpp
    src/worker/DataWorker.cpp
    src/gui/MapWidget.cpp
    src/gui/MainWindow.cpp
)

target_include_directories(AirQualityMonitor PRIVATE src)

target_link_libraries(AirQualityMonitor
    PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Charts
    cpr::cpr
    nlohmann_json::nlohmann_json
)

add_executable(AirQualityTests
    tests/DataAnalyzerTest.cpp
    src/logic/DataAnalyzer.cpp
)

target_include_directories(AirQualityTests PRIVATE src)

target_link_libraries(AirQualityTests
    PRIVATE
    GTest::GTest
    GTest::Main
        Qt6::Core
)

enable_testing()
add_test(NAME DataAnalyzerTests COMMAND AirQualityTests)

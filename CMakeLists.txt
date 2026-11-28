cmake_minimum_required(VERSION 3.21)
project(ElevatorPatternsLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(unofficial-sqlite3 CONFIG REQUIRED)
find_package(SqliteOrm CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

add_library(ElevatorPatternsCore STATIC
    src/db/ElevatorRepositories.cpp
    src/patterns/CallState.cpp
    src/patterns/PriorityStrategy.cpp
    src/patterns/CallObserver.cpp
    src/patterns/ElevatorDispatchFacade.cpp
)

target_include_directories(ElevatorPatternsCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ElevatorPatternsCore
    PUBLIC
        unofficial::sqlite3::sqlite3
        sqlite_orm::sqlite_orm
)

add_executable(ElevatorPatternsDemo
    src/main.cpp
)

target_link_libraries(ElevatorPatternsDemo
    PRIVATE ElevatorPatternsCore
)

enable_testing()

add_executable(ElevatorPatternsTests
    tests/Lab10Tests.cpp
)

target_link_libraries(ElevatorPatternsTests
    PRIVATE
        ElevatorPatternsCore
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(ElevatorPatternsTests)

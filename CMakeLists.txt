cmake_minimum_required(VERSION 3.16)
project(Lab07)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/googletest")
    message(STATUS "Downloading Google Test...")
    execute_process(
        COMMAND git clone --depth 1 --branch release-1.12.1 https://github.com/google/googletest.git
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_QUIET
        ERROR_QUIET
    )
endif()

add_subdirectory(googletest)

# Основная программа
add_executable(lab07
    src/main.cpp
    src/npc.cpp
    src/game.cpp
)

target_include_directories(lab07 PRIVATE src)

# Тесты с Google Test
add_executable(tests
    tests/test_npc.cpp
    src/npc.cpp
    src/game.cpp
)

target_include_directories(tests PRIVATE src)
target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/googletest/googletest/include)
target_link_libraries(tests PRIVATE gtest_main)

enable_testing()
add_test(NAME NPCTests COMMAND tests)
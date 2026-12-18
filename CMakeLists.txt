cmake_minimum_required(VERSION 3.16)
project(lob LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_library(loblib
    src/order_book.cpp
    src/matching_engine.cpp
    src/market_simulator.cpp
    src/metrics.cpp
)
target_include_directories(loblib PUBLIC include)
target_compile_options(loblib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(lob src/main.cpp)
target_link_libraries(lob PRIVATE loblib)

enable_testing()
add_executable(lob_tests
    tests/main.cpp
    tests/test_order_book.cpp
    tests/test_matching_engine.cpp
)
target_include_directories(lob_tests PRIVATE tests)
target_link_libraries(lob_tests PRIVATE loblib)
add_test(NAME lob_tests COMMAND lob_tests)
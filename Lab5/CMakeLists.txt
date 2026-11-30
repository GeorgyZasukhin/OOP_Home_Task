cmake_minimum_required(VERSION 3.20)
project(Lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)

add_library(article_archive src/sheet_count.cpp src/article.cpp
    src/stream_operators.cpp src/article_archive.cpp)
target_include_directories(article_archive PUBLIC src)
target_compile_options(article_archive PUBLIC -Wall -Wextra -Wpedantic)
if(ENABLE_SANITIZERS)
    target_compile_options(article_archive PUBLIC
        -g -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(article_archive PUBLIC -fsanitize=address,undefined)
endif()

add_executable(Lab5 src/main.cpp)
target_link_libraries(Lab5 PRIVATE article_archive)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_operators tests/test_operators.cpp)
    target_include_directories(test_operators SYSTEM PRIVATE third_party)
    target_link_libraries(test_operators PRIVATE article_archive)
    foreach(case IN ITEMS addition arithmetic overflow comparisons equality
            ordering sorting formatting numeric_input article_input
            round_trip atomic_load)
        add_test(NAME ${case} COMMAND test_operators --test-case=${case})
    endforeach()
endif()

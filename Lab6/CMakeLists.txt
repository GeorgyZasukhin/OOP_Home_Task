cmake_minimum_required(VERSION 3.20)
project(Lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)

add_library(publication_archive
    src/access_request.cpp
    src/conference_paper.cpp
    src/journal_article.cpp
    src/preprint.cpp
    src/publication.cpp
    src/publication_archive.cpp
    src/sheet_count.cpp
    src/sheet_count_io.cpp
)
target_include_directories(publication_archive PUBLIC src)
target_compile_options(publication_archive PUBLIC -Wall -Wextra -Wpedantic)

if(ENABLE_SANITIZERS)
    target_compile_options(publication_archive PUBLIC
        -g -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(publication_archive PUBLIC -fsanitize=address,undefined)
endif()

add_executable(Lab6 src/main.cpp)
target_link_libraries(Lab6 PRIVATE publication_archive)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_hierarchy tests/test_hierarchy.cpp)
    target_link_libraries(test_hierarchy PRIVATE publication_archive)

    foreach(case IN ITEMS substitution common_fields mixed_archive
            destruction overloads year_filter composition validation)
        add_test(NAME ${case} COMMAND test_hierarchy ${case})
    endforeach()
endif()

cmake_minimum_required(VERSION 3.20)
project(Lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)

add_library(publication_archive
    src/Algorithms.h
    src/Catalog.h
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

add_executable(Lab8 src/main.cpp)
target_link_libraries(Lab8 PRIVATE publication_archive)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_templates tests/test_templates.cpp)
    target_include_directories(test_templates SYSTEM PRIVATE third_party)
    target_link_libraries(test_templates PRIVATE publication_archive)
    foreach(case IN ITEMS three_types growth copy move iteration predicates
            transform_reduce specialization text_output aliased_append
            copy_only rollback polymorphic_archive)
        add_test(NAME ${case} COMMAND test_templates --test-case=${case})
    endforeach()
endif()

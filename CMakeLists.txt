cmake_minimum_required(VERSION 3.24)

project(morsel VERSION 0.1.0 LANGUAGES CXX)

add_library(morsel INTERFACE)

target_compile_features(morsel INTERFACE cxx_std_23)

file(GLOB_RECURSE MORSEL_HEADERS CONIGURE_DEPENDS include/*.hpp)
target_sources(morsel INTERFACE FILE_SET morsel_headers TYPE HEADERS BASE_DIRS include FILES ${MORSEL_HEADERS})

add_library(morsel::morsel ALIAS morsel)

option(MORSEL_BUILD_TESTING "build testing" ${PROJECT_IS_TOP_LEVEL})

if(MORSEL_BUILD_TESTING)
    enable_testing()
    add_subdirectory(test)
endif()

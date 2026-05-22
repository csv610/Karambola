cmake_minimum_required(VERSION 3.14)
project(karambola LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(GSL REQUIRED)
find_package(assimp REQUIRED)

# --- static library -----------------------------------------------------------
file(GLOB LIB_SRC      lib/*.cpp)
file(GLOB MINK_SRC     minkowski_functions/*.cpp)
file(GLOB PRINT_SRC    print_functions/*.cpp)

add_library(karambola_lib STATIC
    ${LIB_SRC}
    ${MINK_SRC}
    ${PRINT_SRC}
)

target_include_directories(karambola_lib PUBLIC
    ${PROJECT_SOURCE_DIR}/lib
    ${PROJECT_SOURCE_DIR}/minkowski_functions
    ${PROJECT_SOURCE_DIR}/print_functions
)

target_link_libraries(karambola_lib PUBLIC GSL::gsl assimp::assimp)

# --- executable ---------------------------------------------------------------
add_executable(karambola karambola.cpp)
target_link_libraries(karambola PRIVATE karambola_lib)

# --- tests --------------------------------------------------------------------
enable_testing()

file(GLOB TEST_SRC test_suite/test_*.cpp)

add_executable(runtests test_suite/runtests.cpp ${TEST_SRC})
target_link_libraries(runtests PRIVATE karambola_lib)

add_test(
    NAME    runtests
    COMMAND runtests
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/test_suite
)

# --- benchmarks ---------------------------------------------------------------
option(BUILD_BENCHMARKS "Build benchmarking tools" OFF)

if(BUILD_BENCHMARKS)
    add_executable(bench_minkowski bench/bench_minkowski.cpp)
    target_link_libraries(bench_minkowski PRIVATE karambola_lib)
endif()

# --- python bindings ----------------------------------------------------------
option(BUILD_PYTHON "Build Python bindings using nanobind" OFF)

if(BUILD_PYTHON)
    find_package(Python 3.8 REQUIRED COMPONENTS Interpreter Development.Module)
    
    # Use nanobind (assumes it is available via FetchContent or installed)
    include(FetchContent)
    FetchContent_Declare(
        nanobind
        GIT_REPOSITORY https://github.com/wjakob/nanobind
        GIT_TAG        v2.0.0
        GIT_SUBMODULES RECURSIVE
    )
    FetchContent_MakeAvailable(nanobind)

    nanobind_add_module(karambola python/bindings.cpp)
    target_link_libraries(karambola PRIVATE karambola_lib)
endif()

# --- install ------------------------------------------------------------------
include(GNUInstallDirs)

install(TARGETS karambola     RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(TARGETS karambola_lib ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY lib/         DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/karambola
        FILES_MATCHING PATTERN "*.h")

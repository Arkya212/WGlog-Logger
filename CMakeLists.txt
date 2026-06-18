cmake_minimum_required(VERSION 3.22)

project(
    "wglog-logger"
    VERSION 1.0.0
    LANGUAGES C CXX)

# Global CMake variables
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(USE_CPM "Whether to use CPM." ON)

option(ENABLE_WARNINGS "Enable to add warnings to a target." ON)
option(ENABLE_WARNINGS_AS_ERRORS "Enable to treat warnings as errors." OFF)

option(ENABLE_TESTING "Enable a Unit Testing build." OFF)
option(ENABLE_BENCHMARKING "Enable benchmarking the code." OFF)

# Color Options for Glog: TODO: NEED TO MAKE IT WORK
option(WGLOG_COLOR_ENABLED "Enable colored logging output" OFF)

# option(ENABLE_SANITIZE_ADDR "Enable address sanitize." OFF)
# option(ENABLE_SANITIZE_UNDEF "Enable undefined sanitize." OFF)
# option(ENABLE_SANITIZE_LEAK "Enable leak sanitize (Gcc/Clang only)." OFF)
# option(ENABLE_SANITIZE_THREAD "Enable thread sanitize (Gcc/Clang only)." OFF)
option(ENABLE_LTO "Enable to add Link Time Optimization." ON)

# Project/Library Names
set(EXECUTABLE_NAME "main")

# CMAKE MODULES
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake/")
include(ConfigSafeGuards)

if(ENABLE_WARNINGS)
    include(Warnings)
endif()

# if(ENABLE_SANITIZE_ADDR
# OR ENABLE_SANITIZE_UNDEF
# OR ENABLE_SANITIZE_LEAK
# OR ENABLE_SANITIZE_THREAD)
# include(Sanitizer)
# add_sanitizer_flags()
# endif()
if(ENABLE_LTO)
    include(LTO)
endif()

# EXTERNAL LIBRARIES
# Short Hand for CPM
# # A git package from a given uri with a version
# CPMAddPackage("uri@version")
# # A git package from a given uri with a git tag or commit hash
# CPMAddPackage("uri#tag")
# # A git package with both version and tag provided
# CPMAddPackage("uri@version#tag")
# fmt, cxxopts etc uses '#' instead of '@' to specify the version. So we will use that convention here. But gflags uses @2.2.2 instead of @v2.2.2, so read error msg and change this.
# gh: is a shorthand for github repos. So replace https://github.com with this.
message(STATUS "Using CPM")
include(CPM)

CPMAddPackage("gh:fmtlib/fmt#12.1.0")
CPMAddPackage("gh:jarro2783/cxxopts#v3.1.1")
CPMAddPackage("gh:google/glog#v0.7.1")

if(ENABLE_TESTING)
    CPMAddPackage("gh:google/googletest#v1.17.0")
    enable_testing()

    # add_subdirectory(${googletest_SOURCE_DIR} ${googletest_BINARY_DIR})
    add_subdirectory(tests)
endif()

if(ENABLE_BENCHMARKING)
    CPMAddPackage("gh:google/benchmark#v1.9.5")
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark's own tests" FORCE)

    # CPM already adds the subdir, so calling it twice with diff names is err
    # add_subdirectory(${benchmark_SOURCE_DIR} ${benchmark_BINARY_DIR})
    add_subdirectory(benchmarks)
endif()

# Project Directories
add_subdirectory(configured)
add_subdirectory(external)
add_subdirectory(include)
add_subdirectory(src)
add_subdirectory(app)
add_subdirectory(tasks)

# INSTALL TARGETS FOR LIBRARY AND EXECUTABLE
install(
    TARGETS ${EXECUTABLE_NAME}
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin)

# install(
# TARGETS "WGlogFrontendLib"
# ARCHIVE DESTINATION lib
# LIBRARY DESTINATION lib)

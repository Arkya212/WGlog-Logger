file(GLOB SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB INCLUDE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.h")
file(GLOB TEST_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

set(LIBRARY_SOURCES "${SRC_FILES}")
set(LIBRARY_HEADERS "${INCLUDE_FILES}")
# set(LIBRARY_LOCAL_NAME "LLSrc")

# Combine sample.cc and sample.h into a static library
add_library("testLib" STATIC ${LIBRARY_SOURCES} ${LIBRARY_HEADERS})
target_link_libraries(testLib PRIVATE fmt::fmt cxxopts::cxxopts glog::glog)
# target_include_directories("testLib" PUBLIC ${LIBRARY_INCLUDES})

add_executable(
  sample_test
  ${TEST_FILES}
)

# Link sample_test with the testLib and GTest
target_link_libraries(
    sample_test
    PRIVATE testLib
            GTest::gtest_main)

if(${ENABLE_WARNINGS})
    target_set_warnings(
        TARGET
        "testLib"
        ENABLE
        ${ENABLE_WARNINGS}
        AS_ERRORS
        ${ENABLE_WARNINGS_AS_ERRORS})
endif()

if(${ENABLE_LTO})
    target_enable_lto(
        TARGET
        "testLib"
        ENABLE
        ON)
endif()

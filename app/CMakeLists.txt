file(GLOB SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

set(APP_SOURCES "${SRC_FILES}")
set(EXECUTABLE_NAME main)

add_executable(${EXECUTABLE_NAME} ${APP_SOURCES})

# For #include "doublyLL.h" to work in main.cpp, it calls the cmake function target_include_directories to add the include directory to the include path of the executable. This way, when the compiler looks for "doublyLL.h", it will find it in the specified include directory.
target_include_directories(${EXECUTABLE_NAME} PRIVATE ${LIBRARY_INCLUDES})

target_link_libraries(
    ${EXECUTABLE_NAME}
    PRIVATE WGlogHeaders
            fmt::fmt
            cxxopts::cxxopts
            glog::glog)

if(${ENABLE_WARNINGS})
    target_set_warnings(
        TARGET
        ${EXECUTABLE_NAME}
        ENABLE
        ${ENABLE_WARNINGS}
        AS_ERRORS
        ${ENABLE_WARNINGS_AS_ERRORS})
endif()

if(${ENABLE_LTO})
    target_enable_lto(
        TARGET
        ${EXECUTABLE_NAME}
        ENABLE
        ON)
endif()

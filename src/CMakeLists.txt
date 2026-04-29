file(GLOB SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB INCLUDE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.h")

set(LIBRARY_SOURCES "${SRC_FILES}")
set(LIBRARY_HEADERS "${INCLUDE_FILES}")
set(LIBRARY_INCLUDES "./" "${CMAKE_SOURCE_DIR}/include")
set(LIBRARY_SRC_NAME "AllocSrc")

add_library("${LIBRARY_SRC_NAME}" STATIC ${LIBRARY_SOURCES} ${LIBRARY_HEADERS})

# Need to be added after add library to understand the name AllocSrc
target_include_directories("${LIBRARY_SRC_NAME}" PUBLIC ${LIBRARY_INCLUDES})

# If another library has to link here
# target_include_directories("${LIBRARY_SRC_NAME}" PUBLIC ${LIBRARY_INCLUDES})

target_link_libraries(
    "${LIBRARY_SRC_NAME}"
    PRIVATE fmt::fmt
            cxxopts::cxxopts
            glog::glog)

if(${ENABLE_WARNINGS})
    target_set_warnings(
        TARGET
        "${LIBRARY_SRC_NAME}"
        ENABLE
        ${ENABLE_WARNINGS}
        AS_ERRORS
        ${ENABLE_WARNINGS_AS_ERRORS})
endif()

if(${ENABLE_LTO})
    target_enable_lto(
        TARGET
        "${LIBRARY_SRC_NAME}"
        ENABLE
        ON)
endif()


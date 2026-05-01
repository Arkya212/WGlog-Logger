add_subdirectory(config)
add_subdirectory(utils)
add_subdirectory(frontend)
add_subdirectory(formatter)

set(LIBRARY_NAME "WGlogSrcLib")
target_include_directories(${LIBRARY_NAME} PUBLIC "${CMAKE_SOURCE_DIR}/include")
add_subdirectory(config)
add_subdirectory(utils)
add_subdirectory(frontend)
add_subdirectory(formatter)

target_include_directories(${LIBRARY_SRC_NAME} PUBLIC "${CMAKE_SOURCE_DIR}/include")
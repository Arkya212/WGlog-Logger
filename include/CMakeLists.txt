# Define the library once
add_library(WGlogHeaders INTERFACE)

# Add the base include folder
target_include_directories(WGlogHeaders INTERFACE "${CMAKE_SOURCE_DIR}/include")

target_include_directories(WGlogHeaders INTERFACE "${CMAKE_BINARY_DIR}/configured_files/include"
)

# add_subdirectory(utils)
# add_subdirectory(frontend)
# add_subdirectory(formatter)


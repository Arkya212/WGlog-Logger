# Define the library once
add_library(WGlogHeaders INTERFACE)

# Add the base include folder
target_include_directories(WGlogHeaders INTERFACE "${CMAKE_SOURCE_DIR}/include")
# add_subdirectory(utils)
# add_subdirectory(frontend)
# add_subdirectory(formatter)


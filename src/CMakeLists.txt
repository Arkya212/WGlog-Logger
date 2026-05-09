add_subdirectory(formatter)
add_subdirectory(utils)
add_subdirectory(config)
add_subdirectory(frontend)

# If another library has to link here
# target_include_directories("${LIBRARY_SRC_NAME}" PUBLIC ${LIBRARY_INCLUDES})

# A wrapper library so 'app' only has to link one thing
add_library(WGlogSrc INTERFACE)
target_link_libraries(WGlogSrc INTERFACE WGlogConfigLib 
                                         WGlogFrontendLib
                                         WGlogUtilsLib
                                         WGlogFormatterLib)




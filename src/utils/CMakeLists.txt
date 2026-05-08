set (LIBRARY_NAME "WGlogUtilsLib")

add_library(${LIBRARY_NAME} 
            STATIC  LogUtils.cpp)

target_link_libraries(
    "${LIBRARY_NAME}"
    PRIVATE fmt::fmt
            glog::glog)

target_link_libraries(
    "${LIBRARY_NAME}"    
    PUBLIC WGlogHeaders
)

if(${ENABLE_WARNINGS})
    target_set_warnings(
        TARGET
        "${LIBRARY_NAME}"
        ENABLE
        ${ENABLE_WARNINGS}
        AS_ERRORS
        ${ENABLE_WARNINGS_AS_ERRORS})
endif()

if(${ENABLE_LTO})
    target_enable_lto(
        TARGET
        "${LIBRARY_NAME}"
        ENABLE
        ON)
endif()


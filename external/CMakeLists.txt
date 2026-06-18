include(FetchContent)
include(ExternalProject)

# Git tag is there in Releases Page of Project.
FetchContent_Declare(
    liburing
    GIT_REPOSITORY https://github.com/axboe/liburing.git
    GIT_TAG liburing-2.6
)
FetchContent_GetProperties(liburing)
if(NOT liburing_POPULATED)
    FetchContent_Populate(liburing)
endif()

set(LIBURING_SRC ${liburing_SOURCE_DIR})
set(LIBURING_INSTALL_DIR ${CMAKE_CURRENT_BINARY_DIR}/liburing-install)

ExternalProject_Add(
    liburing_build
    SOURCE_DIR ${LIBURING_SRC}
    CONFIGURE_COMMAND ${LIBURING_SRC}/configure --prefix=${LIBURING_INSTALL_DIR}
    BUILD_COMMAND make -C ${LIBURING_SRC}/src
    BUILD_IN_SOURCE TRUE
    INSTALL_COMMAND make -C ${LIBURING_SRC} install DESTDIR=
        COMMAND ${CMAKE_COMMAND} -E make_directory ${LIBURING_INSTALL_DIR}/lib
        COMMAND ${CMAKE_COMMAND} -E make_directory ${LIBURING_INSTALL_DIR}/include
        COMMAND ${CMAKE_COMMAND} -E copy ${LIBURING_SRC}/src/liburing.a ${LIBURING_INSTALL_DIR}/lib/
        COMMAND ${CMAKE_COMMAND} -E copy ${LIBURING_SRC}/src/liburing-ffi.a ${LIBURING_INSTALL_DIR}/lib/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${LIBURING_SRC}/src/include/liburing ${LIBURING_INSTALL_DIR}/include/liburing
        COMMAND ${CMAKE_COMMAND} -E copy ${LIBURING_SRC}/src/include/liburing.h ${LIBURING_INSTALL_DIR}/include/
    BUILD_BYPRODUCTS
        ${LIBURING_INSTALL_DIR}/lib/liburing.a
        ${LIBURING_INSTALL_DIR}/lib/liburing-ffi.a
)
file(MAKE_DIRECTORY ${LIBURING_INSTALL_DIR}/include)

add_library(uring STATIC IMPORTED GLOBAL)
set_target_properties(uring PROPERTIES
    IMPORTED_LOCATION ${LIBURING_INSTALL_DIR}/lib/liburing.a
    INTERFACE_INCLUDE_DIRECTORIES ${LIBURING_INSTALL_DIR}/include
)
add_dependencies(uring liburing_build)
set(wglog "wglog") 
set(classInfo "classInfo")
set(BLOCK_SIZE 4096)

# Generate the file
configure_file(
    "config.h.in" 
    "${CMAKE_BINARY_DIR}/configured/configured_files/config.h"
    ESCAPE_QUOTES
)

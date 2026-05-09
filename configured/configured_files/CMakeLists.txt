set(wglog "wglog") 

# Generate the file
configure_file(
    "config.h.in" 
    "${CMAKE_BINARY_DIR}/configured/configured_files/config.h"
    ESCAPE_QUOTES
)

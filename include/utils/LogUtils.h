#pragma once

#include <string>
#include "config/ConfigLogger.h"

namespace wglog
{
    std::string time_now();
    std::string getThreadId();
    std::string colorize(const std::string& txt,
                         Severity severity);

    void createSymLink(const std::string& src,
                       const std::string& link);

    /*
    A runtime check to tell if the file descriptor 
    is attached to terminal or is a normal file.

    Also, checks if there is support for ANSI
    formatting by teminal emulators like xterm
    
    $TERM variable is used to check if terminal
    emulator is supported or Not.
        - If $COLORTERM returns truecolor or 24bit, your terminal supports a modern 16-million full color palette.
        - If $TERM prints xterm-256color, basic ANSI and 256-color palettes are supported.
        - If it returns dumb, formatting is entirely unsupported
    */
    bool isConnectedToTerminal(const std::string& filepath);
    bool terminalColorSupport(const std::string& filepath);
}

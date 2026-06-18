#pragma once

#include "config/ConfigLogger.h" 
#include "config/LoggerFactory.h"
#include "formatter/BaseFormatter.h"

/*
There are 2 parts to the problem:
    - Input Formatting (which I think I am giving to fmt) before inserting to ostream object
    - Post formatting (which doesn't need much because tokenization of all data types will be handled at input)
*/

/*
This Won't fill the buffer
- the getstream() simply makes the object of LogStreamProxy and returns
- The stream operator is Never used to fill it!!!
- We need to capture ... using variable length arguments. Can be done using __VA_ARGS__ or through templates

#define WINFO(...) \
    wglog::Logger::getStream(Severity::INFO, __FILE__, __LINE__)

#define WERR(...) \
    wglog::Logger::getStream(Severity::ERROR, __FILE__, __LINE__)

#define WWARN(...) \
    wglog::Logger::getStream(Severity::WARNING, __FILE__, __LINE__)

#define WDBG(...) \
    wglog::Logger::getStream(Severity::FATAL, __FILE__, __LINE__)
*/



//Called variadic Macros
#define WINFO(...) \
    wglog::log_formatted(Severity::INFO, __FILE__, __LINE__, __VA_ARGS__)

#define WWARN(...) \
    wglog::log_formatted(Severity::WARNING, __FILE__, __LINE__, __VA_ARGS__)

#define WERR(...) \
    wglog::log_formatted(Severity::ERROR, __FILE__, __LINE__, __VA_ARGS__)

#define WFATAL(...) \
    wglog::log_formatted(Severity::FATAL, __FILE__, __LINE__, __VA_ARGS__)

// Call the overload log_formatted for either INFO or error
// at run time and only takes const char* or files like that
// Also the function should support fmt + file, so multiple
// overloads need to be added.
// Files can have the above 4 log levels, so I think there shouldn't be this distinction.
// Types must be extracted from the Variadic macro and then used to make a new File Chain.
#define WGLOGFILE(...) \
    wglog::log_formatted(Severity::INFO, __FILE__, __LINE__, __VA_ARGS__)



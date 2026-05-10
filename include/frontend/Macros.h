#pragma once

#include "config/ConfigLogger.h" 
#include "config/LoggerFactory.h"
// #include "formatter/FormatBaseTemp.h"

/*
There are 2 parts to the problem:
    - Input Formatting (which I think I am giving to fmt) before inserting to ostream object
    - Post formatting (which doesn't need much because tokenization of all data types will be handled at input)
*/

/*
This Won't fill the buffer
- the getstream() simply makes the object of LogStreamProxy and returns
- The stream operator is Never used to fill it!!!
- We need to capture ... using variable length arguments

#define WLOG(...) \
    wglog::Logger::getStream(Severity::INFO, __FILE__, __LINE__)

#define WERR(...) \
    wglog::Logger::getStream(Severity::ERROR, __FILE__, __LINE__)

#define WWARN(...) \
    wglog::Logger::getStream(Severity::WARNING, __FILE__, __LINE__)

#define WDBG(...) \
    wglog::Logger::getStream(Severity::DEBUG, __FILE__, __LINE__)
*/
//Called variadic Macros
#define WLOG(...) \
    wglog::Logger::getStream(Severity::INFO, __FILE__, __LINE__) << __VA_ARGS__

#define WERR(...) \
    wglog::Logger::getStream(Severity::ERROR, __FILE__, __LINE__) << __VA_ARGS__

#define WWARN(...) \
    wglog::Logger::getStream(Severity::WARNING, __FILE__, __LINE__) << __VA_ARGS__

#define WDBG(...) \
    wglog::Logger::getStream(Severity::DEBUG, __FILE__, __LINE__) << __VA_ARGS__

/*
//Called variadic Macros
#define WLOG(...) \
    wglog::log_formatted(Severity::INFO, __FILE__, __LINE__, __VA_ARGS__)

#define WERR(...) \
    wglog::log_formatted(Severity::ERROR, __FILE__, __LINE__, __VA_ARGS__)

#define WWARN(...) \
    wglog::log_formatted(Severity::WARNING, __FILE__, __LINE__, __VA_ARGS__)

#define WDBG(...) \
    wglog::log_formatted(Severity::DEBUG, __FILE__, __LINE__, __VA_ARGS__)
*/



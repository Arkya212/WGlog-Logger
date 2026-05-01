#pragma once

#include "LogStreamProxy.h"

using namespace wglog;

#define WLOG() \
    Logger::getStream(Severity::INFO, __FILE__, __LINE__)

#define WERR() \
    Logger::getStream(Severity::ERROR, __FILE__, __LINE__)

#define WWARN() \
    Logger::getStream(Severity::WARNING, __FILE__, __LINE__)

#define WDBG() \
    Logger::getStream(Severity::DEBUG, __FILE__, __LINE__)


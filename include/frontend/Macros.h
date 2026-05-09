#pragma once

#include "config/ConfigLogger.h" 
#include "formatter/FormatBaseTemp.h"

//Called variadic Macros
#define WLOG(...) \
    wglog::log_formatted(Severity::INFO, __FILE__, __LINE__, __VA_ARGS__)

#define WERR(...) \
    wglog::log_formatted(Severity::ERROR, __FILE__, __LINE__, __VA_ARGS__)

#define WWARN(...) \
    wglog::log_formatted(Severity::WARNING, __FILE__, __LINE__, __VA_ARGS__)

#define WDBG(...) \
    wglog::log_formatted(Severity::DEBUG, __FILE__, __LINE__, __VA_ARGS__)



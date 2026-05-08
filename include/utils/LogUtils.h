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
}

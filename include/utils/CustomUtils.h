#pragma once

#include <string>
#include <config/ConfigLogger.h>

namespace wglog
{
    std::string time_now();
    unsigned long getThreadId();
    std::string colorize(const std::string& txt,
                         Severity severity);

    void ensureDir(const std::string& path);
    void createSymLink(const std::string& src,
                       const std::string& link);
}

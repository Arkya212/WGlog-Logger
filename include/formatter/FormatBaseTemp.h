#pragma once
#include <string>
#include <fmt/format.h>
#include "config/ConfigLogger.h" 
#include "config/LoggerFactory.h" // Needed for Logger::getStream

namespace wglog
{
    class LogStreamProxy;
}

namespace wglog {

template <typename... Args>
inline void log_formatted(Severity sev, const char* file, int line, 
                          fmt::format_string<Args...> format_str, Args&&... args) 
{
    wglog::LogStreamProxy proxy = wglog::Logger::getStream(sev, file, line);
    proxy << fmt::format(format_str, std::forward<Args>(args)...);
}

} // namespace wglog
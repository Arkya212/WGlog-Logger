#pragma once
#include <string>
#include <fmt/format.h>
#include "config/ConfigLogger.h" 
#include "config/LoggerFactory.h" // Needed for Logger::getStream

namespace wglog {

template <typename... Args>
inline void log_formatted(Severity sev, const char* file, int line, 
                          fmt::format_string<Args...> format_str, Args&&... args) 
{
    wglog::LogStreamProxy proxy = Logger::getStream(sev, file, line);
    proxy << fmt::format(format_str, std::forward<Args>(args)...);
}

} // namespace wglog

namespace wglog
{

class FormatStrategy
{
  public:
    virtual ~FormatStrategy() = default;
    virtual void format() = 0; //pure virtual
};

}

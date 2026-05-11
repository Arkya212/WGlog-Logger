#pragma once

#include <string>
#include <fmt/format.h>
#include "config/ConfigLogger.h" 
#include "config/LoggerFactory.h"
#include "configured_files/config.h"

//Formatter Template functions
#include "VectorFormatter.h"
#include "MapFormatter.h"
#include "PairFormatter.h"

namespace wglog
{
    class LogStreamProxy;
    template<typename T> auto prepare_args(T&& arg);
}


/*
All formatting functions are called here using
ADL deduction templates. This class finally calls
the proxy operator<<() function and start the
logging chain.

operator<<() calls std::ostream. fmt::format breaks 
everything to std::string, ostream just breaks
it into char and fills the char buffer.
*/

/*
WGLOG formatting will be enabled by default always. Instead
of user setting this at runtime, we will give this config
at compile time to switch the colors off. This will save
the overhead of runtime checks in templates.
*/
/*
format_str is passed to a func which accepts consteval, but while
while writing prepare_args, it changes its type... TODO: Complete
*/
namespace wglog {

template <typename... Args>
inline void log_formatted(Severity sev, const char* file, int line, 
                          std::string_view format_str, Args&&... args) 
{
    wglog::LogStreamProxy proxy = wglog::Logger::getStream(sev, file, line);

    if constexpr (WGLOG_COLOR_ENABLED)
    {
        proxy << fmt::format(fmt::runtime(format_str), prepare_args(std::forward<Args>(args))...);
    }
    else
    {
        proxy << fmt::format(fmt::runtime(format_str), std::forward<Args>(args)...);
    }
}




//auto here for diff return types
//WglogVector<RawT> and std::forward

template<typename T>
auto prepare_args(T&& arg)
{
    using RawT = std::decay_t<T>; //to strip T from const and ref prefixes
    if constexpr (wglog::is_vector_v<RawT>) //defined in vector formatter
    {
        return wglog::WglogVector<RawT>{std::forward<T>(arg)};
    }

    else if constexpr (wglog::is_map_v<RawT>)
    {
        return wglog::WglogMap<RawT>{std::forward<T>(arg)};
    }

    else if constexpr (wglog::IsPair<RawT>)
    {
        return wglog::WglogPair<RawT>{std::forward<T>(arg)};
    }

    else
    {
        return std::forward<T>(arg);
    }
}

} // namespace wglog

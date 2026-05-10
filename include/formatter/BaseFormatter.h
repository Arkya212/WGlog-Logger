#pragma once

#include <string>
#include <fmt/format.h>
#include "config/ConfigLogger.h" 
#include "config/LoggerFactory.h"

//Formatter Template functions
#include "VectorFormatter.h"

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

namespace wglog {

template <typename... Args>
inline void log_formatted(Severity sev, const char* file, int line, 
                          std::string_view format_str, Args&&... args) 
{
    wglog::LogStreamProxy proxy = wglog::Logger::getStream(sev, file, line);

    // Use a lambda or a simple helper to ensure we aren't passing 
    // "dangling" rvalues to make_format_args.
    auto apply_and_format = [&](auto&&... processed_args) {
        return fmt::vformat(format_str, fmt::make_format_args(processed_args...));
    };

    proxy << apply_and_format(prepare_args(std::forward<Args>(args))...);
}


//auto here for diff return types
//WglogVector<RawT> and std::forward

template<typename T>
auto prepare_args(T&& arg)
{
    using RawT = std::decay_t<T>; //to strip T from const and ref prefixes
    if constexpr (wglog::is_vector_v<RawT>) //defined in vector formatter
    {
        return WglogVector<RawT>{arg};
    }

    else
    {
        return std::forward<T>(arg);
    }
}

} // namespace wglog

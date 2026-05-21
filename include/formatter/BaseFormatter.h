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
#include "fileLogger/FileFormatter.h"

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

// Only one argument T is allowed.
template <typename T>
inline void log_formatted(Severity sev, const char* file, int line, T&& args)
{
    return log_formatted(sev, file, line, std::string_view("{}"), std::forward<T>(args));
}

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

/*
Some explanation about the flow:
- wglog::IsWglogFile<RawT> means the whole object
WglogFile("app.log"); and not just part of it.
This is checked at compile time to see if types
match

- "app.log" is passed to the WglogFile ctor. 
Because the ctor is constexpr, it simply 
copies the pointer (file_path = "app.log") 
instantly with zero OS calls.

- A temporary object of type 
wglog::WglogFile<const char*> is created 
in memory as an rvalue reference (&&).

- auto log_file_item = wglog::WglogFile{std::forward<T>(arg)};
Because arg is already a WglogFile, this will not 
trigger your templated const char* / std::string ctor.
Instead, it triggers the implicit copy or move ctor 
generated automatically by C++ for your struct.

More in CppConcepts...
*/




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

    else if constexpr (wglog::IsMap<RawT>)
    {
        return wglog::WglogMap<RawT>{std::forward<T>(arg)};
    }

    else if constexpr (wglog::IsPair<RawT>)
    {
        return wglog::WglogPair<RawT>{std::forward<T>(arg)};
    }

    else if constexpr (wglog::IsWglogFile<RawT>)
    {
        auto log_file_item = std::forward<T>(arg);
        log_file_item.checkFileStatusRuntime(); 

        //TODO: Submission to Class that processes the files should come here

        // Log a Msg for File Path Received.
        //TODO: This should be Error or INFO depending on if arg succeeded or not
        // Should be a callback
        return ("WglogFile Received: "+ arg.file_path + " Logging under wglog/");
    }

    else
    {
        return std::forward<T>(arg);
    }
}

} // namespace wglog

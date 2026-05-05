#pragma once

#include <glog/logging.h>
#include <common_includes.h>

namespace wglog
{
    class LogStreamProxy;
}

/*
TODO: Define a buffer of vector<char> and connect it to
ostream, and have a feature to store it as a binary buffer.

Another thing to do:
we can connect the ostream<<() function with fmt library
so, without the internal buffer we can get the benefit
of optimized fmt and lot of formatting.
*/

class wglog::LogStreamProxy
{
  private:
    Severity _severity;
    const char* _file;
    int _line;
    std::ostream _internal_buff;

  public:
    explicit LogStreamProxy(Severity severity, 
                   const char* file, int line);
    ~LogStreamProxy();

    LogStreamProxy(const LogStream&) = delete;
    LogStreamProxy& operator=(const LogStream&) = delete;

    LogStreamProxy(LogStream&&) noexcept;
    LogStreamProxy&& operator=(LogStream&&) noexcept;

    template<typename T>
    LogStreamProxy& operator<<(T&& value);

    void flush();
};


#pragma once

#include <glog/logging.h>
#include <common_includes.h>

namespace wglog
{
    class LogStreamProxy;
}

class wglog::LogStreamProxy
{
  private:
    Severity _severity;
    const char* _file;
    int line;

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


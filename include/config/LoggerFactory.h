#pragma once

#include "frontend/LogStreamProxy.h"
#include "ConfigLogger.h"

namespace wglog
{
  class LogStreamProxy;
}

namespace wglog {

class Logger : public LogStreamProxy, public configLogger::Config
{
  private:
    configLogger::Config _config;

  public:
    virtual ~Logger();
    static void init(configLogger::Config& cfg);
    static LogStreamProxy getStream(Severity severity,
                                    const char* file, 
                                    int line);
};

} // namespace wglog

#pragma once

#include <frontend/LogStreamProxy.h>
#include "ConfigLogger.h"

namespace wglog
{
  class Logger;
  class LogStreamProxy;
}

class wglog::Logger : wglog::LogStreamProxy,
                     configLogger::Config
{
  private:
    configLogger::Config _config;

  public:
    static void init(configLogger::Config& cfg);
    static wglog::LogStreamProxy getStream(Severity severity,
                                    const char* file, 
                                    int line);
};


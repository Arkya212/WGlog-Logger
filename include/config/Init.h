#pragma once

#include "ConfigLogger.h"
#include <string>

namespace wglog
{
    void init(configLogger::Config& cfg);
    void validateConfig(configLogger::Config& cfg);
    std::string createDefaultLogDir(configLogger::Config& cfg);
}

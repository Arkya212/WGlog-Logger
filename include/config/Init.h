#pragma once

#include "ConfigLogger.h"

namespace wglog
{
    void init(configLogger::Config& cfg);
    void validateConfig(configLogger::Config& cfg);
}

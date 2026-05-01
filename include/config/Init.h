#pragma once

#include "ConfigLogger.h"

namespace wglog
{
    void init(const configLogger::Config& cfg);
    bool validateConfig(const configLogger::Config& cfg);
}

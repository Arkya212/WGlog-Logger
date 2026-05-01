#pragma once

#include <include/common_includes.h>

namespace configLogger
{
    class Logger;
}

enum class Severity
{
    INFO,
    WARNING,
    ERROR,
    FATAL,
    DEBUG,
    COUNT
};

class configLogger::Config
{  
  public:
    std::string log_dir;
    std::bool log_to_stderr;
    std::bool colored;
    Severity min_level = Severity::INFO;
};


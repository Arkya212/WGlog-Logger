#pragma once

#include <include/common_includes.h>
#include <memory>

namespace configLogger
{
    struct Config;
    struct CmdLineArgsSingleton;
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

// Making it shared for other functions of glog that might need argv
struct configLogger::CmdLineArgsSingleton
{
    static std::shared_ptr<CmdLineArgsSingleton> obj;
    char const** _argv;

    CmdLineArgsSingleton(const CmdLineArgsSingleton&) = delete;
    CmdLineArgsSingleton& operator=(const CmdLineArgsSingleton&) = delete;

    CmdLineArgsSingleton( CmdLineArgsSingleton&&) noexcept;
    CmdLineArgsSingleton&& operator=( CmdLineArgsSingleton&&) noexcept;

    static std::shared_ptr<CmdLineArgsSingleton> getInstance()
    {
        if(obj == nullptr)
        {
            return std::make_shared<CmdLineArgsSingleton>();
        }

        return obj;
    }
};

// Default Config Parameters
// Config only initialized with a running argv file process
struct configLogger::Config
{   
    Config(char const** argv)
    {
        auto obj = CmdLineArgsSingleton::getInstance();
        obj->_argv = argv;
    }

    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    Config(Config&&) noexcept;
    Config& operator=(Config&&) noexcept = default;

    static std::unique_ptr<Config> obj;
    std::unique_ptr<Config> getInstance()
    {
        if(obj==nullptr)
            return std::make_shared<Config>();
        
        std::cerr << "Cannot change Logging Config multiple times!!! \n";
        return obj;
    }

    std::string log_dir = "/tmp";
    std::bool log_to_stderr = false;
    std::bool colored = false;
    // INFO=0 is default in glog
    Severity min_level = Severity::INFO;
};


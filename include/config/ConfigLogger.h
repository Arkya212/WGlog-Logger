#pragma once

#include "common_includes.h"
#include <glog/logging.h>
#include <fmt/core.h>
#include <memory>
#include "formatter/FileOutputFormatter.h"

namespace configLogger
{
    struct Config;
    struct CmdLineArgsSingleton;
}

namespace wglog
{
    struct WglogSink;
}

/*
Glog Supports 4 Logging Levels:
INFO (0): Informational messages.
WARNING (1): Warning messages.
ERROR (2): Error messages.
FATAL (3): Fatal messages that log the error and then terminate the program

VLOG is supported as verbose logging but its INFO only.
*/

enum class Severity
{
    INFO,
    WARNING,
    ERROR,
    FATAL,
    COUNT
};


/*
In glog, the library stores a raw pointer to your LogSink. If your WglogSink object goes out of scope (for example, at the end of main) while glog is still active, the library might try to call send on a deleted object, leading to a crash
*/

//TODO: Use Mayor's Singleton pattern    to inject this Behaviour in every class.
// Making it shared for other functions of glog that might need argv
struct configLogger::CmdLineArgsSingleton
{
    char const* _argv;

    CmdLineArgsSingleton() = default; //need to declare bcz of rule of five

    CmdLineArgsSingleton(const CmdLineArgsSingleton&) = delete;
    CmdLineArgsSingleton& operator=(const CmdLineArgsSingleton&) = delete;

    CmdLineArgsSingleton( CmdLineArgsSingleton&&) =delete;
    CmdLineArgsSingleton&& operator=( CmdLineArgsSingleton&&) =delete;

    static CmdLineArgsSingleton& getInstance()
    {
        static CmdLineArgsSingleton instance;
        return instance;
    }
};

// Default Config Parameters
// Config only initialized with a running argv file process
struct configLogger::Config
{   
    inline static auto& cmd_obj = CmdLineArgsSingleton::getInstance();
    Config(char const* argv)
    {
        cmd_obj._argv = argv;
    }

    Config() {} //defualt ctor for formatting. TODO: need to change this.

    virtual ~Config() = default;

    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    Config(Config&&) noexcept;
    Config& operator=(Config&&) noexcept = default;

    static Config& getInstance()
    {
        static Config cfg_obj_instance = cmd_obj._argv;
        return cfg_obj_instance;
    }

    std::string log_dir = "/tmp";
    bool log_to_stderr = false;
    bool colored = false; //for glog
    // INFO=0 is default in glog
    Severity min_level = Severity::INFO;
    wglog::WglogSink wglog_sink;
};


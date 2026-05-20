#include "config/Init.h"
#include <fmt/core.h>
#include <glog/logging.h>
#include <filesystem>
#include <iostream>
#include "configured_files/config.h"
#include "formatter/FileOutputFormatter.h"

namespace fs = std::filesystem;

/*
InitGoogleLogging() function needs to 
know the runtime file name. Its 
recommended to store argc and argv which 
are runtime parameters passed to main in
a singleton. So, this will be done here.

Its not recommended to store 
char const** argv_ in a class, as it 
needs to be available for the entire
lifetime of program.

https://stackoverflow.com/questions/36998143/alternative-way-to-obtain-argc-and-argv-of-a-process
*/

//No need for defining this bcz moves are defined already but just in case if some config with variable size comes...
configLogger::Config::Config(Config&& other) noexcept
    : log_dir(std::move(other.log_dir)),
      log_to_stderr(other.log_to_stderr),
      colored(other.colored),
      min_level(other.min_level)
{

}

// Used when init called with same object multiple times
static uint8_t initCall = 0;
namespace wglog
{
    void init(configLogger::Config& cfg)
    {
        initCall++;

        if(initCall > 1)
        {
            fmt::println(stderr, "Can't call init multiple times");
            return;
        }

        wglog::validateConfig(cfg);
        std::string fp = createDefaultLogDir(cfg);

        /*
        So, what my usecase is, write ./log and argv captures it
        and I override, LogSink::send(...) of glog and change 
        formatting of my msg. Now, init() function I register the 
        sink, now I want to change the sink to a file that is 
        terminal, If not, use default, how do I do that?
        
        pass a file descriptor to LogSink object and write
        the formatted msg to it.
        */
        //Checking if the Sink is a Terminal that Supports ANSI
        // OR a normal text file
        // if(hasTerminalSupport(...))
        // {

        // }

        FLAGS_log_dir = fp;
        FLAGS_logtostderr = cfg.log_to_stderr;
        FLAGS_minloglevel = static_cast<google::int32>(cfg.min_level);

        /*
        By default, glog copies any log message with a severity of 
        ERROR or FATAL directly to stderr. By setting this flag
        only Fatal logs will be printed.
        */
        FLAGS_stderrthreshold= static_cast<google::int32>(Severity::FATAL);
        auto& obj = configLogger::CmdLineArgsSingleton::getInstance();

        //Making shared pointer CmdLineSingleton so that the function can use this.
        google::InitGoogleLogging(obj._argv);
        
        //Adding Custom Sink
        google::AddLogSink(&cfg.wglog_sink);
    }

    void validateConfig(configLogger::Config& cfg)
    {
        if(!std::filesystem::exists(cfg.log_dir))
        {
            fmt::println(stderr, "Invalid Sink. File doesn't exists ! Defaulting to /tmp ...");

            cfg.log_dir = reinterpret_cast<const char*>("/tmp");
        }

        if(cfg.min_level >= Severity::COUNT)
        {
            fmt::println(stderr, "Invalid Level. Default to INFO");
            cfg.min_level = Severity::INFO;
        }
    }

    std::string createDefaultLogDir(configLogger::Config& cfg)
    {
        // Finding the temp directory and making wglog
        fs::path base_temp = cfg.log_dir;
        fs::path full_log_path = base_temp / WGLOG_DEFAULT;

        try
        {
            if(fs::create_directories(full_log_path))
            {
                fmt::println("Directory created {}", full_log_path.string());
            }
            else
            {
                fmt::println("Directory exists {}", full_log_path.string());
            }
        }
        catch(const fs::filesystem_error& e)
        {
            fmt::println(stderr, "{}", e.what());
        }

        return full_log_path.string();
    }
}

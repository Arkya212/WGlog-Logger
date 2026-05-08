#include "utils/LogUtils.h"
#include <ctime>
#include <fmt/core.h>
#include <fmt/std.h>
#include <fmt/chrono.h>
#include <chrono>
#include <thread>
#include <filesystem>

namespace fs = std::filesystem;

namespace wglog
{
    std::string time_now() 
    {
        auto now = std::chrono::system_clock::now();
        auto now_seconds = std::chrono::floor<std::chrono::seconds>(now);

        return fmt::format("{:%Y-%m-%d %H:%M:%S}", now);
    }


    std::string getThreadId()
    {
        return fmt::format("{}", std::this_thread::get_id());
    }

    //create a symlink pointing to src
    void createSymLink(const std::string& src,
                       const std::string& link)
    {
        try 
        {
            fs::create_symlink(src, link);
        } 
        catch (const fs::filesystem_error& e) 
        {
            fmt::println(stderr, "{}", e.what());
        }
    }
}

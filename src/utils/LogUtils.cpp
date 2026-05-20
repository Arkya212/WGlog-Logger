#include "utils/LogUtils.h"
#include <ctime>
#include <fmt/core.h>
#include <fmt/std.h>
#include <fmt/chrono.h>
#include <chrono>
#include <thread>
#include <filesystem>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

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

    
    // //Terminal Check for a filepath
    // bool isConnectedToTerminal(const char* fs)
    // {
    //     if(!fs::exists(fs))
    //     {
    //         fmt::println(stderr, "{}", "Invalid File Path");
    //     }

    //     int fd = open(fs, O_RDONLY);
    //     if(fd==-1)
    //     {
    //         fmt::println(stderr, "{}", "Failed to open file descriptor");
    //         return 1;
    //     }

    //     if(isatty(fd))
    //     {
    //         fmt::println(stderr, "{}", "The file is a terminal (TTY).");
    //         close(fd);
    //         return true;
    //     }

    //      // 2. Check if it is a regular file using fstat
    //     struct stat file_stat;
    //     if (fstat(fd, &file_stat) == -1) {
    //         fmt::println(stderr, "{}", "Error getting file stats");
    //         close(fd);
    //         return false;
    //     }

    //     if (S_ISREG(file_stat.st_mode)) {
    //         fmt::println("The file is a regular file.");
    //     } else if (S_ISDIR(file_stat.st_mode)) {
    //         fmt::println("The file is a directory.");
    //     } else if (S_ISFIFO(file_stat.st_mode)) {
    //         fmt::println("The file is a FIFO/pipe.");
    //     } else {
    //         fmt::println("The file is another type of special file (e.g., socket or block device).");
    //     }

    //     close(fd);
    //     return false;
    // }

    // /*
    //     std::getenv reads directly from the process environment block managed by the operating system kernel
    // */
    // ColorSupport detect_color_support() {
    //     // 1. If output is piped or redirected, do not use colors
    //     if (!isatty(STDOUT_FILENO)) {
    //         return ColorSupport::None;
    //     }

    //     // 2. Check user specifications/overrides (NO_COLOR standard)
    //     if (std::getenv("NO_COLOR") != nullptr) {
    //         return ColorSupport::None;
    //     }

    //     // 3. Check for explicitly declared 24-bit Truecolor support
    //     const char* colorterm = std::getenv("COLORTERM");
    //     if (colorterm && (std::strcmp(colorterm, "truecolor") == 0 || std::strcmp(colorterm, "24bit") == 0)) {
    //         return ColorSupport::TrueColor24Bit;
    //     }

    //     // 4. Fallback to parsing the TERM string properties
    //     const char* term = std::getenv("TERM");
    //     if (!term || std::strcmp(term, "dumb") == 0) {
    //         return ColorSupport::None;
    //     }
        
    //     if (std::strstr(term, "256color") != nullptr) {
    //         return ColorSupport::Extended256;
    //     }
        
    //     if (std::strstr(term, "color") != nullptr || std::strstr(term, "xterm") != nullptr || std::strstr(term, "linux") != nullptr) {
    //         return ColorSupport::Basic16;
    //     }

    //     return ColorSupport::None;
    // }

    // bool hasTerminalSupport(const char* fp)
    // {
    //     if(wglog::isConnectedToTerminal(fp))
    //     {
    //         ColorSupport tc = terminalColorSupport(fp);
    //         if(tc == ColorSupport::None)
    //         {
    //             fmt::println(stderr, "{}", "there is no color support in terminal, so defaulting to glog");
    //             return false;
    //         }

    //         // assuming 16bit to 256bit all are supported
    //         else
    //         {
    //             return true;
    //         }
    //     }
    // }

}

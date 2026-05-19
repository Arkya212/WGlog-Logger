#include "classLogger/classLogger.h"
#include "configured_files/config.h"
#include "config/Init.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <fmt/format.h>
#include <source_location>


namespace fs = std::filesystem;

namespace wglog
{
    /*
    Usage:
        Just mention label, no need to mention loc.
    */
    void ClassTracker::saveStats(const char* label, const std::source_location loc)
    {
        std::string base_filename = fs::path(loc.file_name()).filename().string();
        uint32_t line = loc.line();

        auto now = std::chrono::system_clock::now();
        auto local_time = std::chrono::current_zone()->to_local(now);
        auto time_days = std::chrono::floor<std::chrono::days>(local_time);
        
        std::chrono::year_month_day ymd{time_days};
        std::chrono::hh_mm_ss hms{std::chrono::floor<std::chrono::microseconds>(local_time - time_days)};

        auto month = static_cast<unsigned>(ymd.month());
        auto day   = static_cast<unsigned>(ymd.day());
        auto hour  = hms.hours().count();
        auto min   = hms.minutes().count();
        auto sec   = hms.seconds().count();
        auto usec  = hms.subseconds().count();

        std::string raw_line = fmt::format(
            "{} {:02}{:02} {:02}:{:02}:{:02}.{:06} {}:{}] {}\n",
            month, day, hour, 
            min, sec, usec, base_filename, line, label
        );

        fs::path logDir = createLogDir();
        std::ofstream class_log = createLogFile(logDir, "class_stats.txt");

        if (class_log.is_open())
        {
            class_log << raw_line;
            class_log << "  Constructors (TRACK_CTOR): " << ctor_cnt << "\n"
                    << "  Copies       (TRACK_COPY): " << cpy_cnt << "\n"
                    << "  Moves        (TRACK_MOVE): " << move_cnt << "\n"
                    << "  Copy Assigns (operator=) : " << assign_cpy_cnt << "\n"
                    << "  Move Assigns (operator=) : " << assign_move_cnt << "\n"
                    << "  Destructors  (~BaseCrtp) : " << dtor_cnt << "\n"
                    << "  Active Tracked Objects   : " << (total_created_cnt - dtor_cnt) << "\n"
                    << "====================================\n";

            class_log.close();
        }
    }


    std::string createLogDir()
    {
        fs::path cwd = fs::current_path();

        try
        {
            fs::path full_dir_path = cwd/WGLOG_CLASS_LOGGER;
            if(fs::create_directories(full_dir_path))
            {
                fmt::println("Class Log dir created at {}", full_dir_path.string());
            }
            else
            {
                fmt::println("Directory exists {}", full_dir_path.string());
            }
        }
        catch(const fs::filesystem_error& e)
        {
            fmt::println(stderr, "{}", e.what());
        }
        
        return full_dir_path.string();
    }

    std::ofstream createLogFile(const fs::path& dirPath, const std::string& fileName)
    {
        fs::path filePath = dirPath / fileName;
        std::ofstream file(filePath, std::ios::out);

        if (!file.is_open()) 
        {
            fmt::println(stderr, "Warning: Could not create file at {}", filePath);
        }

        return std::move(file);
    } 
}

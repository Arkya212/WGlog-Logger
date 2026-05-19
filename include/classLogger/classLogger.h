#pragma once

#include <iostream>
#include <cstdint>
#include <utility>
#include <string>
#include <vector>
#include <concepts>
#include <typeinfo>
#include <fmt/core.h>
#include <source_location>
#include "configured_files/config.h"
#include "config/Init.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <fmt/format.h>
#include <source_location>

/*
Log the Line where saveStat is called, this will
give info about debugging.
*/

namespace fs = std::filesystem;

namespace wglog
{
    static fs::path createLogDir();
    static std::ofstream createLogFile(const fs::path& dirPath, const std::string& fileName);
}

#define REGISTER_CLASS_TRACKER(ClassName, AccessSpecifier) \
    class ClassName : public wglog::ClassTracker<ClassName>

#define REGISTER_INIT(ClassName) \
    using TrackerBase = wglog::ClassTracker<ClassName>

// Can take 0 or more arguments
#define CLASS_TRACKER_CTOR(ClassName, ...) \
    ClassName(__VA_ARGS__) : TrackerBase(typename TrackerBase::TrackerToken{})
    
#define CLASS_TRACKER_COPY(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy)
    
#define CLASS_TRACKER_MOVE(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other))

#define CLASS_TRACKER_ASSIGN(ClassName) \
    public: \
    ClassName& operator=(const ClassName& rhs) { \
        if (this != &rhs) { \
            wglog::ClassTracker<ClassName>::operator=(rhs); \
            this->assign_from(rhs); \
        } \
        return *this; }\
        void assign_from(const ClassName& rhs)

#define CLASS_TRACKER_ASSIGN_MOVE(ClassName) \
    public: \
    ClassName& operator=(ClassName&& rhs) noexcept { \ 
        if(this != &rhs) { \
            wglog::ClassTracker<ClassName>::operator=(std::move(rhs)); \
            this->assign_move(std::move(rhs)); \
        }\ 
        return *this; }\
        void assign_move(ClassName&& rhs) 

#define TRACK_CLASS_INFO(ClassName) \
    struct ScopePrinter_##ClassName { \
        ~ScopePrinter_##ClassName() { wglog::ClassTracker<ClassName>::saveStats("END OF SCOPE"); } \
    }; \
    ScopePrinter_##ClassName __printerInstance_##ClassName


/*
error: qualified-id in declaration before '(' token typically occurs 
when you attempt to define a class member function inside 
another function (like main()) or in an incorrect scope.
*/

//Concepts for defining a class or Struct
// Struct or Class
template <typename T>
concept CleanClass = std::is_class_v<std::remove_cvref_t<T>>;

namespace wglog
{

template<CleanClass DerClass>
class ClassTracker
{
  private:
    static inline uint64_t total_created_cnt = 0;
    static inline uint64_t ctor_cnt = 0;
    static inline uint64_t dtor_cnt = 0;
    static inline uint64_t cpy_cnt = 0;
    static inline uint64_t move_cnt = 0;
    static inline uint64_t assign_cpy_cnt = 0;
    static inline uint64_t assign_move_cnt = 0;

  protected:
    struct TrackerToken{};

    ClassTracker() 
    {
        fmt::println(stderr, "[FALLBACK WARNING] Please use Macros, to allow tracking this class!");
        fmt::println(stderr, "[FALLBACK WARNING] This is a std fallback");
    };

    ClassTracker(const ClassTracker&)
    {
        fmt::println(stderr, "[FALLBACK WARNING] Use Macros for COPY");
    }

    ClassTracker(ClassTracker&&) noexcept
    {
        fmt::println(stderr, "[FALLBACK WARNING] Use Macros for MOVE");
    }

    ClassTracker(TrackerToken)
    {
        ctor_cnt++;
        total_created_cnt++;
    }

    ~ClassTracker()
    {
        dtor_cnt++;
    }

    //Copy
    ClassTracker(TrackerToken, const ClassTracker&)
    {
        total_created_cnt++;
        cpy_cnt++;
    }

    ClassTracker& operator=(const ClassTracker&)
    {
        assign_cpy_cnt++;
        total_created_cnt++;
        return (*this);
    }

    //Move
    ClassTracker(TrackerToken, ClassTracker&&) noexcept
    {
        total_created_cnt++;
        move_cnt++;
    }

    ClassTracker& operator=(ClassTracker&&) noexcept
    {
        total_created_cnt ++;
        assign_move_cnt++;
        return (*this);
    }

    public:
    static void saveStats(const char* label, const std::source_location loc = std::source_location::current())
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
            "{:02}{:02} {:02}:{:02}:{:02}.{:06} {}:{}] {}\n",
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

    static fs::path createLogDir()
    {
        fs::path cwd = configLogger::Config::getInstance().log_dir;
        fs::path full_dir_path= cwd/WGLOG_DEFAULT/WGLOG_CLASS_LOGGER;

        try
        {
            full_dir_path = cwd/WGLOG_DEFAULT/WGLOG_CLASS_LOGGER;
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
        
        return full_dir_path;
    }

    static std::ofstream createLogFile(const fs::path& dirPath, const std::string& fileName)
    {
        fs::path filePath = dirPath / fileName;
        std::ofstream file(filePath, std::ios::out | std::ios::app);

        if (!file.is_open()) 
        {
            fmt::println(stderr, "Warning: Could not create file at {}", filePath.string());
        }

        return file;
    } 
};

}

template<typename Derived>
class BaseCrtp
{
  protected:
    struct TrackerToken {};

    // Standard fallback constructors
    BaseCrtp() {}
    ~BaseCrtp() { dtor_cnt++; }
    
    // Notifications for untracked actions
    BaseCrtp(const BaseCrtp&) { std::cout << "   [System] Untracked BaseCrtp Copy Ctor!\n"; }
    BaseCrtp(BaseCrtp&&) noexcept { std::cout << "   [System] Untracked BaseCrtp Move Ctor!\n"; }

    // Explicitly tracked actions routed through macros
    BaseCrtp(TrackerToken) { ctor_cnt++; total_created_cnt++; }
    BaseCrtp(TrackerToken, const BaseCrtp&) { cpy_cnt++; total_created_cnt++; }
    BaseCrtp(TrackerToken, const BaseCrtp&&) noexcept { move_cnt++; total_created_cnt++; }
    
    BaseCrtp& operator=(const BaseCrtp&) { assign_cpy_cnt++; return *this; }
    BaseCrtp& operator=(BaseCrtp&&) noexcept { assign_move_cnt++; return *this; }
    
  public:
    static void printStats(const char* label) {
        std::cout << "\n=== STATS: " << label << " ===\n"
                  << "  Constructors (TRACK_CTOR): " << ctor_cnt << "\n"
                  << "  Copies       (TRACK_COPY): " << cpy_cnt << "\n"
                  << "  Moves        (TRACK_MOVE): " << move_cnt << "\n"
                  << "  Copy Assigns (operator=) : " << assign_cpy_cnt << "\n"
                  << "  Move Assigns (operator=) : " << assign_move_cnt << "\n"
                  << "  Destructors  (~BaseCrtp) : " << dtor_cnt << "\n"
                  << "  Active Tracked Objects   : " << (total_created_cnt - dtor_cnt) << "\n"
                  << "====================================\n";
    }

    static void reset() {
        total_created_cnt = ctor_cnt = dtor_cnt = cpy_cnt = 
        move_cnt = assign_cpy_cnt = assign_move_cnt = 0;
    }
    
  private:
    static inline uint64_t total_created_cnt = 0;
    static inline uint64_t ctor_cnt = 0;
    static inline uint64_t dtor_cnt = 0;
    static inline uint64_t cpy_cnt = 0;
    static inline uint64_t move_cnt = 0;
    static inline uint64_t assign_cpy_cnt = 0;
    static inline uint64_t assign_move_cnt = 0;
};

// CORE FIXED MACROS
#define REGISTER_TRACKING(ClassName) \
    class ClassName : public BaseCrtp<ClassName> { \
    protected: \
        using TrackerBase = BaseCrtp<ClassName>; \
    public:

// Standard Tracked Constructor Definition
#define TRACK_CTOR(ClassName, ...) \
    ClassName(__VA_ARGS__) : TrackerBase(typename TrackerBase::TrackerToken{})
    
// --- Variant A: Custom Implementation (Leaves the method body open for { ... }) ---
#define TRACK_COPY(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy)
    
#define TRACK_MOVE(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other))

#define TRACK_ASSIGN_COPY(ClassName) \
    ClassName& operator=(const ClassName& rhs) { BaseCrtp<ClassName>::operator=(rhs);

#define TRACK_ASSIGN_MOVE(ClassName) \
    ClassName& operator=(ClassName&& rhs) noexcept { BaseCrtp<ClassName>::operator=(std::move(rhs));

// --- Variant B: Tracked Default Implementations (Self-closing blocks for simple member-wise fallback) ---
#define TRACK_COPY_DEFAULT(ClassName) \
    ClassName(const ClassName& cpy) : TrackerBase(typename TrackerBase::TrackerToken{}, cpy) {}

#define TRACK_MOVE_DEFAULT(ClassName) \
    ClassName(ClassName&& other) noexcept : TrackerBase(typename TrackerBase::TrackerToken{}, std::move(other)) {}

#define TRACK_ASSIGN_COPY_DEFAULT(ClassName) \
    ClassName& operator=(const ClassName& rhs) { BaseCrtp<ClassName>::operator=(rhs); return *this; }

#define TRACK_ASSIGN_MOVE_DEFAULT(ClassName) \
    ClassName& operator=(ClassName&& rhs) noexcept { BaseCrtp<ClassName>::operator=(std::move(rhs)); return *this; }

#define SCOPE_STATS_PRINTER(Label) \
    struct ScopePrinter { \
        const char* lbl; \
        ~ScopePrinter() { BaseCrtp<TrackedItem>::printStats(lbl); } \
    } __printerInstance{Label}
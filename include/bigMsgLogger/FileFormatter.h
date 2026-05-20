#pragma once
/*
As a temporary thing, lets open a file and connect
to a stream in cpp, and simple push it. We will make
it faster later.
*/

#include <iostream>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <filesystem>
#include <fmt/core.h>
#include <concepts>
#include "configured_files/config.h"

namespace fs = std::filesystem;

namespace wglog
{
    bool checkFilePermissionsAndStatus(const char*);
    struct WglogFile;
}

namespace wglog
{

template <typename T>
concept IsWglogFile = std::same_as<T, WglogFile>;

template <typename T>
concept FileChecker = std::is_convertible_v<T, const char*> 
                      || std::is_same_v<std::decay_t<T>, std::string>;

struct WglogFile
{
    template <typename T>
    requires FileChecker<T>
    explicit constexpr WglogFile(T&& file) : file_path(std::forward<T>(file))
    {}

    //TODO: Fix it for non-sense types.
    // template <typename T>
    // explicit WglogFile(T) = delete; 

    WglogFile(const WglogFile&) = default;
    WglogFile(WglogFile&&) noexcept = default;

    bool checkFileStatusRuntime()
    {
        if(!checkFilePermissionsAndStatus(file_path.c_str()))
            return false;
        
        std::error_code ec;
        fsz = fs::file_size(file_path, ec);
        if (ec)
        {
            fmt::println(stderr, "Some Unknown Error Occured when getting file size!");
            return false;
        }
        return true;
    }

    std::string file_path;
    std::uintmax_t fsz =0;
};

bool checkFilePermissionsAndStatus(const char* file)
{
    fs::path pth = file;
    fs::file_status stat = fs::status(pth);

    if (!fs::exists(stat))
        fmt::println(stderr, "File Doesn' Exist, Can't create Object!");
    if (fs::is_regular_file(stat))
        fmt::println(stderr, "Not a Regular File, Can't create Object!");

    fs::perms file_permission = stat.permissions();

    if ((file_permission & fs::perms::owner_read) == fs::perms::none) 
        fmt::println(stderr, "File Does not have read Permission, Can't create Object!");
    
    std::error_code ec;
    std::uintmax_t size = fs::file_size(pth, ec);
    if (ec) return false;
    fs::space_info info = fs::space(pth, ec);
    if (ec) return false;

    std::uintmax_t threshold = size % BLOCK_SIZE;
    if (info.available <= threshold) 
    {
        return false;
    }

    return true;
}

}


#pragma once
#include <string>
#include <vector>
#include "config/ConfigLogger.h" 

/*
- All the diff formats will be for msg that can go to glog
- There is only 1 format for File Msgs, as everything will be string or char array there. fmt will handle it
- Formats going to glog will have WGLOG_START ... WGLOG_END flags.
*/

namespace wglog
{

class FormatStrategy
{
  public:


    FormatStrategy() = default;
    virtual ~FormatStrategy() = default;

    FormatStrategy(const FormatStrategy&) = delete;
    FormatStrategy& operator=(const FormatStrategy&) = delete;

    FormatStrategy(FormatStrategy&&) noexcept = default;
    FormatStrategy& operator=(FormatStrategy&&) noexcept = default;

    virtual std::string_view format(std::vector<char>&, std::string_view) = 0;
};

}

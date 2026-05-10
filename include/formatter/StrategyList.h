#pragma once

#include <memory>
#include <fmt/core.h>
#include "PostFormatStrategy.h"
#include <vector>
#include <string>

namespace wglog
{
    class FormatStrategy;
}

namespace wglog
{

class StrategyList
{
  public:
    void set_strategy(std::unique_ptr<wglog::FormatStrategy> &&strategy);

    std::string_view formatCharBuffer(std::vector<char>&, std::string_view);
    
  private:
    std::unique_ptr<wglog::FormatStrategy> _strategy;
};

}

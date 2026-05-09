#pragma once

#include <memory>
#include <fmt/core.h>

namespace wglog
{

class StrategyList
{
  public:
    explicit StrategyList(std::unique_ptr<FormatStrategy> &&strategy);

    void set_strategy(std::unique_ptr<FormatStrategy> &&strategy);

    void formatThis() const;
    
  private:
    std::unique_ptr<FormatStrategy> strategy_;
};

}

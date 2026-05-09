#include "formatter/StrategyList.h"

namespace wglog
{
    StrategyList(std::unique_ptr<FormatStrategy> &&strategy = {}) : strategy_(std::move(strategy))
    {

    }

    void set_strategy(std::unique_ptr<FormatStrategy> &&strategy)
    {
        strategy_ = std::move(strategy);
    }

    void formatThis() const
    {
        if (strategy_) 
        {
            std::string result = strategy_->format();
        } 
        else 
        {
            fmt::println(stderr, "Format strategy missing, Can't format!");
        }
    }

}

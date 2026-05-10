#include "formatter/StrategyList.h"

namespace wglog
{

void StrategyList::set_strategy(std::unique_ptr<wglog::FormatStrategy> &&strategy)
{
    _strategy = std::move(strategy);
}

std::string_view StrategyList::formatCharBuffer(std::vector<char>& buff, std::string_view msg)
{
    if (_strategy)
    {
        return _strategy->format(buff, msg); //virtual dispatch happens here.
    }
    else
    {
        fmt::println(stderr, "Format strategy missing, Can't format!");
    }

    return {};
}

}

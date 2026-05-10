#pragma once

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <fmt/color.h>
#include <utility>
#include <concepts>
#include <type_traits>
#include "config/ConfigLogger.h"
#include "configured_files/config.h"

namespace wglog
{

template <typename T>
concept IsPair = requires(T t) {
    typename T::first_type;
    typename T::second_type;
    t.first;
    t.second;
};

//This wrapper owns T
// T is given a condition by is_pair trait type.
template <IsPair PairType>
struct WglogPair 
{
    const PairType& pair_ref; //ref to orig map
    WglogPair(const PairType& p) : pair_ref(p) {}
};

}

//Overriding fmt functions should be in outside namespace
template <typename PairType>
struct fmt::formatter<wglog::WglogPair<PairType>>
{
    constexpr auto parse(fmt::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    template <typename FormatContext>
    auto format(const wglog::WglogPair<PairType>& pair, FormatContext& ctx) const 
    {
        auto out = ctx.out();
        const auto& [key, value] = pair.pair_ref;

        out = fmt::format_to(out, "{}", fmt::styled("Pair:", fmt::emphasis::bold));

        out = fmt::format_to(out, "  {} : {}", 
            fmt::styled(key, fmt::fg(fmt::color::white)), 
            fmt::styled(value, fmt::fg(fmt::color::cyan)));

        return out;
    }
};


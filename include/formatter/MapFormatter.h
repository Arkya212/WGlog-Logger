#pragma once

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <fmt/color.h>
#include <map>
#include <type_traits>
#include "config/ConfigLogger.h"
#include "configured_files/config.h"

namespace wglog
{

// Traits
template <typename T>
struct is_map : std::false_type {};

//Map defn as per cppref
template <typename Key, typename Value, typename Compare, typename Alloc>
struct is_map<std::map<Key, Value, Compare, Alloc>> : std::true_type {};

template <typename T> 
inline constexpr bool is_map_v = is_map<T>::value; //created an alias.

//This wrapper owns T
// T is given a condition by is_map trait type.
template <typename MapType>
struct WglogMap 
{
    using OwnType = std::decay_t<MapType>;
    OwnType map_data; 

    template<typename U>
    explicit WglogMap(U&& v) : map_data(std::forward<U>(v)) {}
};

}

//Overriding fmt functions should be in outside namespace
template <typename MapType>
struct fmt::formatter<wglog::WglogMap<MapType>>
{
    constexpr auto parse(fmt::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    template <typename FormatContext>
    auto format(const wglog::WglogMap<MapType>& wrapper, FormatContext& ctx) const 
    {
        auto out = ctx.out();
        out = fmt::format_to(out, "{}", fmt::styled("Map Contents:", fmt::emphasis::bold));

        for (const auto& [key, value] : wrapper.map_data) 
        {
            out = fmt::format_to(out, "  {} : {}", 
                fmt::styled(key, fmt::fg(fmt::color::red)), 
                fmt::styled(value, fmt::fg(fmt::color::green)));
        }
        return out;
    }
};


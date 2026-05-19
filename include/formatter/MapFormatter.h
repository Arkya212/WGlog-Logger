#pragma once

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <fmt/color.h>
#include <map>
#include <type_traits>
#include "config/ConfigLogger.h"
#include "configured_files/config.h"

/*
Error Observed:
E20260511 18:49:17.311132 140163034521152 main.cpp:193] WLOG_START | User Alice uploaded files Vector: [1, 2, 3] with metadata Map Contents:  1 : one  2 : two  35;000;000m300;128;000mthree | WLOG_END

This Memory Leak Happens Because the lvalue
WERR(
        "User {} uploaded files {} with metadata {}",
        "Alice",
        v1,
        ordered_map
    );
std::map<int, std::string> ordered_map {
        {1, "one"},
        {2, "two"},
        {3, "three"}
    };
    
While std::decay_t<MapType> correctly makes the map itself an owned object, it does not fix the elements inside. If your map is a std::map<const char*, std::string_view>, those pointers/views still point to temporary memory that is destroyed before the log is printed.

To fix this, you must ensure the map's key and value types are also decayed to owned values.
*/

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

//Concept
/*
Types can be seen in Member type section in cppref
for diff containers. std::same_as compares two types
std::same_as(A,B) and returns true/false.

There are grouped types like value_type which is pair
of key,T. So, we can remove one type comparison.

To extend to unordered_map, we thus use the subset
of properties to match. We remove key_compare.

B/w std::map and std::unordered_map, 4 things are common
key_type, mapped_type, value_type, allocator_type
*/
template<typename T>
concept IsMap = requires(T t)
{
    typename T::key_type;
    typename T::mapped_type; //Member Type as per cppref. It is T itself
    typename T::value_type;
    typename T::allocator_type;
} && std::same_as<typename T::value_type, std::pair<const typename T::key_type, typename T::mapped_type>>;

//This wrapper owns T
// T is given a condition by is_map trait type.
template <IsMap MapType>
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
        // out = fmt::format_to(out, "{}", fmt::styled("Map Contents:", fmt::emphasis::bold));

        for (const auto& [key, value] : wrapper.map_data) 
        {
            out = fmt::format_to(out, "  {} : {}", 
                key, 
                value);
            // out = fmt::format_to(out, "  {} : {}", 
            //     fmt::styled(key, fmt::fg(fmt::color::red)), 
            //     fmt::styled(value, fmt::fg(fmt::color::green)));
        }
        return out;
    }
};


#pragma once

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <fmt/color.h>
#include <vector>
#include <type_traits>
#include "config/ConfigLogger.h"
#include "configured_files/config.h"

/*
https://wgml.pl/blog/formatting-user-defined-types-fmt#printing-out-a-custom-type

To define Custom Formatting styles
- Overload fmt::formatter for T
- rewrite parse() and format() under fmt::formatter<T>
- Use format_to() to hard code the logic.

- value_type is the member function inside STL containers to tell type of data
stored inside the container
- std::vector<int>::value_type is int
*/

// std::false_type is a helper class used in template codes
// to represent the boolean value false as a distinct type.

/*
Creating WglogVectorWrapper type is necessary
template <typename T> struct fmt::formatter<std::vector<T>>
defn might coincide with fmt::formatter defn, because it 
also parses vector. So, we make a struct and take the ownership
of the type.
*/

namespace wglog
{

// Traits
template <typename T>
struct is_vector : std::false_type {};

template <typename T>
struct is_vector<std::vector<T>> : std::true_type {};

template <typename T> 
inline constexpr bool is_vector_v = is_vector<T>::value;

/*
Reference Collapse rule: When a universal ref T&& gets an rvalue,
the type is resolved as a ref. So, inside T data is actually
vector<T>& data. Rvalue destroyed and ref is dangling causing a fault.

Fix, we create decay_t and store data there. This will strip & and &&
from T and store pure data.
*/
//This wrapper owns T
// T is given a condition by is_vector trait type.
template<typename T>
struct WglogVector 
{ 
    using OwnType = std::decay_t<T>; 
    OwnType data;

    // The constructor takes the universal ref and moves(for rvalue)/copies(for lvalues) it into 'data'
    template<typename U>
    explicit WglogVector(U&& v) : data(std::forward<U>(v)) {}

    //Crashing
    // explicit WglogVector(T&& v) : data(std::move(v)) {}
    // explicit WglogVector(const T& v) : data(v) {}
};

}

//Overriding fmt functions should be in outside namespace
template<typename T>
struct fmt::formatter<wglog::WglogVector<T>>
{
    constexpr auto parse(fmt::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    template <typename FormatContext>
    auto format(const wglog::WglogVector<T>& vec, FormatContext& ctx) const 
    {
        auto out = ctx.out();
        out = fmt::format_to(out, "{}", fmt::styled("Vector:", fmt::emphasis::bold));

        const auto& internal_vec = vec.data; 
        out = fmt::format_to(out, " {{");
        out = fmt::format_to(out, "{}", 
                            fmt::join(internal_vec.begin(), internal_vec.end(), ", "));
        // out = fmt::format_to(out, fmt::fg(fmt::color::yellow), "{}", 
        //                     fmt::join(internal_vec.begin(), internal_vec.end(), ", "));
        out = fmt::format_to(out, "}}");

        return out;

    }
};


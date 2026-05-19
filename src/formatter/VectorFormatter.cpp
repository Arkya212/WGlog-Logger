#include <string>

// static std::string applyVectorBold(const std::string& msg, fmt::color base_color)
// {
//     //TODO: If it is causing performance issues.
//     static const std::regex vector_pattern(R"(\bVector:)");
//     std::smatch match;
    
//     if (!std::regex_search(msg, match, vector_pattern)) {
//         return fmt::format(fmt::fg(base_color), "{}", msg);
//     }
    
//     // Build: before + bold(Vector:) + after
//     std::string result;
//     result += fmt::format(fmt::fg(base_color), "{}", msg.substr(0, match.position()));
//     result += fmt::format(fmt::fg(base_color) | fmt::emphasis::bold, "Vector:");
//     result += fmt::format(fmt::fg(base_color), "{}", msg.substr(match.position() + match.length()));
    
//     return result;
// }
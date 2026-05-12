#include "formatter/FileOutputFormatter.h"

namespace wglog
{

void wglog::WglogSink::send(google::LogSeverity severity, const char* /*full_filename*/,
                            const char* base_filename, int line,
                            const google::LogMessageTime& time, const char* message,
                            std::size_t message_len) 
{
    // CRITICAL: Use std::string_view to strip trailing ^@ null bytes
    std::string_view clean_msg(message, message_len);

    fmt::color text_color = fmt::color::white;
    char sev_prefix = 'I';

    if (severity == google::GLOG_INFO) 
    {
        text_color = fmt::color::green;
        sev_prefix = 'I';
    } 
    else if (severity == google::GLOG_WARNING) 
    {
        text_color = fmt::color::yellow;
        sev_prefix = 'W';
    } 
    else if (severity == google::GLOG_ERROR) 
    {
        text_color = fmt::color::red;
        sev_prefix = 'E';
    } 


    // Default Glog Format
    std::string colored_line = fmt::format(
        fg(text_color),
        "{} {:02}{:02} {:02}:{:02}:{:02}.{:06} {}:{}] {}\n",
        sev_prefix,
        time.month(), time.day(),
        time.hour(), time.min(), time.sec(), time.usec(),
        base_filename, line,
        clean_msg
    );
    
    //This enables printing
    fmt::print("{}", colored_line);
}


}  // namespace wglog


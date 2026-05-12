#include "formatter/FileOutputFormatter.h"

namespace wglog
{

/*
// Problem:
// fmt::styled() inserts ANSI reset sequences like "\033[0m".
// These resets clear the outer severity color applied by the sink,
// causing the remaining log message to lose INFO/WARN/ERROR coloring.
//
// Solution:
// Scan the formatted message and replace every ANSI reset with:
//     "\033[0m" + severity_color
// so the sink's severity color is restored after nested styling.

ANSI is: [start style] TEXT [end/reset style]
"\033[31mERROR\033[0m" means: [start red] ERROR [reset]

bcz \033[31m --> Red in ANSII

Nested styling problem:
[start green]
    [start bold]
        text
    [reset]
more text (This will kill bold and green)

Soln Don't reset    
Before:\033[32m ... \033[1mBold\033[0m text
After:\033[32m ... \033[1mBold\033[0m\033[32m text

\033[0m\033[32m - Clear all formatting and turn on green again.
*/

void restoreSeverityColor(std::string& msg,
                                 google::LogSeverity severity)
{
    std::string restore_color;

    switch (severity)
    {
        case google::GLOG_INFO:
            restore_color = "\033[32m";
            break;

        case google::GLOG_WARNING:
            restore_color = "\033[33m";
            break;

        case google::GLOG_ERROR:
            restore_color = "\033[31m";
            break;

        case google::GLOG_FATAL:
            restore_color = "\033[35m";
            break;

        default:
            restore_color = "\033[37m";
            break;
    }

    constexpr std::string_view reset = "\033[0m";

    std::size_t pos = 0;

    while ((pos = msg.find(reset, pos)) != std::string::npos)
    {
        msg.replace(
            pos,
            reset.size(),
            std::string(reset) + restore_color
        );

        pos += reset.size() + restore_color.size();
    }
}

void wglog::WglogSink::send(google::LogSeverity severity,
                            const char* /*full_filename*/,
                            const char* base_filename,
                            int line,
                            const google::LogMessageTime& time,
                            const char* message,
                            std::size_t message_len)
{
    std::string msg(message, message_len);

    restoreSeverityColor(msg, severity);

    fmt::color text_color = fmt::color::white;
    char sev_prefix = 'I';

    switch (severity)
    {
        case google::GLOG_INFO:
            text_color = fmt::color::green;
            sev_prefix = 'I';
            break;

        case google::GLOG_WARNING:
            text_color = fmt::color::yellow;
            sev_prefix = 'W';
            break;

        case google::GLOG_ERROR:
            text_color = fmt::color::red;
            sev_prefix = 'E';
            break;

        case google::GLOG_FATAL:
            text_color = fmt::color::magenta;
            sev_prefix = 'F';
            break;

        default:
            text_color = fmt::color::white;
            sev_prefix = 'I';
            break;
    }

    std::string colored_line = fmt::format(
        fg(text_color),
        "{} {:02}{:02} {:02}:{:02}:{:02}.{:06} {}:{}] {}\n",
        sev_prefix,
        time.month(),
        time.day(),
        time.hour(),
        time.min(),
        time.sec(),
        time.usec(),
        base_filename,
        line,
        msg
    );

    fmt::print("{}", colored_line);
}

}  // namespace wglog


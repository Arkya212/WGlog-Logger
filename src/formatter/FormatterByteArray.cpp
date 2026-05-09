#include "formatter/FormatterByteArray.h"

namespace wglog
{

/*
Formatting may lead to reallocation if buff size is not enough
We ensured this by having a check in LogStreamProxy.h, so
no additional copies need to be made here. Added additional err
msg just in case.
*/
void FormatByteArrayStrategy::format(std::vector<char>& buff, std::string_view& msg)
{
    std::string_view input_msg = msg;
    std::size_t old_capacity = buff.capacity();
    buff.clear(); // Doesn't change capacity

    fmt::format_to(std::back_inserter(buff), 
                "WLOG_START | {} | WLOG_END", input_msg);

    if(old_capacity != buff.capacity())
    {
        fmt::println(stderr, "Please reduce string length, Internal Buff overflow happened after formatting. May Crash...");
    }
    
    msg = std::string_view{buff.data(), buff.size()};
}

}

/*
If msg originally pointed to data inside buff, calling buff.clear() technically makes msg a dangling pointer immediately.Even if it's safe, you are using msg as the input and then immediately overwriting the output in the next line: msg = std::string_view{buff.data(), buff.size()}.
*/

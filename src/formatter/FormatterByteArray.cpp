#include "formatter/FormatterByteArray.h"

namespace wglog
{

/*
Formatting may lead to reallocation if buff size is not enough
We ensured this by having a check in LogStreamProxy.h, so
no additional copies need to be made here. Added additional err
msg just in case.
*/
std::string_view FormatByteArrayStrategy::format(std::vector<char>& buff, std::string_view input_msg)
{
    std::size_t old_capacity = buff.capacity();
    buff.clear(); // Doesn't change capacity but may reallocate

    /*
    Post Formatting Strategy is already handled inside send() function by glog.
    No need of this here
    */
    // fmt::format_to(std::back_inserter(buff), 
    //             "WGLOG_START | {} | WGLOG_END\n", input_msg); //TODO: Change this WLOG to WINFO, WFATAL depeding on severity

    if(old_capacity != buff.capacity())
    {
        fmt::println(stderr, "Please reduce string length, Internal Buff overflow happened after formatting. May Crash...");
    }
    return {buff.data(), buff.size()};
}

}

/*
If msg originally pointed to data inside buff, calling buff.clear() technically makes msg a dangling pointer immediately.Even if it's safe, you are using msg as the input and then immediately overwriting the output in the next line: msg = std::string_view{buff.data(), buff.size()}.
*/

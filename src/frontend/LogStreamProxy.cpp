#include <glog/logging.h>
#include "frontend/LogStreamProxy.h"
#include "formatter/FormaterBase.h"
#include <fmt/format.h>

wglog::LogStreamProxy::LogStreamProxy(Severity sev, 
                                      const char* file, 
                                      int line) : _severity(sev),
                                      _file(file), _line(line)
{
    _logbuf = std::make_unique<wglog::internal::LogBufferOut<char>>();
    _internal_stream = std::make_unique<std::ostream>(_logbuf.get());    
}

/*
calling glog here bcz of RAII.
Calling destructor means complete object ownership
has been taken, so we don't need to mess glog bcz of this.
*/

/*
https://nimrod.blog/posts/glog-source-code-reading/#how-the-log-macro-works

Tells about how the data is logged.
*/
wglog::LogStreamProxy::~LogStreamProxy()
{
    //flush small buffer of ostream
    _internal_stream->flush();
    std::vector<char>& _output_buffer = _logbuf->get_final_message();
    std::string_view glog_msg {_output_buffer.data(), _output_buffer.size()};
    _output_buffer.clear();

    // std::cout << "BUFFER SIZE BEFORE FORMATTING: " << _output_buffer.size() << "\n";
    // std::string temp;
    // for(auto ch: _output_buffer)
    // {
    //     temp += ch;
    // }
    // std::cout << "BUFFER SIZE BEFORE FORMATTING: " << temp << "\n";
    // std::cout << "BUFFER SIZE BEFORE FORMATTING: " << _output_buffer.size() << "\n";
    
    //Formatting to be added here
    fmt::format_to(std::back_inserter(_output_buffer),
                    "LOG_START | Data: {} | LOG_END", glog_msg);

    // std::string temp2;
    // for(auto ch: _output_buffer)
    // {
    //     temp2 += ch;
    // }
    // std::cout << "BUFFER SIZE AFTER FORMATTING: " << temp2 << "\n";
    // std::cout << "BUFFER SIZE: " << _output_buffer.size() << "\n";

    if(_output_buffer.size() < GLOG_MAX_SIZE)
    {
        google::LogMessage(_file, _line, static_cast<google::LogSeverity>(_severity)).stream() << glog_msg;
    }
    else
    {
        std::string temp = "Fuck you I am not logging this shit! ";
        google::LogMessage(_file, _line, static_cast<google::LogSeverity>(_severity)).stream() << temp;
    }
}

//Moving internal_stream is ostream, and its Not movable
// So wrap the resource tied to ostream and the ostream
// in unique_ptr to make it movable by default




#include <glog/logging.h>
#include "frontend/LogStreamProxy.h"
#include "formatter/PostFormatStrategy.h"
#include "formatter/FormatterByteArray.h"

wglog::LogStreamProxy::LogStreamProxy(Severity sev, 
                                      const char* file, 
                                      int line) : _severity(sev),
                                      _file(file), _line(line),
                                      _logbuf(std::make_unique<wglog::internal::LogBufferOut<char>>()),
                                      _internal_stream(std::make_unique<std::ostream>(_logbuf.get())),
                                      _byte_array_formatter(std::make_unique<wglog::StrategyList>())
{
    _byte_array_formatter->set_strategy(std::make_unique<wglog::FormatByteArrayStrategy>());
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

    // std::cout << "PRINTING BEFORE FORMATTING \n" << _output_buffer.size();
    // for(auto ele: _output_buffer) std::cout << ele << "\n";
    
    //Post Formatting just before logging.
    std::string_view original_msg(_output_buffer.data(), _output_buffer.size());
    // std::string_view glog_msg= _byte_array_formatter->formatCharBuffer(_output_buffer, original_msg);

    // std::string temp;
    // for(auto ele: _output_buffer)
    // {
    //     temp+=ele;
    // }
    // std::cout << "FORMATTED BUFFER: " << temp << "\n";

    // std::cout << "PRINTING AFTER FORMATTING \n" << _output_buffer.size();
    // std::cout << "MSG SIZE: "<<glog_msg.size() << "\n";


    if(original_msg.size() < GLOG_MAX_SIZE)
    {
        google::LogMessage(_file, _line, static_cast<google::LogSeverity>(_severity)).stream() << original_msg;
    }
    else
    {
        //TODO: mmap and get the file read logic here.
        std::string temp = "I am not logging this shit! ";
        google::LogMessage(_file, _line, static_cast<google::LogSeverity>(_severity)).stream() << temp;
    }
}

//Moving internal_stream is ostream, and its Not movable
// So wrap the resource tied to ostream and the ostream
// in unique_ptr to make it movable by default




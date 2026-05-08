#include <glog/logging.h>
#include "frontend/LogStreamProxy.h"
#include "formatter/FormaterBase.h"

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
    const std::vector<char>& msg = _logbuf->get_final_message();
    const std::string glog_msg {msg.begin(), msg.end()};

    //TODO: Formatting to be added here

    if (!msg.empty()) 
    {
        google::LogMessage(_file, _line, static_cast<google::LogSeverity>(_severity)).stream() << glog_msg;
    }
}

//Moving internal_stream is ostream, and its Not movable
// So wrap the resource tied to ostream and the ostream
// in unique_ptr to make it movable by default




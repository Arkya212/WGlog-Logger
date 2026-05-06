#include <glog/logging.h>
#include "frontend/LogStreamProxy.h"

wglog::LogStreamProxy::LogStreamProxy(Severity sev, 
                                      const char* file, 
                                      int line) : _severity(sev),
                                      _file(file), _line(line);
{
    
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
    google::LogMessage(this->_file, this->_line).stream() << _buff;
}

/*
Overloading the insertion operator for any type:
https://medium.com/@technologic/securely-overloading-friend-operator-for-template-class-t-32988bc228f5

Here, we want to support operator<<() for a class. So, we take diff approach called
Perfect Forwarding
*/

template<typename T>
wglog::LogStreamProxy::
LogStreamProxy& operator<<(T&& val)
{
    _internal_stream << std::forward<T>(val);
    _internal_stream.printBuffer();
    return *this;
}

void wglog::LogStreamProxy::flush()
{

}


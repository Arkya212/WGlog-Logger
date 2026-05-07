/*
Logger factory is defined here. It acts as factory
for LoggerProxy.cpp
*/
#include "config/LoggerFactory.h"
#include "config/Init.h"

void wglog::Logger::init(configLogger::Config& cfg)
{
    wglog::init(cfg);
}

// Factory to create the proxy
wglog::LogStreamProxy getStream(Severity severity, const char* file, int line) 
{
    return wglog::LogStreamProxy(severity, file, line);
}

/*
Logger factory is defined here. It acts as factory
for LoggerProxy.cpp
*/
#include "config/LoggerFactory.h"
#include "config/ConfigLogger.h"
#include "config/Init.h"

void wglog::Logger::init(configLogger::Config& cfg)
{
    wglog::init(cfg);
}

wglog::Logger::~Logger()
{
    google::RemoveLogSink(&(configLogger::Config::getInstance().wglog_sink));
}

// Factory to create the proxy
wglog::LogStreamProxy 
wglog::Logger::
getStream(Severity severity, const char* file, int line) 
{
    return wglog::LogStreamProxy(severity, file, line);
}

#pragma once

#include<string>

namespace wglog 
{
    class ScopedLog;
}

class wglog::ScopedLog 
{
public:
    explicit ScopedLog(std::string name);
    virtual ~ScopedLog();

private:
    std::string name_;
};

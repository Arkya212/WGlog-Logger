#pragma once

namespace wglog
{
    class RateLimiter;
}

class wglog::RateLimiter 
{
  private:
    int n_;
    
  public:
    explicit RateLimiter(int n);
    bool shouldLog();
};

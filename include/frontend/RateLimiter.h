#pragma once

/*
We assume that there won't be more than 4KB msg that occur frequently
and require logging.
It will be used for freq msg logging, like getting the timestamp and
and won't overpopulate log.

- So, a good support we give is to get the count (which potentially may overflow)
and the last timestamp we store for the occurance of the msg.
We log the msg once and then also store a copy of it in another 4KB Buffer
and then if repetition is there, then we can simply get the count and timestamp
and log the starting and ending time and the count to glog.

- Note: The start+end+count shouldn't be more than 4KB else we may loose precision
- Having a buffer is expensive, so just check the line numbers which is also not that
good for small loops. So, we can take an asynchrounous approach here, and log
a state.
- User will have both options to LOG and LOG_OPTI to get the lazy evaluation behaviour
- Once the logger hits a limit say 1k, then all of the states are flushed to a processor
which checks for repetition, and if not found, directly logs the time. This can delay
but under tight loop we only log time, and count that's it. LOG_OPTI will give
us this feature.
*/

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

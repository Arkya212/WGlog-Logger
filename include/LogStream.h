#pragma once

#include <glog/logging.h>
#include <sstream>

/*
#define WLOG(...)                          \
    do {                                   \
        std::ostringstream oss;            \
        (oss << ... << __VA_ARGS__);       \
        LOG(INFO) << oss.str();            \
    } while(0)

*/

template<typename... Args>
inline void WLOG(Args&&... args)
{
    std::ostringstream oss;
    (oss << ... << std::forward<Args>(args));
    LOG(INFO) << oss.str();
}

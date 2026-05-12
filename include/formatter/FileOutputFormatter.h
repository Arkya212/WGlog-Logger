#pragma once

#include <glog/logging.h>

#include <fmt/format.h>
#include <fmt/ranges.h>
#include <fmt/color.h>

namespace wglog 
{
    struct WglogSink : public google::LogSink 
    {
        void send(google::LogSeverity severity, const char* full_filename,
                  const char* base_filename, int line,
                  const google::LogMessageTime& time, const char* message,
                  std::size_t message_len) override;
    };
}

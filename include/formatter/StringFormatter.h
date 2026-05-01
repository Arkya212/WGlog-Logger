#pragma once

namespace wlog 
{

class LogStreamProxy;

void format(LogStreamProxy& stream, const std::string& value);
void format(LogStreamProxy& stream, const char* value);

}

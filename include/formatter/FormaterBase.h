#pragma once

namespace wlog 
{

class LogStreamProxy;

// generic fallback for any container
template<typename T>
void format(LogStreamProxy& stream, const T& value);

}

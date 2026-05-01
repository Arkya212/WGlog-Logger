#pragma once

namespace wlog 
{

class LogStreamProxy;

template<typename T>
void format_container(LogStreamProxy& stream, const T& value);

}

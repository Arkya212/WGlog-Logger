#pragma once

namespace wlog 
{

class LogStreamProxy;

template<typename MapType>
void format_map(LogStreamProxy& stream, const MapType& value);

}

#pragma once

namespace wlog 
{

class LogStreamProxy;

template<typename PairType>
void format_map(LogStreamProxy& stream, const PairType& value);

}

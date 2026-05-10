#include <vector>
#include "formatter/PostFormatStrategy.h"
#include <fmt/format.h>
#include <string>

namespace wglog
{

/*
Formatting may lead to reallocation if buff size is not enough
We ensured this by having a check in LogStreamProxy.h, so
no additional copies need to be made here. Added additional err
msg just in case.
*/
class FormatByteArrayStrategy : public FormatStrategy
{
  public:
    std::string_view format(std::vector<char>& buff, std::string_view msg) override;
};

}

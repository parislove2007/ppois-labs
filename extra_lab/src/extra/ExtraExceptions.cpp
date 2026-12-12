#include "extra/ExtraExceptions.h"

namespace extra
{

ExtraException::ExtraException(const std::string& message)
    : std::runtime_error(message)
{
}

EmptyHeapException::EmptyHeapException(const std::string& message)
    : ExtraException(message)
{
}

InvalidHandleException::InvalidHandleException(const std::string& message)
    : ExtraException(message)
{
}

InvalidKeyException::InvalidKeyException(const std::string& message)
    : ExtraException(message)
{
}

VertexNotFoundException::VertexNotFoundException(const std::string& message)
    : ExtraException(message)
{
}

}

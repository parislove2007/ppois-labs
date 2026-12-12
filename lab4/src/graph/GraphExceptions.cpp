#include "graph/GraphExceptions.h"

namespace graph
{

GraphException::GraphException(const std::string& message)
    : std::runtime_error(message)
{
}

DuplicateVertexException::DuplicateVertexException(const std::string& message)
    : GraphException(message)
{
}

DuplicateEdgeException::DuplicateEdgeException(const std::string& message)
    : GraphException(message)
{
}

VertexNotFoundException::VertexNotFoundException(const std::string& message)
    : GraphException(message)
{
}

EdgeNotFoundException::EdgeNotFoundException(const std::string& message)
    : GraphException(message)
{
}

IteratorException::IteratorException(const std::string& message)
    : GraphException(message)
{
}

}

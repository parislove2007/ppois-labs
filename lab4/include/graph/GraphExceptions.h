#pragma once

#include <stdexcept>
#include <string>

namespace graph
{

/**
 * @brief Базовое исключение контейнера графа.
 *
 * От него наследуются все ошибочные ситуации: дубликаты вершин и
 * рёбер, обращения к отсутствующим элементам и некорректные
 * операции с итераторами.
 */
class GraphException : public std::runtime_error
{
public:
    /**
     * @brief Создаёт исключение.
     * @param message Текст сообщения об ошибке.
     */
    explicit GraphException(const std::string& message);
};

/** @brief Попытка добавить вершину, которая уже есть в графе. */
class DuplicateVertexException : public GraphException
{
public:
    explicit DuplicateVertexException(const std::string& message);
};

/** @brief Попытка добавить ребро, которое уже есть в графе. */
class DuplicateEdgeException : public GraphException
{
public:
    explicit DuplicateEdgeException(const std::string& message);
};

/** @brief Обращение к вершине, которой нет в графе. */
class VertexNotFoundException : public GraphException
{
public:
    explicit VertexNotFoundException(const std::string& message);
};

/** @brief Обращение к ребру, которого нет в графе. */
class EdgeNotFoundException : public GraphException
{
public:
    explicit EdgeNotFoundException(const std::string& message);
};

/** @brief Операция с итератором за пределами допустимого диапазона. */
class IteratorException : public GraphException
{
public:
    explicit IteratorException(const std::string& message);
};

}

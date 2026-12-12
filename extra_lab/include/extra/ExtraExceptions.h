#pragma once

#include <stdexcept>
#include <string>

namespace extra
{

/**
 * @brief Базовое исключение дополнительной лабораторной работы.
 */
class ExtraException : public std::runtime_error
{
public:
    explicit ExtraException(const std::string& message);
};

/**
 * @brief Попытка извлечь или прочитать минимум пустой Фибоначчиевой кучи.
 */
class EmptyHeapException : public ExtraException
{
public:
    explicit EmptyHeapException(const std::string& message);
};

/**
 * @brief Передан пустой или недействительный дескриптор узла кучи.
 */
class InvalidHandleException : public ExtraException
{
public:
    explicit InvalidHandleException(const std::string& message);
};

/**
 * @brief Новый ключ в decreaseKey больше текущего значения узла.
 */
class InvalidKeyException : public ExtraException
{
public:
    explicit InvalidKeyException(const std::string& message);
};

/**
 * @brief Обращение к отсутствующей вершине графа при запуске BFS.
 */
class VertexNotFoundException : public ExtraException
{
public:
    explicit VertexNotFoundException(const std::string& message);
};

}

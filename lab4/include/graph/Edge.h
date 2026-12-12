#pragma once

#include <iosfwd>
#include <utility>

namespace graph
{

/**
 * @brief Ориентированное ребро графа — пара значений вершин.
 *
 * Обёртка смыслового аналога std::pair<T, T>: хранит копии значений
 * вершин-концов. Неизменяемый объект-значение. Упорядочение
 * лексикографическое: сначала источник, затем цель.
 *
 * @tparam T Тип значения вершины; требуются operator== и operator<.
 */
template <typename T>
class Edge
{
public:
    /**
     * @brief Создаёт ребро.
     * @param from Значение вершины-источника.
     * @param to Значение вершины-цели.
     */
    Edge(T from, T to);

    /** @return Значение вершины-источника. */
    const T& from() const noexcept;

    /** @return Значение вершины-цели. */
    const T& to() const noexcept;

    bool operator==(const Edge& other) const;

    bool operator!=(const Edge& other) const;

    bool operator<(const Edge& other) const;

private:
    T from_;
    T to_;
};

/**
 * @brief Печатает ребро в виде «from -> to».
 *
 * Требуется operator<< для типа T.
 */
template <typename T>
std::ostream& operator<<(std::ostream& os, const Edge<T>& edge);

template <typename T>
Edge<T>::Edge(T from, T to)
    : from_(std::move(from)),
      to_(std::move(to))
{
}

template <typename T>
const T& Edge<T>::from() const noexcept
{
    return from_;
}

template <typename T>
const T& Edge<T>::to() const noexcept
{
    return to_;
}

template <typename T>
bool Edge<T>::operator==(const Edge& other) const
{
    return from_ == other.from_ && to_ == other.to_;
}

template <typename T>
bool Edge<T>::operator!=(const Edge& other) const
{
    return !(*this == other);
}

template <typename T>
bool Edge<T>::operator<(const Edge& other) const
{
    if (from_ < other.from_)
    {
        return true;
    }
    if (other.from_ < from_)
    {
        return false;
    }
    return to_ < other.to_;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Edge<T>& edge)
{
    os << edge.from() << " -> " << edge.to();
    return os;
}

}

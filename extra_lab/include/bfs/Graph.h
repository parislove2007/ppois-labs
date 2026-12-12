#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <ostream>
#include <vector>

#include "extra/ExtraExceptions.h"

namespace bfs
{

/**
 * @brief Граф на списках смежности для демонстрации алгоритма BFS.
 *
 * Поддерживает ориентированный и неориентированный режимы. Соседи
 * каждой вершины хранятся в порядке добавления без дубликатов, что
 * делает обход в ширину полностью детерминированным.
 *
 * @tparam T Тип вершины (требуются operator< и operator==).
 */
template <typename T>
class Graph
{
public:
    /**
     * @brief Создаёт пустой граф.
     * @param directed true — ориентированный, false — неориентированный.
     */
    explicit Graph(bool directed = false) noexcept
        : directed_(directed)
    {
    }

    /** @return true, если граф ориентированный. */
    bool isDirected() const noexcept
    {
        return directed_;
    }

    /** @return Число вершин графа. */
    std::size_t vertexCount() const noexcept
    {
        return adjacency_.size();
    }

    /** @return Число рёбер графа. */
    std::size_t edgeCount() const noexcept
    {
        return edgeCount_;
    }

    /** @return true, если вершина присутствует в графе. */
    bool hasVertex(const T& vertex) const
    {
        return adjacency_.find(vertex) != adjacency_.end();
    }

    /** @return true, если ребро from -> to присутствует в графе. */
    bool hasEdge(const T& from, const T& to) const
    {
        const auto it = adjacency_.find(from);
        if (it == adjacency_.end())
        {
            return false;
        }
        const auto& list = it->second;
        return std::find(list.begin(), list.end(), to) != list.end();
    }

    /** @brief Добавляет вершину, если её ещё нет в графе. */
    void addVertex(const T& vertex)
    {
        adjacency_.try_emplace(vertex);
    }

    /**
     * @brief Добавляет ребро между вершинами (создавая их при необходимости).
     * @param from Начальная вершина.
     * @param to Конечная вершина.
     */
    void addEdge(const T& from, const T& to)
    {
        addVertex(from);
        addVertex(to);
        if (hasEdge(from, to))
        {
            return;
        }
        adjacency_[from].push_back(to);
        if (!directed_ && !(from == to))
        {
            adjacency_[to].push_back(from);
        }
        ++edgeCount_;
    }

    /**
     * @brief Возвращает список смежных вершин.
     * @throws extra::VertexNotFoundException Если вершины нет в графе.
     */
    const std::vector<T>& neighbors(const T& vertex) const
    {
        const auto it = adjacency_.find(vertex);
        if (it == adjacency_.end())
        {
            throw extra::VertexNotFoundException("Вершина отсутствует в графе");
        }
        return it->second;
    }

    /** @return Отсортированный список всех вершин графа. */
    std::vector<T> vertices() const
    {
        std::vector<T> result;
        result.reserve(adjacency_.size());
        std::transform(adjacency_.begin(), adjacency_.end(), std::back_inserter(result),
                       [](const auto& entry) { return entry.first; });
        return result;
    }

    /** @brief Удаляет все вершины и рёбра графа. */
    void clear() noexcept
    {
        adjacency_.clear();
        edgeCount_ = 0;
    }

private:
    bool directed_ = false;
    std::map<T, std::vector<T>> adjacency_;
    std::size_t edgeCount_ = 0;
};

/** @brief Печатает списки смежности графа. */
template <typename T>
std::ostream& operator<<(std::ostream& os, const Graph<T>& graph)
{
    os << (graph.isDirected() ? "DirectedGraph{" : "UndirectedGraph{");
    const std::vector<T> all = graph.vertices();
    for (std::size_t i = 0; i < all.size(); ++i)
    {
        if (i > 0)
        {
            os << "; ";
        }
        os << all[i] << ": [";
        const std::vector<T>& list = graph.neighbors(all[i]);
        for (std::size_t j = 0; j < list.size(); ++j)
        {
            if (j > 0)
            {
                os << ", ";
            }
            os << list[j];
        }
        os << "]";
    }
    os << "}";
    return os;
}

}

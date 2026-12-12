#pragma once

#include <algorithm>
#include <cstddef>
#include <map>
#include <queue>
#include <vector>

#include "bfs/Graph.h"
#include "extra/ExtraExceptions.h"

namespace bfs
{

/**
 * @brief Результат обхода графа в ширину (BFS).
 *
 * @tparam T Тип вершины графа.
 */
template <typename T>
struct BfsResult
{
    /** @brief Порядок посещения вершин по слоям удалённости от старта. */
    std::vector<T> order;

    /** @brief Кратчайшее расстояние (в рёбрах) от стартовой вершины. */
    std::map<T, std::size_t> distances;

    /** @brief Предшественник каждой посещённой вершины (кроме стартовой). */
    std::map<T, T> parents;
};

/**
 * @brief Выполняет поиск в ширину (BFS) из заданной стартовой вершины.
 *
 * Алгоритм обходит граф слоями с помощью очереди FIFO (std::queue):
 * сначала все вершины на расстоянии 1 от start, затем на расстоянии 2 и т.д.
 * Временная сложность: O(V + E); пространственная: O(V).
 *
 * @tparam T Тип вершины.
 * @param graph Исходный граф.
 * @param start Стартовая вершина обхода.
 * @return Порядок обхода, кратчайшие расстояния и дерево предшественников.
 * @throws extra::VertexNotFoundException Если стартовой вершины нет в графе.
 */
template <typename T>
BfsResult<T> breadthFirstSearch(const Graph<T>& graph, const T& start)
{
    if (!graph.hasVertex(start))
    {
        throw extra::VertexNotFoundException("Стартовая вершина отсутствует в графе");
    }
    BfsResult<T> result;
    std::queue<T> frontier;
    result.distances.emplace(start, 0);
    frontier.push(start);

    while (!frontier.empty())
    {
        const T current = frontier.front();
        frontier.pop();
        result.order.push_back(current);
        const std::size_t nextDistance = result.distances[current] + 1;
        for (const T& neighbor : graph.neighbors(current))
        {
            if (result.distances.try_emplace(neighbor, nextDistance).second)
            {
                result.parents.emplace(neighbor, current);
                frontier.push(neighbor);
            }
        }
    }
    return result;
}

/**
 * @brief Находит кратчайший по числу рёбер путь между двумя вершинами.
 *
 * @return Последовательность вершин от start до target, либо пустой вектор,
 *         если target недостижима из start.
 * @throws extra::VertexNotFoundException Если одной из вершин нет в графе.
 */
template <typename T>
std::vector<T> shortestPath(const Graph<T>& graph, const T& start, const T& target)
{
    if (!graph.hasVertex(start) || !graph.hasVertex(target))
    {
        throw extra::VertexNotFoundException("Начальная или конечная вершина отсутствует в графе");
    }
    const BfsResult<T> result = breadthFirstSearch(graph, start);
    if (result.distances.find(target) == result.distances.end())
    {
        return {};
    }
    std::vector<T> path;
    T current = target;
    while (!(current == start))
    {
        path.push_back(current);
        current = result.parents.at(current);
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

/**
 * @brief Проверяет достижимость вершины target из start с помощью BFS.
 * @throws extra::VertexNotFoundException Если одной из вершин нет в графе.
 */
template <typename T>
bool isReachable(const Graph<T>& graph, const T& start, const T& target)
{
    if (!graph.hasVertex(start) || !graph.hasVertex(target))
    {
        throw extra::VertexNotFoundException("Вершина отсутствует в графе");
    }
    const BfsResult<T> result = breadthFirstSearch(graph, start);
    return result.distances.find(target) != result.distances.end();
}

/**
 * @brief Находит все компоненты связности неориентированного графа серией BFS.
 * @param graph Исходный граф.
 * @return Список компонент, каждая представлена вектором её вершин.
 */
template <typename T>
std::vector<std::vector<T>> connectedComponents(const Graph<T>& graph)
{
    std::vector<std::vector<T>> components;
    std::map<T, bool> visited;
    for (const T& vertex : graph.vertices())
    {
        if (visited[vertex])
        {
            continue;
        }
        const BfsResult<T> result = breadthFirstSearch(graph, vertex);
        for (const T& reached : result.order)
        {
            visited[reached] = true;
        }
        components.push_back(result.order);
    }
    return components;
}

}

#pragma once

#include "graph/GraphExceptions.h"

namespace graph
{

namespace detail
{

template <typename T>
struct VertexNode;

/**
 * @brief Узел списка исходящих рёбер вершины (структура Вирта).
 *
 * Внутренний тип представления графа: наружу не выходит, доступен
 * только контейнеру Graph и его итераторам.
 */
template <typename T>
struct EdgeNode
{
    /** @brief Вершина, в которую ведёт ребро. */
    VertexNode<T>* target = nullptr;

    /** @brief Следующее исходящее ребро той же вершины-источника. */
    EdgeNode<T>* next = nullptr;
};

/**
 * @brief Узел списка вершин графа (структура Вирта).
 *
 * Значение вершины и голова её списка исходящих рёбер.
 */
template <typename T>
struct VertexNode
{
    /** @brief Значение, хранимое в вершине. */
    T value{};

    /** @brief Голова списка исходящих рёбер; nullptr, если рёбер нет. */
    EdgeNode<T>* firstEdge = nullptr;

    /** @brief Следующая вершина графа. */
    VertexNode<T>* next = nullptr;
};

/**
 * @brief Первая в порядке списка вершина, у которой есть рёбра.
 * @param head Голова списка вершин.
 * @return Узел вершины или nullptr, если рёбер в графе нет.
 */
template <typename T>
VertexNode<T>* firstVertexWithEdges(VertexNode<T>* head)
{
    for (VertexNode<T>* node = head; node != nullptr; node = node->next)
    {
        if (node->firstEdge != nullptr)
        {
            return node;
        }
    }
    return nullptr;
}

/**
 * @brief Последняя в порядке списка вершина, у которой есть рёбра.
 * @param head Голова списка вершин.
 * @return Узел вершины или nullptr, если рёбер в графе нет.
 */
template <typename T>
VertexNode<T>* lastVertexWithEdges(VertexNode<T>* head)
{
    VertexNode<T>* last = nullptr;
    for (VertexNode<T>* node = head; node != nullptr; node = node->next)
    {
        if (node->firstEdge != nullptr)
        {
            last = node;
        }
    }
    return last;
}

/**
 * @brief Последнее ребро в списке вершины.
 * @param vertex Вершина, у которой есть хотя бы одно ребро.
 */
template <typename T>
EdgeNode<T>* lastEdgeOf(VertexNode<T>* vertex)
{
    EdgeNode<T>* edge = vertex->firstEdge;
    while (edge->next != nullptr)
    {
        edge = edge->next;
    }
    return edge;
}

/**
 * @brief Ребро, предшествующее заданному в списке вершины.
 * @param vertex Вершина-владелец списка.
 * @param edge Ребро, перед которым ищется предыдущее.
 */
template <typename T>
EdgeNode<T>* previousEdgeOf(VertexNode<T>* vertex, EdgeNode<T>* edge)
{
    EdgeNode<T>* previous = vertex->firstEdge;
    while (previous->next != edge)
    {
        previous = previous->next;
    }
    return previous;
}

/**
 * @brief Ближайшая предшествующая вершина, у которой есть рёбра.
 * @param head Голова списка вершин.
 * @param current Вершина, перед которой ведётся поиск.
 * @return Узел вершины или nullptr, если таких вершин до неё нет.
 */
template <typename T>
VertexNode<T>* previousVertexWithEdges(VertexNode<T>* head, VertexNode<T>* current)
{
    VertexNode<T>* previous = nullptr;
    for (VertexNode<T>* node = head; node != nullptr && node != current; node = node->next)
    {
        if (node->firstEdge != nullptr)
        {
            previous = node;
        }
    }
    return previous;
}

/**
 * @brief Сдвигает позицию (vertex, edge) на одно ребро вперёд.
 *
 * Позиция задаёт ребро edge в списке вершины vertex. Когда рёбра у
 * вершины заканчиваются, переход происходит к следующей вершине с
 * рёбрами; позиция (nullptr, nullptr) означает конец обхода.
 *
 * @param vertex Вершина текущей позиции; обновляется.
 * @param edge Ребро текущей позиции; обновляется.
 */
template <typename T>
void advanceCursor(VertexNode<T>*& vertex, EdgeNode<T>*& edge)
{
    edge = edge->next;
    while (edge == nullptr)
    {
        vertex = vertex->next;
        if (vertex == nullptr)
        {
            return;
        }
        edge = vertex->firstEdge;
    }
}

/**
 * @brief Сдвигает позицию (vertex, edge) на одно ребро назад.
 *
 * Обратный переход к предыдущему ребру общего порядка обхода. Из
 * позиции конца попадает на последнее ребро графа. Списки структуры
 * Вирта однонаправленные, поэтому поиск идёт обходом от головы.
 *
 * @param head Голова списка вершин.
 * @param vertex Вершина текущей позиции; обновляется.
 * @param edge Ребро текущей позиции; обновляется.
 * @throws IteratorException Если позиция уже была перед началом
 *         обхода или в графе нет рёбер.
 */
template <typename T>
void retreatCursor(VertexNode<T>* head, VertexNode<T>*& vertex, EdgeNode<T>*& edge)
{
    if (vertex == nullptr)
    {
        vertex = lastVertexWithEdges(head);
        if (vertex == nullptr)
        {
            throw IteratorException("Декремент итератора рёбер в графе без рёбер");
        }
        edge = lastEdgeOf(vertex);
        return;
    }
    if (edge != vertex->firstEdge)
    {
        edge = previousEdgeOf(vertex, edge);
        return;
    }
    VertexNode<T>* previous = previousVertexWithEdges(head, vertex);
    if (previous == nullptr)
    {
        throw IteratorException("Декремент итератора рёбер перед началом диапазона");
    }
    vertex = previous;
    edge = lastEdgeOf(previous);
}

}

}

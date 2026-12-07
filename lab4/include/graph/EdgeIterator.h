#pragma once

#include <iterator>
#include <type_traits>

#include "graph/Edge.h"
#include "graph/GraphExceptions.h"
#include "graph/GraphNodes.h"

namespace graph
{

template <typename T>
class Graph;

/**
 * @brief Двунаправленный итератор по всем рёбрам графа.
 *
 * Рёбра обходятся в порядке добавления: сначала исходящие рёбра
 * первой вершины списка, затем — следующей и так далее. Разыменование
 * даёт ребро-пару значений Edge<T>; operator-> не предоставляется,
 * потому что значение ребра вычисляется при разыменовании и временно.
 *
 * Константная модификация порождается параметром шаблона,
 * reverse-модификация — адаптером std::reverse_iterator.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class EdgeIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = Edge<T>;
    using reference = Edge<T>;
    using pointer = void;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату edgesEnd(). */
    EdgeIteratorT() noexcept = default;

    /** @brief Ребро как пара значений вершин-концов. */
    Edge<T> operator*() const
    {
        requireValidPosition();
        return Edge<T>(currentVertex_->value, currentEdge_->target->value);
    }

    EdgeIteratorT& operator++()
    {
        requireValidPosition();
        detail::advanceCursor(currentVertex_, currentEdge_);
        return *this;
    }

    EdgeIteratorT operator++(int)
    {
        EdgeIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    EdgeIteratorT& operator--()
    {
        detail::retreatCursor(head_, currentVertex_, currentEdge_);
        return *this;
    }

    EdgeIteratorT operator--(int)
    {
        EdgeIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const EdgeIteratorT& other) const noexcept
    {
        return currentVertex_ == other.currentVertex_ && currentEdge_ == other.currentEdge_;
    }

    bool operator!=(const EdgeIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    template <typename U, bool OtherConst>
    friend class EdgeIteratorT;

    EdgeIteratorT(detail::VertexNode<T>* head, detail::VertexNode<T>* vertex, detail::EdgeNode<T>* edge) noexcept
        : head_(head),
          currentVertex_(vertex),
          currentEdge_(edge)
    {
    }

    void requireValidPosition() const
    {
        if (currentVertex_ == nullptr || currentEdge_ == nullptr)
        {
            throw IteratorException("Операция с итератором рёбер за концом диапазона");
        }
    }

    detail::VertexNode<T>* head_ = nullptr;
    detail::VertexNode<T>* currentVertex_ = nullptr;
    detail::EdgeNode<T>* currentEdge_ = nullptr;
};

}

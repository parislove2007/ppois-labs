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
 * @brief Двунаправленный итератор по рёбрам, инцидентным вершине.
 *
 * Ребро ориентированного графа инцидентно вершине, если вершина —
 * его источник или цель. Обход идёт в общем порядке рёбер графа,
 * неинцидентные рёбра пропускаются. Разыменование даёт пару значений
 * Edge<T>. Константная модификация — параметром шаблона,
 * reverse-модификация — адаптером std::reverse_iterator.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class IncidentEdgeIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = Edge<T>;
    using reference = Edge<T>;
    using pointer = void;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату incidentEdgesEnd(). */
    IncidentEdgeIteratorT() noexcept = default;

    /** @brief Инцидентное ребро как пара значений вершин-концов. */
    Edge<T> operator*() const
    {
        requireValidPosition();
        return Edge<T>(currentVertex_->value, currentEdge_->target->value);
    }

    IncidentEdgeIteratorT& operator++()
    {
        requireValidPosition();
        detail::advanceCursor(currentVertex_, currentEdge_);
        while (currentVertex_ != nullptr && !isIncident())
        {
            detail::advanceCursor(currentVertex_, currentEdge_);
        }
        return *this;
    }

    IncidentEdgeIteratorT operator++(int)
    {
        IncidentEdgeIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    IncidentEdgeIteratorT& operator--()
    {
        detail::retreatCursor(head_, currentVertex_, currentEdge_);
        while (!isIncident())
        {
            detail::retreatCursor(head_, currentVertex_, currentEdge_);
        }
        return *this;
    }

    IncidentEdgeIteratorT operator--(int)
    {
        IncidentEdgeIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const IncidentEdgeIteratorT& other) const noexcept
    {
        return currentVertex_ == other.currentVertex_ && currentEdge_ == other.currentEdge_;
    }

    bool operator!=(const IncidentEdgeIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    template <typename U, bool OtherConst>
    friend class IncidentEdgeIteratorT;

    IncidentEdgeIteratorT(detail::VertexNode<T>* head, detail::VertexNode<T>* base,
                          detail::VertexNode<T>* vertex, detail::EdgeNode<T>* edge) noexcept
        : head_(head),
          base_(base),
          currentVertex_(vertex),
          currentEdge_(edge)
    {
    }

    /** @brief Итератор начала: первая инцидентная позиция обхода. */
    static IncidentEdgeIteratorT makeBegin(detail::VertexNode<T>* head, detail::VertexNode<T>* base)
    {
        IncidentEdgeIteratorT result(head, base, detail::firstVertexWithEdges(head), nullptr);
        if (result.currentVertex_ != nullptr)
        {
            result.currentEdge_ = result.currentVertex_->firstEdge;
        }
        while (result.currentVertex_ != nullptr && !result.isIncident())
        {
            detail::advanceCursor(result.currentVertex_, result.currentEdge_);
        }
        return result;
    }

    void requireValidPosition() const
    {
        if (currentVertex_ == nullptr || currentEdge_ == nullptr)
        {
            throw IteratorException("Операция с итератором инцидентных рёбер за концом диапазона");
        }
    }

    bool isIncident() const noexcept
    {
        if (currentVertex_ == nullptr)
        {
            return false;
        }
        return currentVertex_ == base_ || currentEdge_->target == base_;
    }

    detail::VertexNode<T>* head_ = nullptr;
    detail::VertexNode<T>* base_ = nullptr;
    detail::VertexNode<T>* currentVertex_ = nullptr;
    detail::EdgeNode<T>* currentEdge_ = nullptr;
};

}

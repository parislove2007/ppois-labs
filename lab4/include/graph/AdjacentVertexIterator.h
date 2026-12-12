#pragma once

#include <iterator>
#include <type_traits>

#include "graph/GraphExceptions.h"
#include "graph/GraphNodes.h"

namespace graph
{

template <typename T>
class Graph;

/**
 * @brief Двунаправленный итератор по вершинам, смежным данной.
 *
 * Смежные вершины ориентированного графа — цели исходящих рёбер
 * заданной вершины, то есть её список смежности. Порядок обхода —
 * порядок добавления рёбер. Константная модификация — параметром
 * шаблона, reverse-модификация — адаптером std::reverse_iterator.
 *
 * Список смежности однонаправленный, поэтому декремент ищет
 * предыдущее ребро обходом от головы списка — O(out) на операцию.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class AdjacentVertexIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату adjacentEnd(). */
    AdjacentVertexIteratorT() noexcept = default;

    /** @brief Значение смежной вершины. */
    reference operator*() const
    {
        requireValidPosition();
        return currentEdge_->target->value;
    }

    /** @brief Доступ к значению смежной вершины через указатель. */
    pointer operator->() const
    {
        requireValidPosition();
        return &currentEdge_->target->value;
    }

    AdjacentVertexIteratorT& operator++()
    {
        requireValidPosition();
        currentEdge_ = currentEdge_->next;
        return *this;
    }

    AdjacentVertexIteratorT operator++(int)
    {
        AdjacentVertexIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    AdjacentVertexIteratorT& operator--()
    {
        stepBackward();
        return *this;
    }

    AdjacentVertexIteratorT operator--(int)
    {
        AdjacentVertexIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const AdjacentVertexIteratorT& other) const noexcept
    {
        return base_ == other.base_ && currentEdge_ == other.currentEdge_;
    }

    bool operator!=(const AdjacentVertexIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    template <typename U, bool OtherConst>
    friend class AdjacentVertexIteratorT;

    AdjacentVertexIteratorT(detail::VertexNode<T>* base, detail::EdgeNode<T>* edge) noexcept
        : base_(base),
          currentEdge_(edge)
    {
    }

    void requireValidPosition() const
    {
        if (currentEdge_ == nullptr)
        {
            throw IteratorException("Операция с итератором смежных вершин за концом диапазона");
        }
    }

    void stepBackward()
    {
        if (currentEdge_ == nullptr)
        {
            if (base_ == nullptr || base_->firstEdge == nullptr)
            {
                throw IteratorException("Декремент итератора смежных вершин в пустом списке");
            }
            currentEdge_ = detail::lastEdgeOf(base_);
            return;
        }
        if (currentEdge_ == base_->firstEdge)
        {
            throw IteratorException("Декремент итератора смежных вершин перед началом диапазона");
        }
        currentEdge_ = detail::previousEdgeOf(base_, currentEdge_);
    }

    detail::VertexNode<T>* base_ = nullptr;
    detail::EdgeNode<T>* currentEdge_ = nullptr;
};

}

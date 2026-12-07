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
 * @brief Однонаправленный итератор по вершинам, смежным данной.
 *
 * Дополнительная модификация по подсказке варианта 2.1.12: списки
 * смежности структуры Вирта однонаправленные, поэтому естественный
 * обход — только вперёд. Reverse-модификация невозможна по
 * определению: у итератора нет декремента.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class AdjacentVertexForwardIteratorT
{
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату forwardAdjacentEnd(). */
    AdjacentVertexForwardIteratorT() noexcept = default;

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

    AdjacentVertexForwardIteratorT& operator++()
    {
        requireValidPosition();
        currentEdge_ = currentEdge_->next;
        return *this;
    }

    AdjacentVertexForwardIteratorT operator++(int)
    {
        AdjacentVertexForwardIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    bool operator==(const AdjacentVertexForwardIteratorT& other) const noexcept
    {
        return base_ == other.base_ && currentEdge_ == other.currentEdge_;
    }

    bool operator!=(const AdjacentVertexForwardIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    template <typename U, bool OtherConst>
    friend class AdjacentVertexForwardIteratorT;

    AdjacentVertexForwardIteratorT(detail::VertexNode<T>* base, detail::EdgeNode<T>* edge) noexcept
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

    detail::VertexNode<T>* base_ = nullptr;
    detail::EdgeNode<T>* currentEdge_ = nullptr;
};

}

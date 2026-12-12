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
 * @brief Двунаправленный итератор по вершинам графа.
 *
 * Обходит список вершин структуры Вирта в порядке добавления.
 * Константная модификация порождается параметром шаблона:
 * разыменование даёт const T&. Reverse-модификация строится
 * обобщённым адаптером std::reverse_iterator поверх этого итератора.
 *
 * Список вершин однонаправленный, поэтому декремент ищет предыдущий
 * узел обходом от головы списка — O(V) на операцию.
 *
 * @tparam T Тип значения вершины.
 * @tparam IsConst Константность итератора.
 */
template <typename T, bool IsConst = false>
class VertexIteratorT
{
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using reference = std::conditional_t<IsConst, const T&, T&>;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using difference_type = std::ptrdiff_t;

    /** @brief Итератор конца; равен результату verticesEnd(). */
    VertexIteratorT() noexcept = default;

    /** @brief Значение вершины. */
    reference operator*() const
    {
        requireValidPosition();
        return current_->value;
    }

    /** @brief Доступ к значению вершины через указатель. */
    pointer operator->() const
    {
        requireValidPosition();
        return &current_->value;
    }

    VertexIteratorT& operator++()
    {
        requireValidPosition();
        current_ = current_->next;
        return *this;
    }

    VertexIteratorT operator++(int)
    {
        VertexIteratorT previous(*this);
        ++(*this);
        return previous;
    }

    VertexIteratorT& operator--()
    {
        stepBackward();
        return *this;
    }

    VertexIteratorT operator--(int)
    {
        VertexIteratorT previous(*this);
        --(*this);
        return previous;
    }

    bool operator==(const VertexIteratorT& other) const noexcept
    {
        return current_ == other.current_;
    }

    bool operator!=(const VertexIteratorT& other) const noexcept
    {
        return !(*this == other);
    }

private:
    friend class Graph<T>;

    template <typename U, bool OtherConst>
    friend class VertexIteratorT;

    VertexIteratorT(detail::VertexNode<T>* head, detail::VertexNode<T>* current) noexcept
        : head_(head),
          current_(current)
    {
    }

    void requireValidPosition() const
    {
        if (current_ == nullptr)
        {
            throw IteratorException("Операция с итератором вершин за концом диапазона");
        }
    }

    void stepBackward()
    {
        if (current_ == nullptr)
        {
            if (head_ == nullptr)
            {
                throw IteratorException("Декремент итератора вершин в пустом графе");
            }
            detail::VertexNode<T>* last = head_;
            while (last->next != nullptr)
            {
                last = last->next;
            }
            current_ = last;
            return;
        }
        if (current_ == head_)
        {
            throw IteratorException("Декремент итератора вершин перед началом диапазона");
        }
        detail::VertexNode<T>* previous = head_;
        while (previous->next != current_)
        {
            previous = previous->next;
        }
        current_ = previous;
    }

    detail::VertexNode<T>* head_ = nullptr;
    detail::VertexNode<T>* current_ = nullptr;
};

}

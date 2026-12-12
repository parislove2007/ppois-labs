#pragma once

#include <cstddef>
#include <utility>

namespace heap
{

namespace detail
{

/**
 * @brief Внутренний узел дерева Фибоначчиевой кучи.
 *
 * Соседи одного уровня (корни или дети одного родителя) связаны в
 * циклический двусвязный список через left и right. Поле marked
 * фиксирует потерю одного ребёнка для каскадного вырезания.
 *
 * @tparam T Тип ключа узла.
 */
template <typename T>
struct FibonacciNode
{
    /** @brief Значение ключа узла. */
    T key;

    /** @brief Число непосредственных детей узла. */
    std::size_t degree = 0;

    /** @brief Признак потери одного ребёнка после прикрепления к родителю. */
    bool marked = false;

    /** @brief Родительский узел (nullptr для корней). */
    FibonacciNode* parent = nullptr;

    /** @brief Один из дочерних узлов (nullptr, если детей нет). */
    FibonacciNode* child = nullptr;

    /** @brief Левый сосед в циклическом списке одного уровня. */
    FibonacciNode* left = nullptr;

    /** @brief Правый сосед в циклическом списке одного уровня. */
    FibonacciNode* right = nullptr;

    explicit FibonacciNode(T value)
        : key(std::move(value)),
          left(this),
          right(this)
    {
    }
};

/**
 * @brief Вставляет одиночный узел слева от указанной позиции циклического списка.
 * @param listHead Указатель на любой узел списка (или nullptr, если список пуст).
 * @param node Вставляемый одиночный узел.
 */
template <typename T>
void insertIntoList(FibonacciNode<T>*& listHead, FibonacciNode<T>* node) noexcept
{
    if (listHead == nullptr)
    {
        node->left = node;
        node->right = node;
        listHead = node;
        return;
    }
    node->left = listHead->left;
    node->right = listHead;
    listHead->left->right = node;
    listHead->left = node;
}

/**
 * @brief Исключает узел из циклического списка, не освобождая его память.
 * @param listHead Голова списка; обнуляется, если удалён последний элемент.
 * @param node Исключаемый узел.
 */
template <typename T>
void removeFromList(FibonacciNode<T>*& listHead, FibonacciNode<T>* node) noexcept
{
    if (node->right == node)
    {
        listHead = nullptr;
    }
    else
    {
        node->left->right = node->right;
        node->right->left = node->left;
        if (listHead == node)
        {
            listHead = node->right;
        }
    }
    node->left = node;
    node->right = node;
}

/**
 * @brief Склеивает два непустых циклических двусвязных списка за O(1).
 * @param first Первый список.
 * @param second Второй список.
 */
template <typename T>
void spliceLists(FibonacciNode<T>* first, FibonacciNode<T>* second) noexcept
{
    FibonacciNode<T>* firstLast = first->left;
    FibonacciNode<T>* secondLast = second->left;
    firstLast->right = second;
    second->left = firstLast;
    secondLast->right = first;
    first->left = secondLast;
}

}

}

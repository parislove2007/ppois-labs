#pragma once

#include <cstddef>
#include <ostream>
#include <utility>
#include <vector>

#include "extra/ExtraExceptions.h"
#include "heap/FibonacciNode.h"

namespace heap
{

template <typename T>
class FibonacciHeap;

/**
 * @brief Инкапсулированный дескриптор узла Фибоначчиевой кучи.
 *
 * Позволяет вызывать decreaseKey и remove за амортизированное O(1) и O(log n)
 * без раскрытия внутренних указателей структуры.
 *
 * @tparam T Тип ключа узла.
 */
template <typename T>
class NodeHandle
{
public:
    /** @brief Создаёт пустой (недействительный) дескриптор. */
    NodeHandle() noexcept = default;

    /** @return true, если дескриптор указывает на узел. */
    bool valid() const noexcept
    {
        return node_ != nullptr;
    }

    /** @return true, если два дескриптора указывают на один и тот же узел. */
    bool operator==(const NodeHandle& other) const noexcept
    {
        return node_ == other.node_;
    }

    /**
     * @brief Возвращает текущий ключ узла.
     * @throws extra::InvalidHandleException Если дескриптор пуст.
     */
    const T& key() const
    {
        if (node_ == nullptr)
        {
            throw extra::InvalidHandleException("Обращение к пустому дескриптору узла");
        }
        return node_->key;
    }

private:
    friend class FibonacciHeap<T>;

    explicit NodeHandle(detail::FibonacciNode<T>* node) noexcept
        : node_(node)
    {
    }

    detail::FibonacciNode<T>* node_ = nullptr;
};

/**
 * @brief Фибоначчиева min-куча — обобщённый контейнер с ленивым слиянием деревьев.
 *
 * Поддерживаемые амортизированные сложности:
 * - insert, minimum, merge, decreaseKey: O(1);
 * - extractMin, remove: O(log n).
 *
 * Инварианты структуры:
 * 1) свойство min-кучи: ключ родителя не превосходит ключа любого ребёнка;
 * 2) корни деревьев связаны в циклический двусвязный список, min_ указывает на минимум;
 * 3) после consolidate() степени всех корней попарно различны;
 * 4) некорневой узел теряет не более одного ребёнка до каскадного вырезания (marked).
 *
 * @tparam T Тип ключа. Требуется operator< (для печати — operator<<).
 */
template <typename T>
class FibonacciHeap
{
public:
    using value_type = T;
    using size_type = std::size_t;
    using Handle = NodeHandle<T>;

    /** @brief Создаёт пустую кучу. */
    FibonacciHeap() noexcept = default;

    /** @brief Глубокая копия всей структуры деревьев кучи. */
    FibonacciHeap(const FibonacciHeap& other)
        : size_(other.size_)
    {
        if (other.min_ != nullptr)
        {
            min_ = cloneRing(other.min_, nullptr);
        }
    }

    /** @brief Перенос владения за O(1); источник остаётся пустым. */
    FibonacciHeap(FibonacciHeap&& other) noexcept
        : min_(other.min_),
          size_(other.size_)
    {
        other.min_ = nullptr;
        other.size_ = 0;
    }

    /** @brief Освобождает все узлы кучи. */
    ~FibonacciHeap()
    {
        clear();
    }

    /** @brief Присваивание копированием (copy-and-swap). */
    FibonacciHeap& operator=(const FibonacciHeap& other)
    {
        FibonacciHeap temporary(other);
        swap(temporary);
        return *this;
    }

    /** @brief Присваивание переносом за O(1). */
    FibonacciHeap& operator=(FibonacciHeap&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            min_ = other.min_;
            size_ = other.size_;
            other.min_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    /** @brief Обменивает содержимое двух куч за O(1). */
    void swap(FibonacciHeap& other) noexcept
    {
        std::swap(min_, other.min_);
        std::swap(size_, other.size_);
    }

    /** @return true, если в куче нет элементов. */
    bool empty() const noexcept
    {
        return min_ == nullptr;
    }

    /** @return Общее число узлов в куче. */
    size_type size() const noexcept
    {
        return size_;
    }

    /** @brief Удаляет все узлы кучи. */
    void clear() noexcept
    {
        destroyRing(min_);
        min_ = nullptr;
        size_ = 0;
    }

    /**
     * @brief Вставляет новый ключ в список корней за O(1).
     * @param key Добавляемое значение.
     * @return Дескриптор созданного узла для decreaseKey и remove.
     */
    Handle insert(const T& key)
    {
        auto* node = new detail::FibonacciNode<T>(key);
        if (min_ == nullptr)
        {
            min_ = node;
        }
        else
        {
            detail::insertIntoList(min_, node);
            if (node->key < min_->key)
            {
                min_ = node;
            }
        }
        ++size_;
        return Handle(node);
    }

    /**
     * @brief Возвращает минимальный ключ за O(1).
     * @throws extra::EmptyHeapException Если куча пуста.
     */
    const T& minimum() const
    {
        if (min_ == nullptr)
        {
            throw extra::EmptyHeapException("Нельзя получить минимум пустой кучи");
        }
        return min_->key;
    }

    /**
     * @brief Возвращает дескриптор минимального узла за O(1).
     * @throws extra::EmptyHeapException Если куча пуста.
     */
    Handle minimumHandle() const
    {
        if (min_ == nullptr)
        {
            throw extra::EmptyHeapException("Нельзя получить минимум пустой кучи");
        }
        return Handle(min_);
    }

    /**
     * @brief Сливает другую кучу в текущую за O(1); источник становится пустым.
     * @param other Присоединяемая куча.
     */
    void merge(FibonacciHeap& other) noexcept
    {
        if (this == &other || other.min_ == nullptr)
        {
            return;
        }
        if (min_ == nullptr)
        {
            min_ = other.min_;
        }
        else
        {
            detail::spliceLists(min_, other.min_);
            if (other.min_->key < min_->key)
            {
                min_ = other.min_;
            }
        }
        size_ += other.size_;
        other.min_ = nullptr;
        other.size_ = 0;
    }

    /**
     * @brief Извлекает минимальный ключ и уплотняет список корней (consolidate).
     * @return Минимальный элемент кучи.
     * @throws extra::EmptyHeapException Если куча пуста.
     */
    T extractMin()
    {
        if (min_ == nullptr)
        {
            throw extra::EmptyHeapException("Нельзя извлечь минимум из пустой кучи");
        }
        detail::FibonacciNode<T>* extracted = min_;
        promoteChildrenToRoots(extracted);
        if (extracted->right == extracted)
        {
            min_ = nullptr;
        }
        else
        {
            detail::removeFromList(min_, extracted);
            consolidate();
        }
        T result = std::move(extracted->key);
        delete extracted;
        --size_;
        return result;
    }

    /**
     * @brief Уменьшает ключ узла и восстанавливает инвариант вырезанием.
     * @param handle Дескриптор изменяемого узла.
     * @param newKey Новое значение ключа (не больше текущего).
     * @throws extra::InvalidHandleException Если дескриптор пуст.
     * @throws extra::InvalidKeyException Если новый ключ больше старого.
     */
    void decreaseKey(Handle handle, const T& newKey)
    {
        detail::FibonacciNode<T>* node = requireNode(handle);
        if (node->key < newKey)
        {
            throw extra::InvalidKeyException("Новый ключ больше текущего значения узла");
        }
        node->key = newKey;
        detail::FibonacciNode<T>* parent = node->parent;
        if (parent != nullptr && node->key < parent->key)
        {
            cut(node, parent);
            cascadingCut(parent);
        }
        if (node->key < min_->key)
        {
            min_ = node;
        }
    }

    /**
     * @brief Удаляет произвольный узел по дескриптору без требования -inf для типа T.
     * @param handle Дескриптор удаляемого узла.
     * @throws extra::InvalidHandleException Если дескриптор пуст.
     */
    void remove(Handle handle)
    {
        detail::FibonacciNode<T>* node = requireNode(handle);
        detail::FibonacciNode<T>* parent = node->parent;
        if (parent != nullptr)
        {
            cut(node, parent);
            cascadingCut(parent);
        }
        min_ = node;
        extractMin();
    }

    /** @return Число деревьев в списке корней. */
    size_type rootCount() const noexcept
    {
        if (min_ == nullptr)
        {
            return 0;
        }
        size_type count = 0;
        const detail::FibonacciNode<T>* current = min_;
        do
        {
            ++count;
            current = current->right;
        }
        while (current != min_);
        return count;
    }

    /** @return Ключи корней деревьев (в порядке обхода списка корней от min_). */
    std::vector<T> rootKeys() const
    {
        std::vector<T> result;
        if (min_ == nullptr)
        {
            return result;
        }
        const detail::FibonacciNode<T>* current = min_;
        do
        {
            result.push_back(current->key);
            current = current->right;
        }
        while (current != min_);
        return result;
    }

    /** @return Все ключи кучи в порядке обхода деревьев в глубину. */
    std::vector<T> keys() const
    {
        std::vector<T> result;
        result.reserve(size_);
        collectKeys(min_, result);
        return result;
    }

private:
    using Node = detail::FibonacciNode<T>;

    static Node* requireNode(Handle handle)
    {
        if (handle.node_ == nullptr)
        {
            throw extra::InvalidHandleException("Передан пустой дескриптор узла");
        }
        return handle.node_;
    }

    void promoteChildrenToRoots(Node* parent) noexcept
    {
        if (parent->child == nullptr)
        {
            return;
        }
        Node* child = parent->child;
        const size_type count = parent->degree;
        for (size_type i = 0; i < count; ++i)
        {
            Node* nextChild = child->right;
            child->parent = nullptr;
            child->marked = false;
            detail::insertIntoList(min_, child);
            child = nextChild;
        }
        parent->child = nullptr;
        parent->degree = 0;
    }

    static void ensureCapacity(std::vector<Node*>& degreeTable, size_type degree)
    {
        if (degree >= degreeTable.size())
        {
            degreeTable.resize(degree + 1, nullptr);
        }
    }

    void consolidate()
    {
        std::vector<Node*> degreeTable;
        const std::vector<Node*> roots = collectRing(min_);
        for (Node* root : roots)
        {
            Node* current = root;
            size_type degree = current->degree;
            ensureCapacity(degreeTable, degree);
            while (degreeTable[degree] != nullptr)
            {
                Node* other = degreeTable[degree];
                if (other->key < current->key)
                {
                    std::swap(current, other);
                }
                linkSubtree(other, current);
                degreeTable[degree] = nullptr;
                ++degree;
                ensureCapacity(degreeTable, degree);
            }
            degreeTable[degree] = current;
        }
        rebuildRootList(degreeTable);
    }

    static void linkSubtree(Node* child, Node* parent) noexcept
    {
        child->parent = parent;
        child->marked = false;
        child->left = child;
        child->right = child;
        detail::insertIntoList(parent->child, child);
        ++parent->degree;
    }

    void rebuildRootList(const std::vector<Node*>& degreeTable) noexcept
    {
        min_ = nullptr;
        for (Node* root : degreeTable)
        {
            if (root == nullptr)
            {
                continue;
            }
            root->parent = nullptr;
            root->left = root;
            root->right = root;
            if (min_ == nullptr)
            {
                min_ = root;
            }
            else
            {
                detail::insertIntoList(min_, root);
                if (root->key < min_->key)
                {
                    min_ = root;
                }
            }
        }
    }

    void cut(Node* child, Node* parent) noexcept
    {
        detail::removeFromList(parent->child, child);
        --parent->degree;
        child->parent = nullptr;
        child->marked = false;
        detail::insertIntoList(min_, child);
    }

    void cascadingCut(Node* node) noexcept
    {
        Node* parent = node->parent;
        if (parent == nullptr)
        {
            return;
        }
        if (!node->marked)
        {
            node->marked = true;
            return;
        }
        cut(node, parent);
        cascadingCut(parent);
    }

    static std::vector<Node*> collectRing(Node* head)
    {
        std::vector<Node*> nodes;
        if (head == nullptr)
        {
            return nodes;
        }
        Node* current = head;
        do
        {
            nodes.push_back(current);
            current = current->right;
        }
        while (current != head);
        return nodes;
    }

    static void collectKeys(const Node* head, std::vector<T>& out)
    {
        if (head == nullptr)
        {
            return;
        }
        const Node* current = head;
        do
        {
            out.push_back(current->key);
            collectKeys(current->child, out);
            current = current->right;
        }
        while (current != head);
    }

    static Node* cloneRing(const Node* head, Node* parent)
    {
        Node* clonedHead = nullptr;
        const Node* current = head;
        do
        {
            auto* copy = new Node(current->key);
            copy->degree = current->degree;
            copy->marked = current->marked;
            copy->parent = parent;
            if (current->child != nullptr)
            {
                copy->child = cloneRing(current->child, copy);
            }
            detail::insertIntoList(clonedHead, copy);
            current = current->right;
        }
        while (current != head);
        return clonedHead;
    }

    static void destroyRing(Node* head) noexcept
    {
        if (head == nullptr)
        {
            return;
        }
        Node* current = head;
        do
        {
            Node* next = current->right;
            destroyRing(current->child);
            delete current;
            current = next;
        }
        while (current != head);
    }

    Node* min_ = nullptr;
    size_type size_ = 0;
};

/**
 * @brief Печатает сводку о Фибоначчиевой куче: размер, минимум и корни деревьев.
 */
template <typename T>
std::ostream& operator<<(std::ostream& os, const FibonacciHeap<T>& heap)
{
    os << "FibonacciHeap{size: " << heap.size();
    if (!heap.empty())
    {
        os << ", min: " << heap.minimum() << ", roots: [";
        const std::vector<T> roots = heap.rootKeys();
        for (std::size_t i = 0; i < roots.size(); ++i)
        {
            if (i > 0)
            {
                os << ", ";
            }
            os << roots[i];
        }
        os << "]";
    }
    os << "}";
    return os;
}

}

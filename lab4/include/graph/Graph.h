#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ostream>
#include <utility>
#include <vector>

#include "graph/AdjacentVertexForwardIterator.h"
#include "graph/AdjacentVertexIterator.h"
#include "graph/Edge.h"
#include "graph/EdgeIterator.h"
#include "graph/GraphExceptions.h"
#include "graph/GraphNodes.h"
#include "graph/IncidentEdgeIterator.h"
#include "graph/VertexIterator.h"

namespace graph
{

/**
 * @brief Ориентированный граф — обобщённый контейнер (структура Вирта).
 *
 * Представление — структура Вирта: однонаправленный список вершин,
 * каждая вершина держит однонаправленный список исходящих рёбер.
 * Внутреннее представление наружу не раскрывается — только методы
 * и итераторы. Петли разрешены, кратные рёбра запрещены.
 *
 * Для каждой группы обхода предоставляются обычная, константная,
 * reverse- и константная reverse-модификация итератора. Reverse
 * строится обобщённым адаптером std::reverse_iterator. Для смежных
 * вершин дополнительно есть однонаправленный итератор (вариант
 * 2.1.12); reverse-модификация его невозможна из-за отсутствия
 * декремента.
 *
 * @tparam T Тип значения вершины. Требуются operator== (проверки
 *         присутствия) и operator< (упорядочение при сравнении
 *         графов); для печати — operator<<.
 */
template <typename T>
class Graph
{
public:
    /** @brief Тип хранимого значения вершины. */
    using value_type = T;

    /** @brief Тип количественных характеристик графа. */
    using size_type = std::size_t;

    using VertexIterator = VertexIteratorT<T>;
    using ConstVertexIterator = VertexIteratorT<T, true>;
    using ReverseVertexIterator = std::reverse_iterator<VertexIterator>;
    using ConstReverseVertexIterator = std::reverse_iterator<ConstVertexIterator>;

    using EdgeIterator = EdgeIteratorT<T>;
    using ConstEdgeIterator = EdgeIteratorT<T, true>;
    using ReverseEdgeIterator = std::reverse_iterator<EdgeIterator>;
    using ConstReverseEdgeIterator = std::reverse_iterator<ConstEdgeIterator>;

    using IncidentEdgeIterator = IncidentEdgeIteratorT<T>;
    using ConstIncidentEdgeIterator = IncidentEdgeIteratorT<T, true>;
    using ReverseIncidentEdgeIterator = std::reverse_iterator<IncidentEdgeIterator>;
    using ConstReverseIncidentEdgeIterator = std::reverse_iterator<ConstIncidentEdgeIterator>;

    using AdjacentVertexIterator = AdjacentVertexIteratorT<T>;
    using ConstAdjacentVertexIterator = AdjacentVertexIteratorT<T, true>;
    using ReverseAdjacentVertexIterator = std::reverse_iterator<AdjacentVertexIterator>;
    using ConstReverseAdjacentVertexIterator = std::reverse_iterator<ConstAdjacentVertexIterator>;

    using AdjacentVertexForwardIterator = AdjacentVertexForwardIteratorT<T>;
    using ConstAdjacentVertexForwardIterator = AdjacentVertexForwardIteratorT<T, true>;

    /** @brief Создаёт пустой граф. */
    Graph() noexcept = default;

    /** @brief Глубокая копия: порядок вершин и рёбер сохраняется. */
    Graph(const Graph& other)
        : Graph()
    {
        for (ConstVertexIterator it = other.cVerticesBegin(); it != other.cVerticesEnd(); ++it)
        {
            addVertex(*it);
        }
        for (ConstEdgeIterator it = other.cEdgesBegin(); it != other.cEdgesEnd(); ++it)
        {
            const Edge<T> edge = *it;
            addEdge(edge.from(), edge.to());
        }
    }

    /** @brief Перенос представления; граф-источник остаётся пустым. */
    Graph(Graph&& other) noexcept
        : first_(other.first_),
          vertexCount_(other.vertexCount_),
          edgeCount_(other.edgeCount_)
    {
        other.first_ = nullptr;
        other.vertexCount_ = 0;
        other.edgeCount_ = 0;
    }

    /** @brief Освобождает все вершины и рёбра. */
    ~Graph()
    {
        destroyNodes();
    }

    /** @brief Присваивание копированием (copy-and-swap). */
    Graph& operator=(const Graph& other)
    {
        Graph temporary(other);
        swap(temporary);
        return *this;
    }

    /** @brief Присваивание переносом; источник остаётся пустым. */
    Graph& operator=(Graph&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            first_ = other.first_;
            vertexCount_ = other.vertexCount_;
            edgeCount_ = other.edgeCount_;
            other.first_ = nullptr;
            other.vertexCount_ = 0;
            other.edgeCount_ = 0;
        }
        return *this;
    }

    /** @brief Обмен внутренним представлением двух графов. */
    void swap(Graph& other) noexcept
    {
        std::swap(first_, other.first_);
        std::swap(vertexCount_, other.vertexCount_);
        std::swap(edgeCount_, other.edgeCount_);
    }

    /** @return true, если граф пуст (нет ни одной вершины). */
    bool empty() const noexcept
    {
        return vertexCount_ == 0;
    }

    /** @brief Удаляет все вершины и рёбра. */
    void clear() noexcept
    {
        destroyNodes();
    }

    /** @return true, если вершина с таким значением есть. */
    bool containsVertex(const T& value) const
    {
        return findNode(value) != nullptr;
    }

    /** @return true, если ребро из from в to есть. */
    bool containsEdge(const T& from, const T& to) const
    {
        const detail::VertexNode<T>* source = findNode(from);
        if (source == nullptr)
        {
            return false;
        }
        const detail::VertexNode<T>* target = findNode(to);
        if (target == nullptr)
        {
            return false;
        }
        return findEdgeNode(source, target) != nullptr;
    }

    /** @return Число вершин. */
    size_type vertexCount() const noexcept
    {
        return vertexCount_;
    }

    /** @return Число рёбер. */
    size_type edgeCount() const noexcept
    {
        return edgeCount_;
    }

    /**
     * @brief Число исходящих рёбер вершины.
     * @throws VertexNotFoundException Если вершины нет.
     */
    size_type outDegree(const T& value) const
    {
        const detail::VertexNode<T>* node = requireNode(value);
        size_type result = 0;
        for (const detail::EdgeNode<T>* edge = node->firstEdge; edge != nullptr; edge = edge->next)
        {
            ++result;
        }
        return result;
    }

    /**
     * @brief Число входящих рёбер вершины.
     * @throws VertexNotFoundException Если вершины нет.
     */
    size_type inDegree(const T& value) const
    {
        const detail::VertexNode<T>* target = requireNode(value);
        size_type result = 0;
        for (const detail::VertexNode<T>* source = first_; source != nullptr; source = source->next)
        {
            for (const detail::EdgeNode<T>* edge = source->firstEdge; edge != nullptr; edge = edge->next)
            {
                if (edge->target == target)
                {
                    ++result;
                }
            }
        }
        return result;
    }

    /**
     * @brief Полная степень вершины: сумма входящих и исходящих.
     * @throws VertexNotFoundException Если вершины нет.
     */
    size_type degree(const T& value) const
    {
        return inDegree(value) + outDegree(value);
    }

    /**
     * @brief Степень ребра — число различных вершин на его концах:
     *        петля — 1, обычное ребро — 2.
     * @throws EdgeNotFoundException Если ребра нет.
     */
    size_type edgeDegree(const T& from, const T& to) const
    {
        if (!containsEdge(from, to))
        {
            throw EdgeNotFoundException("Ребро отсутствует в графе");
        }
        return from == to ? 1 : 2;
    }

    /** @return Итератор на вершину со значением; конец — если вершины нет. */
    VertexIterator findVertex(const T& value)
    {
        return VertexIterator(first_, findNode(value));
    }

    /** @return Константный итератор на вершину; конец — если вершины нет. */
    ConstVertexIterator findVertex(const T& value) const
    {
        return ConstVertexIterator(first_, findNode(value));
    }

    /** @return Итератор на ребро; конец — если ребра нет. */
    EdgeIterator findEdge(const T& from, const T& to)
    {
        detail::VertexNode<T>* source = findNode(from);
        if (source == nullptr)
        {
            return edgesEnd();
        }
        const detail::VertexNode<T>* target = findNode(to);
        if (target == nullptr)
        {
            return edgesEnd();
        }
        detail::EdgeNode<T>* edge = findEdgeNode(source, target);
        if (edge == nullptr)
        {
            return edgesEnd();
        }
        return EdgeIterator(first_, source, edge);
    }

    /** @return Константный итератор на ребро; конец — если ребра нет. */
    ConstEdgeIterator findEdge(const T& from, const T& to) const
    {
        detail::VertexNode<T>* source = findNode(from);
        if (source == nullptr)
        {
            return cEdgesEnd();
        }
        const detail::VertexNode<T>* target = findNode(to);
        if (target == nullptr)
        {
            return cEdgesEnd();
        }
        detail::EdgeNode<T>* edge = findEdgeNode(source, target);
        if (edge == nullptr)
        {
            return cEdgesEnd();
        }
        return ConstEdgeIterator(first_, source, edge);
    }

    /**
     * @brief Добавляет вершину в конец списка вершин.
     * @throws DuplicateVertexException Если вершина уже есть.
     */
    void addVertex(const T& value)
    {
        if (containsVertex(value))
        {
            throw DuplicateVertexException("Вершина уже есть в графе");
        }
        auto* node = new detail::VertexNode<T>{value, nullptr, nullptr};
        if (first_ == nullptr)
        {
            first_ = node;
        }
        else
        {
            detail::VertexNode<T>* last = first_;
            while (last->next != nullptr)
            {
                last = last->next;
            }
            last->next = node;
        }
        ++vertexCount_;
    }

    /**
     * @brief Добавляет ребро в конец списка исходящих рёбер вершины from.
     * @throws VertexNotFoundException Если одной из вершин нет.
     * @throws DuplicateEdgeException Если ребро уже есть.
     */
    void addEdge(const T& from, const T& to)
    {
        detail::VertexNode<T>* source = requireNode(from);
        // cppcheck-suppress constVariablePointer
        // указатель сохраняется в создаваемом узле ребра
        detail::VertexNode<T>* target = requireNode(to);
        if (findEdgeNode(source, target) != nullptr)
        {
            throw DuplicateEdgeException("Ребро уже есть в графе");
        }
        auto* node = new detail::EdgeNode<T>{target, nullptr};
        if (source->firstEdge == nullptr)
        {
            source->firstEdge = node;
        }
        else
        {
            detail::lastEdgeOf(source)->next = node;
        }
        ++edgeCount_;
    }

    /**
     * @brief Удаляет вершину и все инцидентные ей рёбра.
     * @throws VertexNotFoundException Если вершины нет.
     */
    void removeVertex(const T& value)
    {
        detail::VertexNode<T>* node = requireNode(value);
        unlinkAndDeleteVertex(node);
    }

    /**
     * @brief Удаляет ребро из from в to.
     * @throws VertexNotFoundException Если одной из вершин нет.
     * @throws EdgeNotFoundException Если ребра нет.
     */
    void removeEdge(const T& from, const T& to)
    {
        detail::VertexNode<T>* source = requireNode(from);
        const detail::VertexNode<T>* target = requireNode(to);
        detail::EdgeNode<T>* previous = nullptr;
        detail::EdgeNode<T>* edge = source->firstEdge;
        while (edge != nullptr && edge->target != target)
        {
            previous = edge;
            edge = edge->next;
        }
        if (edge == nullptr)
        {
            throw EdgeNotFoundException("Ребро отсутствует в графе");
        }
        if (previous == nullptr)
        {
            source->firstEdge = edge->next;
        }
        else
        {
            previous->next = edge->next;
        }
        delete edge;
        --edgeCount_;
    }

    /**
     * @brief Удаляет вершину по итератору на неё.
     * @return Итератор на вершину, следующую за удалённой.
     * @throws IteratorException Если итератор за концом диапазона.
     */
    VertexIterator eraseVertex(VertexIterator position)
    {
        detail::VertexNode<T>* node = position.current_;
        if (node == nullptr)
        {
            throw IteratorException("Удаление по итератору за концом диапазона");
        }
        detail::VertexNode<T>* following = node->next;
        unlinkAndDeleteVertex(node);
        return VertexIterator(first_, following);
    }

    /**
     * @brief Удаляет ребро по итератору на него.
     * @return Итератор на ребро, следующее за удалённым.
     * @throws IteratorException Если итератор за концом диапазона.
     */
    EdgeIterator eraseEdge(EdgeIterator position)
    {
        detail::VertexNode<T>* source = position.currentVertex_;
        detail::EdgeNode<T>* edge = position.currentEdge_;
        if (source == nullptr || edge == nullptr)
        {
            throw IteratorException("Удаление по итератору за концом диапазона");
        }
        detail::VertexNode<T>* followingVertex = source;
        detail::EdgeNode<T>* followingEdge = edge;
        detail::advanceCursor(followingVertex, followingEdge);
        if (source->firstEdge == edge)
        {
            source->firstEdge = edge->next;
        }
        else
        {
            detail::previousEdgeOf(source, edge)->next = edge->next;
        }
        delete edge;
        --edgeCount_;
        return EdgeIterator(first_, followingVertex, followingEdge);
    }

    // — итераторы по вершинам —

    VertexIterator verticesBegin()
    {
        return VertexIterator(first_, first_);
    }

    VertexIterator verticesEnd()
    {
        return VertexIterator(first_, nullptr);
    }

    ConstVertexIterator cVerticesBegin() const
    {
        return ConstVertexIterator(first_, first_);
    }

    ConstVertexIterator cVerticesEnd() const
    {
        return ConstVertexIterator(first_, nullptr);
    }

    ReverseVertexIterator rVerticesBegin()
    {
        return ReverseVertexIterator(verticesEnd());
    }

    ReverseVertexIterator rVerticesEnd()
    {
        return ReverseVertexIterator(verticesBegin());
    }

    ConstReverseVertexIterator crVerticesBegin() const
    {
        return ConstReverseVertexIterator(cVerticesEnd());
    }

    ConstReverseVertexIterator crVerticesEnd() const
    {
        return ConstReverseVertexIterator(cVerticesBegin());
    }

    // — итераторы по всем рёбрам —

    EdgeIterator edgesBegin()
    {
        detail::VertexNode<T>* vertex = detail::firstVertexWithEdges(first_);
        if (vertex == nullptr)
        {
            return edgesEnd();
        }
        return EdgeIterator(first_, vertex, vertex->firstEdge);
    }

    EdgeIterator edgesEnd()
    {
        return EdgeIterator(first_, nullptr, nullptr);
    }

    ConstEdgeIterator cEdgesBegin() const
    {
        detail::VertexNode<T>* vertex = detail::firstVertexWithEdges(first_);
        if (vertex == nullptr)
        {
            return cEdgesEnd();
        }
        return ConstEdgeIterator(first_, vertex, vertex->firstEdge);
    }

    ConstEdgeIterator cEdgesEnd() const
    {
        return ConstEdgeIterator(first_, nullptr, nullptr);
    }

    ReverseEdgeIterator rEdgesBegin()
    {
        return ReverseEdgeIterator(edgesEnd());
    }

    ReverseEdgeIterator rEdgesEnd()
    {
        return ReverseEdgeIterator(edgesBegin());
    }

    ConstReverseEdgeIterator crEdgesBegin() const
    {
        return ConstReverseEdgeIterator(cEdgesEnd());
    }

    ConstReverseEdgeIterator crEdgesEnd() const
    {
        return ConstReverseEdgeIterator(cEdgesBegin());
    }

    // — итераторы по рёбрам, инцидентным вершине —

    /**
     * @brief Итератор начала: первое ребро, инцидентное вершине.
     * @throws VertexNotFoundException Если вершины нет.
     */
    IncidentEdgeIterator incidentEdgesBegin(const T& value)
    {
        return IncidentEdgeIteratorT<T>::makeBegin(first_, requireNode(value));
    }

    /**
     * @brief Итератор конца диапазона инцидентных рёбер.
     * @throws VertexNotFoundException Если вершины нет.
     */
    IncidentEdgeIterator incidentEdgesEnd(const T& value)
    {
        return IncidentEdgeIterator(first_, requireNode(value), nullptr, nullptr);
    }

    ConstIncidentEdgeIterator cIncidentEdgesBegin(const T& value) const
    {
        return IncidentEdgeIteratorT<T, true>::makeBegin(first_, requireNode(value));
    }

    ConstIncidentEdgeIterator cIncidentEdgesEnd(const T& value) const
    {
        return ConstIncidentEdgeIterator(first_, requireNode(value), nullptr, nullptr);
    }

    ReverseIncidentEdgeIterator rIncidentEdgesBegin(const T& value)
    {
        return ReverseIncidentEdgeIterator(incidentEdgesEnd(value));
    }

    ReverseIncidentEdgeIterator rIncidentEdgesEnd(const T& value)
    {
        return ReverseIncidentEdgeIterator(incidentEdgesBegin(value));
    }

    ConstReverseIncidentEdgeIterator crIncidentEdgesBegin(const T& value) const
    {
        return ConstReverseIncidentEdgeIterator(cIncidentEdgesEnd(value));
    }

    ConstReverseIncidentEdgeIterator crIncidentEdgesEnd(const T& value) const
    {
        return ConstReverseIncidentEdgeIterator(cIncidentEdgesBegin(value));
    }

    // — итераторы по вершинам, смежным данной —

    /**
     * @brief Итератор начала: первая вершина списка смежности.
     * @throws VertexNotFoundException Если вершины нет.
     */
    AdjacentVertexIterator adjacentBegin(const T& value)
    {
        detail::VertexNode<T>* node = requireNode(value);
        return AdjacentVertexIterator(node, node->firstEdge);
    }

    /**
     * @brief Итератор конца диапазона смежных вершин.
     * @throws VertexNotFoundException Если вершины нет.
     */
    AdjacentVertexIterator adjacentEnd(const T& value)
    {
        return AdjacentVertexIterator(requireNode(value), nullptr);
    }

    ConstAdjacentVertexIterator cAdjacentBegin(const T& value) const
    {
        detail::VertexNode<T>* node = requireNode(value);
        return ConstAdjacentVertexIterator(node, node->firstEdge);
    }

    ConstAdjacentVertexIterator cAdjacentEnd(const T& value) const
    {
        return ConstAdjacentVertexIterator(requireNode(value), nullptr);
    }

    ReverseAdjacentVertexIterator rAdjacentBegin(const T& value)
    {
        return ReverseAdjacentVertexIterator(adjacentEnd(value));
    }

    ReverseAdjacentVertexIterator rAdjacentEnd(const T& value)
    {
        return ReverseAdjacentVertexIterator(adjacentBegin(value));
    }

    ConstReverseAdjacentVertexIterator crAdjacentBegin(const T& value) const
    {
        return ConstReverseAdjacentVertexIterator(cAdjacentEnd(value));
    }

    ConstReverseAdjacentVertexIterator crAdjacentEnd(const T& value) const
    {
        return ConstReverseAdjacentVertexIterator(cAdjacentBegin(value));
    }

    // — однонаправленный итератор по смежным вершинам —

    /**
     * @brief Итератор начала: первая вершина списка смежности.
     * @throws VertexNotFoundException Если вершины нет.
     */
    AdjacentVertexForwardIterator forwardAdjacentBegin(const T& value)
    {
        detail::VertexNode<T>* node = requireNode(value);
        return AdjacentVertexForwardIterator(node, node->firstEdge);
    }

    /**
     * @brief Итератор конца диапазона смежных вершин.
     * @throws VertexNotFoundException Если вершины нет.
     */
    AdjacentVertexForwardIterator forwardAdjacentEnd(const T& value)
    {
        return AdjacentVertexForwardIterator(requireNode(value), nullptr);
    }

    ConstAdjacentVertexForwardIterator cForwardAdjacentBegin(const T& value) const
    {
        detail::VertexNode<T>* node = requireNode(value);
        return ConstAdjacentVertexForwardIterator(node, node->firstEdge);
    }

    ConstAdjacentVertexForwardIterator cForwardAdjacentEnd(const T& value) const
    {
        return ConstAdjacentVertexForwardIterator(requireNode(value), nullptr);
    }

    // — сравнение графов —

    /** @brief Равенство: совпадают множества вершин и рёбер. */
    bool operator==(const Graph& other) const
    {
        return compareWith(other) == 0;
    }

    bool operator!=(const Graph& other) const
    {
        return compareWith(other) != 0;
    }

    /** @brief Лексикографический порядок: вершины, затем рёбра (отсортированные). */
    bool operator<(const Graph& other) const
    {
        return compareWith(other) < 0;
    }

    bool operator>(const Graph& other) const
    {
        return compareWith(other) > 0;
    }

    bool operator<=(const Graph& other) const
    {
        return compareWith(other) <= 0;
    }

    bool operator>=(const Graph& other) const
    {
        return compareWith(other) >= 0;
    }

private:
    detail::VertexNode<T>* findNode(const T& value) const
    {
        for (detail::VertexNode<T>* node = first_; node != nullptr; node = node->next)
        {
            if (node->value == value)
            {
                return node;
            }
        }
        return nullptr;
    }

    detail::VertexNode<T>* requireNode(const T& value) const
    {
        detail::VertexNode<T>* node = findNode(value);
        if (node == nullptr)
        {
            throw VertexNotFoundException("Вершина отсутствует в графе");
        }
        return node;
    }

    static detail::EdgeNode<T>* findEdgeNode(const detail::VertexNode<T>* source, const detail::VertexNode<T>* target)
    {
        for (detail::EdgeNode<T>* edge = source->firstEdge; edge != nullptr; edge = edge->next)
        {
            if (edge->target == target)
            {
                return edge;
            }
        }
        return nullptr;
    }

    void unlinkAndDeleteVertex(detail::VertexNode<T>* node)
    {
        for (detail::VertexNode<T>* source = first_; source != nullptr; source = source->next)
        {
            if (source == node)
            {
                continue;
            }
            removeEdgesFromSource(source, node);
        }
        detail::EdgeNode<T>* edge = node->firstEdge;
        while (edge != nullptr)
        {
            detail::EdgeNode<T>* nextEdge = edge->next;
            delete edge;
            --edgeCount_;
            edge = nextEdge;
        }
        if (first_ == node)
        {
            first_ = node->next;
        }
        else
        {
            detail::VertexNode<T>* previous = first_;
            while (previous->next != node)
            {
                previous = previous->next;
            }
            previous->next = node->next;
        }
        --vertexCount_;
        delete node;
    }

    void removeEdgesFromSource(detail::VertexNode<T>* source, const detail::VertexNode<T>* target)
    {
        detail::EdgeNode<T>** link = &source->firstEdge;
        while (*link != nullptr)
        {
            if ((*link)->target == target)
            {
                detail::EdgeNode<T>* doomed = *link;
                *link = doomed->next;
                delete doomed;
                --edgeCount_;
            }
            else
            {
                link = &(*link)->next;
            }
        }
    }

    void destroyNodes() noexcept
    {
        detail::VertexNode<T>* vertex = first_;
        while (vertex != nullptr)
        {
            detail::EdgeNode<T>* edge = vertex->firstEdge;
            while (edge != nullptr)
            {
                detail::EdgeNode<T>* nextEdge = edge->next;
                delete edge;
                edge = nextEdge;
            }
            detail::VertexNode<T>* nextVertex = vertex->next;
            delete vertex;
            vertex = nextVertex;
        }
        first_ = nullptr;
        vertexCount_ = 0;
        edgeCount_ = 0;
    }

    std::vector<T> sortedVertexValues() const
    {
        std::vector<T> values;
        values.reserve(vertexCount_);
        for (ConstVertexIterator it = cVerticesBegin(); it != cVerticesEnd(); ++it)
        {
            values.push_back(*it);
        }
        std::sort(values.begin(), values.end());
        return values;
    }

    std::vector<Edge<T>> sortedEdgeValues() const
    {
        std::vector<Edge<T>> values;
        values.reserve(edgeCount_);
        for (ConstEdgeIterator it = cEdgesBegin(); it != cEdgesEnd(); ++it)
        {
            values.push_back(*it);
        }
        std::sort(values.begin(), values.end());
        return values;
    }

    int compareWith(const Graph& other) const
    {
        const std::vector<T> myVertices = sortedVertexValues();
        const std::vector<T> otherVertices = other.sortedVertexValues();
        if (myVertices < otherVertices)
        {
            return -1;
        }
        if (otherVertices < myVertices)
        {
            return 1;
        }
        const std::vector<Edge<T>> myEdges = sortedEdgeValues();
        const std::vector<Edge<T>> otherEdges = other.sortedEdgeValues();
        if (myEdges < otherEdges)
        {
            return -1;
        }
        if (otherEdges < myEdges)
        {
            return 1;
        }
        return 0;
    }

    detail::VertexNode<T>* first_ = nullptr;
    size_type vertexCount_ = 0;
    size_type edgeCount_ = 0;
};

/**
 * @brief Печатает граф через итераторы и обобщённый алгоритм std::for_each.
 *
 * Требуется operator<< для типа T.
 */
template <typename T>
std::ostream& operator<<(std::ostream& os, const Graph<T>& graph)
{
    os << "Graph{vertices: [";
    std::for_each(graph.cVerticesBegin(), graph.cVerticesEnd(), [&os](const T& value) { os << value << ' '; });
    os << "]; edges: [";
    std::for_each(graph.cEdgesBegin(), graph.cEdgesEnd(), [&os](const Edge<T>& edge) { os << edge << ' '; });
    os << "]}";
    return os;
}

}

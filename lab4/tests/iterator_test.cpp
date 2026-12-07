#include <algorithm>
#include <iterator>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include <gtest/gtest.h>

#include "graph/Edge.h"
#include "graph/Graph.h"
#include "graph/GraphExceptions.h"

namespace
{

graph::Graph<int> makeSampleGraph()
{
    graph::Graph<int> graph;
    for (int value = 1; value <= 5; ++value)
    {
        graph.addVertex(value);
    }
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 3);
    graph.addEdge(4, 1);
    return graph;
}

std::vector<int> collectVertices(graph::Graph<int>& graph)
{
    std::vector<int> values;
    for (auto it = graph.verticesBegin(); it != graph.verticesEnd(); ++it)
    {
        values.push_back(*it);
    }
    return values;
}

std::vector<graph::Edge<int>> collectEdges(graph::Graph<int>& graph)
{
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.edgesBegin(); it != graph.edgesEnd(); ++it)
    {
        values.push_back(*it);
    }
    return values;
}

} // namespace

static_assert(std::is_same_v<graph::Graph<int>::VertexIterator::iterator_category,
                              std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<graph::Graph<int>::VertexIterator::reference, int&>);
static_assert(std::is_same_v<graph::Graph<int>::ConstVertexIterator::reference, const int&>);
static_assert(std::is_same_v<graph::Graph<int>::EdgeIterator::iterator_category,
                              std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<graph::Graph<int>::EdgeIterator::value_type, graph::Edge<int>>);
static_assert(std::is_same_v<graph::Graph<int>::IncidentEdgeIterator::iterator_category,
                              std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<graph::Graph<int>::AdjacentVertexIterator::iterator_category,
                              std::bidirectional_iterator_tag>);
static_assert(std::is_same_v<graph::Graph<int>::AdjacentVertexForwardIterator::iterator_category,
                              std::forward_iterator_tag>);
static_assert(std::is_same_v<graph::Graph<int>::ConstAdjacentVertexForwardIterator::reference,
                              const int&>);

TEST(VertexIteratorTest, IteratesInInsertionOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(collectVertices(graph), std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(VertexIteratorTest, PostIncrementAndArrowAccess)
{
    graph::Graph<std::string> graph;
    graph.addVertex("минск");
    graph.addVertex("брест");
    auto it = graph.verticesBegin();
    const auto previous = it++;
    EXPECT_EQ(*previous, "минск");
    EXPECT_EQ(it->size(), std::string("брест").size());
}

TEST(VertexIteratorTest, DecrementMovesBack)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesEnd();
    --it;
    EXPECT_EQ(*it, 5);
    --it;
    EXPECT_EQ(*it, 4);
    const auto previous = it--;
    EXPECT_EQ(*previous, 4);
    EXPECT_EQ(*it, 3);
}

TEST(VertexIteratorTest, DecrementFromEndOnEmptyGraphThrows)
{
    graph::Graph<int> graph;
    auto it = graph.verticesEnd();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(VertexIteratorTest, DecrementBeforeBeginThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesBegin();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(VertexIteratorTest, DereferenceAndIncrementPastEndThrow)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesEnd();
    EXPECT_THROW(*it, graph::IteratorException);
    EXPECT_THROW(++it, graph::IteratorException);
}

TEST(VertexIteratorTest, NonConstIteratorAllowsValueChange)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesBegin();
    *it = 9;
    EXPECT_TRUE(graph.containsVertex(9));
    EXPECT_FALSE(graph.containsVertex(1));
}

TEST(VertexIteratorTest, FindVertexReturnsIterator)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto found = graph.findVertex(3);
    EXPECT_EQ(*found, 3);
    auto missing = graph.findVertex(9);
    EXPECT_EQ(missing, graph.verticesEnd());
}

TEST(VertexIteratorTest, ConstIteratorFindsVertex)
{
    const graph::Graph<int> graph = makeSampleGraph();
    auto found = graph.findVertex(4);
    EXPECT_EQ(*found, 4);
    EXPECT_EQ(graph.findVertex(9), graph.cVerticesEnd());
}

TEST(VertexIteratorTest, ReverseIterationWalksBackwards)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.rVerticesBegin(); it != graph.rVerticesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({5, 4, 3, 2, 1}));
}

TEST(VertexIteratorTest, ConstReverseIterationWalksBackwards)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.crVerticesBegin(); it != graph.crVerticesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({5, 4, 3, 2, 1}));
}

TEST(VertexIteratorTest, PostDecrementWorks)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesEnd();
    it--;
    EXPECT_EQ(*it, 5);
}

TEST(EdgeIteratorTest, IteratesInInsertionOrder)
{
    graph::Graph<int> graph = makeSampleGraph();
    const std::vector<graph::Edge<int>> edges = collectEdges(graph);
    EXPECT_EQ(edges.size(), 5u);
    EXPECT_EQ(edges[0], graph::Edge<int>(1, 2));
    EXPECT_EQ(edges[1], graph::Edge<int>(1, 3));
    EXPECT_EQ(edges[2], graph::Edge<int>(2, 3));
    EXPECT_EQ(edges[3], graph::Edge<int>(3, 3));
    EXPECT_EQ(edges[4], graph::Edge<int>(4, 1));
}

TEST(EdgeIteratorTest, SkipsVerticesWithoutEdges)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(2, 3);
    const std::vector<graph::Edge<int>> edges = collectEdges(graph);
    EXPECT_EQ(edges, std::vector<graph::Edge<int>>({graph::Edge<int>(2, 3)}));
}

TEST(EdgeIteratorTest, EmptyGraphHasEmptyRange)
{
    graph::Graph<int> graph;
    EXPECT_EQ(graph.edgesBegin(), graph.edgesEnd());
}

TEST(EdgeIteratorTest, DecrementFromEndReachesLastEdge)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesEnd();
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(4, 1));
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(3, 3));
}

TEST(EdgeIteratorTest, DecrementCrossesVertexBoundary)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesBegin();
    ++it;
    ++it;
    ++it;
    EXPECT_EQ(*it, graph::Edge<int>(3, 3));
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(2, 3));
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(1, 3));
}

TEST(EdgeIteratorTest, DecrementThrowsBeforeBegin)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesBegin();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(EdgeIteratorTest, DecrementThrowsInGraphWithoutEdges)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    auto it = graph.edgesEnd();
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(EdgeIteratorTest, DereferenceAndIncrementPastEndThrow)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesEnd();
    EXPECT_THROW(*it, graph::IteratorException);
    EXPECT_THROW(++it, graph::IteratorException);
}

TEST(EdgeIteratorTest, PostFormsWork)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesBegin();
    const auto previous = it++;
    EXPECT_EQ(*previous, graph::Edge<int>(1, 2));
    it = graph.edgesEnd();
    it--;
    EXPECT_EQ(*it, graph::Edge<int>(4, 1));
}

TEST(EdgeIteratorTest, ReverseIterationWalksBackwards)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.rEdgesBegin(); it != graph.rEdgesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values,
              std::vector<graph::Edge<int>>(
                  {graph::Edge<int>(4, 1), graph::Edge<int>(3, 3), graph::Edge<int>(2, 3),
                   graph::Edge<int>(1, 3), graph::Edge<int>(1, 2)}));
}

TEST(EdgeIteratorTest, ConstReverseIterationWalksBackwards)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.crEdgesBegin(); it != graph.crEdgesEnd(); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values.back(), graph::Edge<int>(1, 2));
}

TEST(EdgeIteratorTest, FindEdgeReturnsIterator)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto found = graph.findEdge(2, 3);
    EXPECT_EQ(*found, graph::Edge<int>(2, 3));
    EXPECT_EQ(graph.findEdge(3, 1), graph.edgesEnd());
    EXPECT_EQ(graph.findEdge(9, 1), graph.edgesEnd());
    EXPECT_EQ(graph.findEdge(1, 9), graph.edgesEnd());
}

TEST(EdgeIteratorTest, ConstFindEdgeReturnsIterator)
{
    const graph::Graph<int> graph = makeSampleGraph();
    auto found = graph.findEdge(3, 3);
    EXPECT_EQ(*found, graph::Edge<int>(3, 3));
    EXPECT_EQ(graph.findEdge(1, 4), graph.cEdgesEnd());
}

TEST(IncidentEdgeIteratorTest, IteratesIncomingAndOutgoing)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.incidentEdgesBegin(3); it != graph.incidentEdgesEnd(3); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values,
              std::vector<graph::Edge<int>>(
                  {graph::Edge<int>(1, 3), graph::Edge<int>(2, 3), graph::Edge<int>(3, 3)}));
}

TEST(IncidentEdgeIteratorTest, SkipsNonIncidentEdges)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.incidentEdgesBegin(5); it != graph.incidentEdgesEnd(5); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_TRUE(values.empty());
}

TEST(IncidentEdgeIteratorTest, IncidentToOutgoingOnlyVertex)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.incidentEdgesBegin(4); it != graph.incidentEdgesEnd(4); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<graph::Edge<int>>({graph::Edge<int>(4, 1)}));
}

TEST(IncidentEdgeIteratorTest, DecrementWalksBackwards)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.incidentEdgesEnd(3);
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(3, 3));
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(2, 3));
    --it;
    EXPECT_EQ(*it, graph::Edge<int>(1, 3));
}

TEST(IncidentEdgeIteratorTest, ReverseIterationWalksBackwards)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.rIncidentEdgesBegin(3); it != graph.rIncidentEdgesEnd(3); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values,
              std::vector<graph::Edge<int>>(
                  {graph::Edge<int>(3, 3), graph::Edge<int>(2, 3), graph::Edge<int>(1, 3)}));
}

TEST(IncidentEdgeIteratorTest, ConstReverseIterationWorks)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<graph::Edge<int>> values;
    for (auto it = graph.crIncidentEdgesBegin(3); it != graph.crIncidentEdgesEnd(3); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values.back(), graph::Edge<int>(1, 3));
}

TEST(IncidentEdgeIteratorTest, MissingVertexThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.incidentEdgesBegin(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.incidentEdgesEnd(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.rIncidentEdgesBegin(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.crIncidentEdgesBegin(9), graph::VertexNotFoundException);
}

TEST(IncidentEdgeIteratorTest, PostFormsWork)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.incidentEdgesBegin(3);
    const auto previous = it++;
    EXPECT_EQ(*previous, graph::Edge<int>(1, 3));
    it = graph.incidentEdgesEnd(3);
    it--;
    EXPECT_EQ(*it, graph::Edge<int>(3, 3));
}

TEST(AdjacentVertexIteratorTest, IteratesOverTargetsOfOutgoingEdges)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.adjacentBegin(1); it != graph.adjacentEnd(1); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({2, 3}));
}

TEST(AdjacentVertexIteratorTest, LoopAppearsAsSelfAdjacent)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.adjacentBegin(3); it != graph.adjacentEnd(3); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({3}));
}

TEST(AdjacentVertexIteratorTest, VertexWithoutOutgoingEdgesIsEmpty)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto begin = graph.adjacentBegin(5);
    EXPECT_EQ(begin, graph.adjacentEnd(5));
}

TEST(AdjacentVertexIteratorTest, DecrementWalksBackwards)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.addEdge(1, 4);
    auto it = graph.adjacentEnd(1);
    --it;
    EXPECT_EQ(*it, 4);
    --it;
    EXPECT_EQ(*it, 3);
    --it;
    EXPECT_EQ(*it, 2);
}

TEST(AdjacentVertexIteratorTest, DecrementThrowsInEmptyAdjacency)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.adjacentEnd(5);
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(AdjacentVertexIteratorTest, DecrementThrowsBeforeBegin)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.adjacentBegin(1);
    EXPECT_THROW(--it, graph::IteratorException);
}

TEST(AdjacentVertexIteratorTest, IncrementAndDereferencePastEndThrow)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.adjacentEnd(1);
    EXPECT_THROW(*it, graph::IteratorException);
    EXPECT_THROW(++it, graph::IteratorException);
}

TEST(AdjacentVertexIteratorTest, ReverseIterationWalksBackwards)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.addEdge(1, 4);
    std::vector<int> values;
    for (auto it = graph.rAdjacentBegin(1); it != graph.rAdjacentEnd(1); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({4, 3, 2}));
}

TEST(AdjacentVertexIteratorTest, ConstReverseIterationWorks)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.crAdjacentBegin(1); it != graph.crAdjacentEnd(1); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({3, 2}));
}

TEST(AdjacentVertexIteratorTest, MissingVertexThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.adjacentBegin(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.adjacentEnd(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.rAdjacentBegin(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.crAdjacentBegin(9), graph::VertexNotFoundException);
}

TEST(AdjacentVertexIteratorTest, PostFormsWork)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.adjacentBegin(1);
    const auto previous = it++;
    EXPECT_EQ(*previous, 2);
    it = graph.adjacentEnd(1);
    it--;
    EXPECT_EQ(*it, 3);
}

TEST(AdjacentVertexForwardIteratorTest, IteratesForwardOnly)
{
    graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.forwardAdjacentBegin(1); it != graph.forwardAdjacentEnd(1); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({2, 3}));
}

TEST(AdjacentVertexForwardIteratorTest, ConstIterationWorks)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::vector<int> values;
    for (auto it = graph.cForwardAdjacentBegin(1); it != graph.cForwardAdjacentEnd(1); ++it)
    {
        values.push_back(*it);
    }
    EXPECT_EQ(values, std::vector<int>({2, 3}));
}

TEST(AdjacentVertexForwardIteratorTest, IncrementPastEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.forwardAdjacentEnd(1);
    EXPECT_THROW(++it, graph::IteratorException);
}

TEST(AdjacentVertexForwardIteratorTest, PostIncrementWorks)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.forwardAdjacentBegin(1);
    const auto previous = it++;
    EXPECT_EQ(*previous, 2);
    EXPECT_EQ(*it, 3);
}

TEST(AdjacentVertexForwardIteratorTest, ArrowAccessWorks)
{
    graph::Graph<std::string> graph;
    graph.addVertex("минск");
    graph.addVertex("гродно");
    graph.addEdge("минск", "гродно");
    auto it = graph.forwardAdjacentBegin("минск");
    EXPECT_EQ(it->size(), std::string("гродно").size());
}

TEST(EraseByIteratorTest, EraseVertexReturnsFollowingIterator)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesBegin();
    ++it;
    const auto following = graph.eraseVertex(it);
    EXPECT_EQ(*following, 3);
    EXPECT_FALSE(graph.containsVertex(2));
    EXPECT_EQ(graph.vertexCount(), 4u);
    EXPECT_EQ(graph.edgeCount(), 3u);
}

TEST(EraseByIteratorTest, EraseLastVertexReturnsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.verticesBegin();
    std::advance(it, 4);
    const auto following = graph.eraseVertex(it);
    EXPECT_EQ(following, graph.verticesEnd());
    EXPECT_FALSE(graph.containsVertex(5));
}

TEST(EraseByIteratorTest, EraseVertexWithLoopClearsEdges)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.findVertex(3);
    graph.eraseVertex(it);
    EXPECT_EQ(graph.edgeCount(), 2u);
    EXPECT_FALSE(graph.containsEdge(1, 3));
    EXPECT_FALSE(graph.containsEdge(2, 3));
    EXPECT_FALSE(graph.containsEdge(3, 3));
}

TEST(EraseByIteratorTest, EraseVertexAtEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    const auto end = graph.verticesEnd();
    EXPECT_THROW(graph.eraseVertex(end), graph::IteratorException);
}

TEST(EraseByIteratorTest, EraseEdgeReturnsFollowingIterator)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesBegin();
    ++it;
    const auto following = graph.eraseEdge(it);
    EXPECT_EQ(*following, graph::Edge<int>(2, 3));
    EXPECT_EQ(graph.edgeCount(), 4u);
    EXPECT_FALSE(graph.containsEdge(1, 3));
}

TEST(EraseByIteratorTest, EraseLastEdgeReturnsEnd)
{
    graph::Graph<int> graph = makeSampleGraph();
    auto it = graph.edgesBegin();
    std::advance(it, 4);
    const auto following = graph.eraseEdge(it);
    EXPECT_EQ(following, graph.edgesEnd());
    EXPECT_EQ(graph.edgeCount(), 4u);
}

TEST(EraseByIteratorTest, EraseEdgeAtEndThrows)
{
    graph::Graph<int> graph = makeSampleGraph();
    const auto end = graph.edgesEnd();
    EXPECT_THROW(graph.eraseEdge(end), graph::IteratorException);
}

TEST(GenericAlgorithmsTest, ForEachCountsVertices)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::size_t count = 0;
    std::for_each(graph.cVerticesBegin(), graph.cVerticesEnd(), [&count](int) { ++count; });
    EXPECT_EQ(count, 5u);
}

TEST(GenericAlgorithmsTest, CountIfCountsEvenVertices)
{
    const graph::Graph<int> graph = makeSampleGraph();
    const std::size_t even = static_cast<std::size_t>(std::count_if(
        graph.cVerticesBegin(), graph.cVerticesEnd(), [](int value) { return value % 2 == 0; }));
    EXPECT_EQ(even, 2u);
}

TEST(GenericAlgorithmsTest, ForEachWalksEdges)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::size_t count = 0;
    std::for_each(graph.cEdgesBegin(), graph.cEdgesEnd(), [&count](const graph::Edge<int>&) { ++count; });
    EXPECT_EQ(count, 5u);
}

TEST(GenericAlgorithmsTest, ForEachWalksIncidentEdges)
{
    const graph::Graph<int> graph = makeSampleGraph();
    std::size_t count = 0;
    std::for_each(graph.cIncidentEdgesBegin(3), graph.cIncidentEdgesEnd(3),
                  [&count](const graph::Edge<int>&) { ++count; });
    EXPECT_EQ(count, 3u);
}

TEST(GenericAlgorithmsTest, DistanceCountsVertices)
{
    const graph::Graph<int> graph = makeSampleGraph();
    const auto distance = std::distance(graph.cVerticesBegin(), graph.cVerticesEnd());
    EXPECT_EQ(distance, 5);
}

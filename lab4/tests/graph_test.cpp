#include <sstream>
#include <string>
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

} // namespace

TEST(GraphTest, DefaultGraphIsEmpty)
{
    const graph::Graph<int> graph;
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 0u);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddVertexCountsVertices)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    EXPECT_FALSE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 2u);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddVertexRejectsDuplicate)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.addVertex(1), graph::DuplicateVertexException);
    EXPECT_EQ(graph.vertexCount(), 1u);
}

TEST(GraphTest, AddEdgeCountsEdges)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    EXPECT_EQ(graph.edgeCount(), 1u);
}

TEST(GraphTest, AddEdgeRejectsMissingSource)
{
    graph::Graph<int> graph;
    graph.addVertex(2);
    EXPECT_THROW(graph.addEdge(1, 2), graph::VertexNotFoundException);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddEdgeRejectsMissingTarget)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.addEdge(1, 2), graph::VertexNotFoundException);
    EXPECT_EQ(graph.edgeCount(), 0u);
}

TEST(GraphTest, AddEdgeRejectsDuplicate)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    EXPECT_THROW(graph.addEdge(1, 2), graph::DuplicateEdgeException);
    EXPECT_EQ(graph.edgeCount(), 1u);
}

TEST(GraphTest, LoopIsAllowed)
{
    graph::Graph<int> graph;
    graph.addVertex(3);
    graph.addEdge(3, 3);
    EXPECT_TRUE(graph.containsEdge(3, 3));
    EXPECT_EQ(graph.edgeCount(), 1u);
}

TEST(GraphTest, ContainsVertexAndEdge)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_TRUE(graph.containsVertex(1));
    EXPECT_FALSE(graph.containsVertex(6));
    EXPECT_TRUE(graph.containsEdge(1, 2));
    EXPECT_TRUE(graph.containsEdge(3, 3));
    EXPECT_FALSE(graph.containsEdge(2, 1));
    EXPECT_FALSE(graph.containsEdge(1, 6));
    EXPECT_FALSE(graph.containsEdge(6, 1));
}

TEST(GraphTest, DegreesOfVertices)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.outDegree(1), 2u);
    EXPECT_EQ(graph.inDegree(1), 1u);
    EXPECT_EQ(graph.degree(1), 3u);
    EXPECT_EQ(graph.outDegree(3), 1u);
    EXPECT_EQ(graph.inDegree(3), 3u);
    EXPECT_EQ(graph.degree(3), 4u);
    EXPECT_EQ(graph.outDegree(5), 0u);
    EXPECT_EQ(graph.inDegree(5), 0u);
}

TEST(GraphTest, DegreesThrowOnMissingVertex)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.outDegree(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.inDegree(9), graph::VertexNotFoundException);
    EXPECT_THROW(graph.degree(9), graph::VertexNotFoundException);
}

TEST(GraphTest, EdgeDegreeCountsEnds)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_EQ(graph.edgeDegree(1, 2), 2u);
    EXPECT_EQ(graph.edgeDegree(3, 3), 1u);
}

TEST(GraphTest, EdgeDegreeThrowsOnMissingEdge)
{
    const graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.edgeDegree(2, 1), graph::EdgeNotFoundException);
}

TEST(GraphTest, RemoveEdgeUnlinksEdge)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.removeEdge(1, 2);
    EXPECT_FALSE(graph.containsEdge(1, 2));
    EXPECT_TRUE(graph.containsEdge(1, 3));
    EXPECT_EQ(graph.edgeCount(), 4u);
}

TEST(GraphTest, RemoveEdgeThrowsWhenMissing)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.removeEdge(2, 1), graph::EdgeNotFoundException);
    EXPECT_THROW(graph.removeEdge(2, 4), graph::EdgeNotFoundException);
}

TEST(GraphTest, RemoveEdgeThrowsWhenVertexMissing)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.removeEdge(9, 1), graph::VertexNotFoundException);
    EXPECT_THROW(graph.removeEdge(1, 9), graph::VertexNotFoundException);
}

TEST(GraphTest, RemoveVertexRemovesIncidentEdges)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.removeVertex(3);
    EXPECT_FALSE(graph.containsVertex(3));
    EXPECT_EQ(graph.vertexCount(), 4u);
    EXPECT_FALSE(graph.containsEdge(1, 3));
    EXPECT_FALSE(graph.containsEdge(2, 3));
    EXPECT_FALSE(graph.containsEdge(3, 3));
    EXPECT_TRUE(graph.containsEdge(1, 2));
    EXPECT_TRUE(graph.containsEdge(4, 1));
    EXPECT_EQ(graph.edgeCount(), 2u);
}

TEST(GraphTest, RemoveVertexRemovesIncomingEdges)
{
    graph::Graph<int> graph;
    for (int value = 1; value <= 4; ++value)
    {
        graph.addVertex(value);
    }
    graph.addEdge(1, 4);
    graph.addEdge(2, 4);
    graph.addEdge(4, 4);
    graph.removeVertex(4);
    EXPECT_EQ(graph.edgeCount(), 0u);
    EXPECT_EQ(graph.vertexCount(), 3u);
}

TEST(GraphTest, RemoveVertexThrowsWhenMissing)
{
    graph::Graph<int> graph = makeSampleGraph();
    EXPECT_THROW(graph.removeVertex(9), graph::VertexNotFoundException);
}

TEST(GraphTest, CopyConstructorDeepCopies)
{
    const graph::Graph<int> original = makeSampleGraph();
    const graph::Graph<int> copy(original);
    EXPECT_EQ(copy, original);
    EXPECT_EQ(copy.vertexCount(), 5u);
    EXPECT_EQ(copy.edgeCount(), 5u);
}

TEST(GraphTest, CopyIsIndependentFromOriginal)
{
    graph::Graph<int> original = makeSampleGraph();
    const graph::Graph<int> copy(original);
    original.addEdge(4, 5);
    EXPECT_NE(copy, original);
    EXPECT_EQ(copy.edgeCount(), 5u);
    EXPECT_EQ(original.edgeCount(), 6u);
}

TEST(GraphTest, MoveConstructorLeavesSourceEmpty)
{
    graph::Graph<int> source = makeSampleGraph();
    const graph::Graph<int> moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(moved.vertexCount(), 5u);
    EXPECT_EQ(moved.edgeCount(), 5u);
}

TEST(GraphTest, CopyAssignmentReplacesContent)
{
    const graph::Graph<int> source = makeSampleGraph();
    graph::Graph<int> target;
    target.addVertex(100);
    target = source;
    EXPECT_EQ(target, source);
    EXPECT_EQ(target.vertexCount(), 5u);
    EXPECT_FALSE(target.containsVertex(100));
}

TEST(GraphTest, CopyAssignmentHandlesSelfAssignment)
{
    graph::Graph<int> graph = makeSampleGraph();
    const graph::Graph<int>& reference = graph;
    graph = reference;
    EXPECT_EQ(graph.vertexCount(), 5u);
    EXPECT_EQ(graph.edgeCount(), 5u);
}

TEST(GraphTest, MoveAssignmentTakesContent)
{
    graph::Graph<int> source = makeSampleGraph();
    graph::Graph<int> target;
    target.addVertex(100);
    target = std::move(source);
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(target.vertexCount(), 5u);
    EXPECT_FALSE(target.containsVertex(100));
}

TEST(GraphTest, SwapExchangesContents)
{
    graph::Graph<int> first = makeSampleGraph();
    graph::Graph<int> second;
    second.addVertex(100);
    first.swap(second);
    EXPECT_EQ(first.vertexCount(), 1u);
    EXPECT_EQ(second.vertexCount(), 5u);
    EXPECT_TRUE(second.containsEdge(1, 2));
}

TEST(GraphTest, ClearRemovesEverything)
{
    graph::Graph<int> graph = makeSampleGraph();
    graph.clear();
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.edgeCount(), 0u);
    graph.addVertex(1);
    EXPECT_EQ(graph.vertexCount(), 1u);
}

TEST(GraphTest, EqualGraphsIgnoreInsertionOrder)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);
    graph::Graph<int> second;
    second.addVertex(2);
    second.addVertex(1);
    second.addEdge(1, 2);
    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
}

TEST(GraphTest, DifferentEdgesBreakEquality)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);
    graph::Graph<int> second;
    second.addVertex(1);
    second.addVertex(2);
    second.addEdge(2, 1);
    EXPECT_TRUE(first != second);
    EXPECT_FALSE(first == second);
}

TEST(GraphTest, OrderingComparesVerticesFirst)
{
    graph::Graph<int> small;
    small.addVertex(1);
    graph::Graph<int> large;
    large.addVertex(1);
    large.addVertex(2);
    EXPECT_TRUE(small < large);
    EXPECT_TRUE(large > small);
    EXPECT_TRUE(small <= large);
    EXPECT_TRUE(large >= small);
}

TEST(GraphTest, OrderingComparesEdgesWhenVerticesMatch)
{
    graph::Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);
    graph::Graph<int> second;
    second.addVertex(1);
    second.addVertex(2);
    second.addEdge(1, 2);
    second.addEdge(2, 1);
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(second > first);
}

TEST(GraphTest, OrderingEqualGraphsAreNeitherLessNorGreater)
{
    const graph::Graph<int> first = makeSampleGraph();
    const graph::Graph<int> second = makeSampleGraph();
    EXPECT_FALSE(first < second);
    EXPECT_FALSE(first > second);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(first >= second);
}

TEST(GraphTest, PrintUsesIteratorsAndForEach)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    std::ostringstream stream;
    stream << graph;
    EXPECT_NE(stream.str().find("Graph{vertices: [1 2 ]"), std::string::npos);
    EXPECT_NE(stream.str().find("edges: [1 -> 2 ]"), std::string::npos);
}

TEST(GraphTest, WorksWithStringVertices)
{
    graph::Graph<std::string> graph;
    graph.addVertex("минск");
    graph.addVertex("брест");
    graph.addEdge("минск", "брест");
    EXPECT_TRUE(graph.containsEdge("минск", "брест"));
    EXPECT_EQ(graph.outDegree("минск"), 1u);
    EXPECT_EQ(graph.inDegree("брест"), 1u);
    EXPECT_EQ(graph.degree("минск"), 1u);
    std::size_t vertexCount = 0;
    std::for_each(graph.cVerticesBegin(), graph.cVerticesEnd(), [&vertexCount](const std::string&) { ++vertexCount; });
    EXPECT_EQ(vertexCount, 2u);
}

TEST(GraphTest, SpecializedExceptionsAreCaughtByBase)
{
    graph::Graph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(
        try { graph.addVertex(1); } catch (const graph::GraphException&) { throw; },
        graph::GraphException);
}

TEST(GraphTest, ExceptionCarriesMessage)
{
    graph::Graph<int> graph;
    try
    {
        graph.removeVertex(9);
        FAIL() << "expected VertexNotFoundException";
    }
    catch (const graph::VertexNotFoundException& error)
    {
        EXPECT_FALSE(std::string(error.what()).empty());
    }
}

TEST(EdgeTest, StoresEndpoints)
{
    const graph::Edge<int> edge(1, 2);
    EXPECT_EQ(edge.from(), 1);
    EXPECT_EQ(edge.to(), 2);
}

TEST(EdgeTest, EqualityAndInequality)
{
    const graph::Edge<int> first(1, 2);
    const graph::Edge<int> same(1, 2);
    const graph::Edge<int> different(2, 1);
    EXPECT_TRUE(first == same);
    EXPECT_TRUE(first != different);
}

TEST(EdgeTest, OrderingIsLexicographic)
{
    const graph::Edge<int> first(1, 5);
    const graph::Edge<int> second(2, 0);
    const graph::Edge<int> third(1, 6);
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(first < third);
    EXPECT_FALSE(third < first);
}

TEST(EdgeTest, PrintsArrowForm)
{
    const graph::Edge<int> edge(1, 2);
    std::ostringstream stream;
    stream << edge;
    EXPECT_EQ(stream.str(), "1 -> 2");
}

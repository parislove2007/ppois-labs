#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "bfs/BreadthFirstSearch.h"

using bfs::BfsResult;
using bfs::Graph;

TEST(BfsTest, UndirectedGraphLayersAndDistances)
{
    Graph<int> g(false);
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(2, 5);
    g.addEdge(3, 6);
    g.addEdge(5, 6);

    EXPECT_FALSE(g.isDirected());
    EXPECT_EQ(g.vertexCount(), 6U);
    EXPECT_EQ(g.edgeCount(), 6U);
    EXPECT_TRUE(g.hasEdge(1, 2));
    EXPECT_TRUE(g.hasEdge(2, 1));
    EXPECT_FALSE(g.hasEdge(1, 6));
    EXPECT_FALSE(g.hasEdge(99, 1));

    // Duplicate edge is ignored
    g.addEdge(1, 2);
    EXPECT_EQ(g.edgeCount(), 6U);

    const BfsResult<int> res = bfs::breadthFirstSearch(g, 1);
    EXPECT_EQ(res.order, (std::vector<int>{1, 2, 3, 4, 5, 6}));
    EXPECT_EQ(res.distances.at(1), 0U);
    EXPECT_EQ(res.distances.at(2), 1U);
    EXPECT_EQ(res.distances.at(3), 1U);
    EXPECT_EQ(res.distances.at(4), 2U);
    EXPECT_EQ(res.distances.at(5), 2U);
    EXPECT_EQ(res.distances.at(6), 2U);
}

TEST(BfsTest, ShortestPathFindsMinimumHopsAndHandlesUnreachable)
{
    Graph<std::string> g(true);
    g.addEdge("A", "B");
    g.addEdge("A", "C");
    g.addEdge("B", "D");
    g.addEdge("C", "E");
    g.addEdge("E", "D");
    g.addVertex("Z");

    EXPECT_TRUE(g.isDirected());
    EXPECT_TRUE(g.hasEdge("A", "B"));
    EXPECT_FALSE(g.hasEdge("B", "A"));

    const std::vector<std::string> path = bfs::shortestPath(g, std::string("A"), std::string("D"));
    EXPECT_EQ(path, (std::vector<std::string>{"A", "B", "D"}));

    const std::vector<std::string> selfPath = bfs::shortestPath(g, std::string("A"), std::string("A"));
    EXPECT_EQ(selfPath, (std::vector<std::string>{"A"}));

    EXPECT_TRUE(bfs::isReachable(g, std::string("A"), std::string("D")));
    EXPECT_FALSE(bfs::isReachable(g, std::string("A"), std::string("Z")));
    EXPECT_TRUE(bfs::shortestPath(g, std::string("A"), std::string("Z")).empty());
}

TEST(BfsTest, CyclesAndSelfLoopsDoNotCauseInfiniteLoop)
{
    Graph<int> g(true);
    g.addEdge(1, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 1);

    const BfsResult<int> res = bfs::breadthFirstSearch(g, 1);
    EXPECT_EQ(res.order, (std::vector<int>{1, 2, 3}));
    EXPECT_EQ(res.distances.at(3), 2U);
}

TEST(BfsTest, ConnectedComponentsFindsAllGroups)
{
    Graph<int> g(false);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(10, 20);
    g.addVertex(99);

    const std::vector<std::vector<int>> comps = bfs::connectedComponents(g);
    ASSERT_EQ(comps.size(), 3U);
    EXPECT_EQ(comps[0], (std::vector<int>{1, 2, 3}));
    EXPECT_EQ(comps[1], (std::vector<int>{10, 20}));
    EXPECT_EQ(comps[2], (std::vector<int>{99}));
}

TEST(BfsTest, ThrowsOnMissingVertices)
{
    Graph<int> g(false);
    g.addVertex(1);

    EXPECT_THROW(g.neighbors(42), extra::VertexNotFoundException);
    EXPECT_THROW(bfs::breadthFirstSearch(g, 42), extra::VertexNotFoundException);
    EXPECT_THROW(bfs::shortestPath(g, 1, 42), extra::VertexNotFoundException);
    EXPECT_THROW(bfs::shortestPath(g, 42, 1), extra::VertexNotFoundException);
    EXPECT_THROW(bfs::isReachable(g, 1, 42), extra::VertexNotFoundException);
    EXPECT_THROW(bfs::isReachable(g, 42, 1), extra::VertexNotFoundException);
}

TEST(BfsTest, ClearAndStreamOutput)
{
    Graph<int> g(true);
    g.addEdge(1, 2);
    g.addEdge(1, 3);

    std::ostringstream out;
    out << g;
    EXPECT_NE(out.str().find("DirectedGraph{"), std::string::npos);
    EXPECT_NE(out.str().find("1: [2, 3]"), std::string::npos);

    g.clear();
    EXPECT_EQ(g.vertexCount(), 0U);
    EXPECT_EQ(g.edgeCount(), 0U);

    Graph<int> undirected(false);
    undirected.addEdge(1, 2);
    std::ostringstream uout;
    uout << undirected;
    EXPECT_NE(uout.str().find("UndirectedGraph{"), std::string::npos);
}

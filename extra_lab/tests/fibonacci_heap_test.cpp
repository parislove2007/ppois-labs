#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "heap/FibonacciHeap.h"

using heap::FibonacciHeap;
using heap::NodeHandle;

TEST(FibonacciHeapTest, StartsEmptyAndThrowsOnEmptyOperations)
{
    FibonacciHeap<int> fh;
    EXPECT_TRUE(fh.empty());
    EXPECT_EQ(fh.size(), 0U);
    EXPECT_EQ(fh.rootCount(), 0U);
    EXPECT_TRUE(fh.rootKeys().empty());
    EXPECT_TRUE(fh.keys().empty());
    EXPECT_THROW(fh.minimum(), extra::EmptyHeapException);
    EXPECT_THROW(fh.minimumHandle(), extra::EmptyHeapException);
    EXPECT_THROW(fh.extractMin(), extra::EmptyHeapException);
}

TEST(FibonacciHeapTest, HandleValidationAndExceptions)
{
    NodeHandle<int> emptyHandle;
    EXPECT_FALSE(emptyHandle.valid());
    EXPECT_THROW(emptyHandle.key(), extra::InvalidHandleException);

    FibonacciHeap<int> fh;
    EXPECT_THROW(fh.decreaseKey(emptyHandle, 1), extra::InvalidHandleException);
    EXPECT_THROW(fh.remove(emptyHandle), extra::InvalidHandleException);

    const NodeHandle<int> h = fh.insert(10);
    EXPECT_TRUE(h.valid());
    EXPECT_EQ(h.key(), 10);
    EXPECT_TRUE(fh.minimumHandle() == h);
    EXPECT_THROW(fh.decreaseKey(h, 15), extra::InvalidKeyException);
}

TEST(FibonacciHeapTest, InsertTracksMinimumAndExtractsInSortedOrder)
{
    FibonacciHeap<int> fh;
    const std::vector<int> values = {23, 7, 21, 3, 17, 24, 18, 52, 38, 30, 26, 46, 39, 41, 35};
    for (const int v : values)
    {
        fh.insert(v);
    }
    EXPECT_FALSE(fh.empty());
    EXPECT_EQ(fh.size(), values.size());
    EXPECT_EQ(fh.minimum(), 3);
    EXPECT_EQ(fh.rootCount(), values.size());

    std::vector<int> extracted;
    while (!fh.empty())
    {
        extracted.push_back(fh.extractMin());
    }
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    EXPECT_EQ(extracted, expected);
    EXPECT_EQ(fh.size(), 0U);
}

TEST(FibonacciHeapTest, ExtractMinConsolidatesRootsToUniqueDegrees)
{
    FibonacciHeap<int> fh;
    for (int i = 1; i <= 8; ++i)
    {
        fh.insert(i * 10);
    }
    EXPECT_EQ(fh.rootCount(), 8U);
    EXPECT_EQ(fh.extractMin(), 10);
    // 7 nodes = 4 + 2 + 1 -> 3 trees of degrees 2, 1, 0
    EXPECT_EQ(fh.rootCount(), 3U);
    EXPECT_EQ(fh.minimum(), 20);
}

TEST(FibonacciHeapTest, SingleElementExtractLeavesEmptyHeap)
{
    FibonacciHeap<int> fh;
    fh.insert(42);
    EXPECT_EQ(fh.extractMin(), 42);
    EXPECT_TRUE(fh.empty());
    EXPECT_EQ(fh.size(), 0U);
}

TEST(FibonacciHeapTest, DecreaseKeyWithoutViolationUpdatesValueInPlace)
{
    FibonacciHeap<int> fh;
    fh.insert(1);
    const NodeHandle<int> h10 = fh.insert(10);
    const NodeHandle<int> h20 = fh.insert(20);
    EXPECT_EQ(fh.extractMin(), 1);
    // Now 10 is root and 20 is its child
    fh.decreaseKey(h20, 15);
    EXPECT_EQ(h20.key(), 15);
    EXPECT_EQ(fh.minimum(), 10);
    EXPECT_EQ(fh.rootCount(), 1U);
    fh.decreaseKey(h10, 5);
    EXPECT_EQ(fh.minimum(), 5);
}

TEST(FibonacciHeapTest, DecreaseKeyTriggersCutAndCascadingCut)
{
    FibonacciHeap<int> fh;
    fh.insert(1);
    const NodeHandle<int> h10 = fh.insert(10);
    const NodeHandle<int> h20 = fh.insert(20);
    const NodeHandle<int> h30 = fh.insert(30);
    const NodeHandle<int> h40 = fh.insert(40);
    const NodeHandle<int> h50 = fh.insert(50);
    const NodeHandle<int> h60 = fh.insert(60);
    const NodeHandle<int> h70 = fh.insert(70);
    const NodeHandle<int> h80 = fh.insert(80);
    // Extract 1 -> remaining 8 elements consolidate into single tree of degree 3
    EXPECT_EQ(fh.extractMin(), 1);
    EXPECT_EQ(fh.rootCount(), 1U);
    EXPECT_EQ(fh.minimum(), 10);

    // Cut multiple children so a parent loses 2 children and triggers cascadingCut
    fh.decreaseKey(h80, 5);
    EXPECT_EQ(fh.minimum(), 5);
    fh.decreaseKey(h70, 4);
    EXPECT_EQ(fh.minimum(), 4);
    fh.decreaseKey(h60, 3);
    EXPECT_EQ(fh.minimum(), 3);
    fh.decreaseKey(h50, 2);
    EXPECT_EQ(fh.minimum(), 2);
    fh.decreaseKey(h40, 1);
    EXPECT_EQ(fh.minimum(), 1);
    fh.decreaseKey(h30, 0);
    EXPECT_EQ(fh.minimum(), 0);
    (void)h10;
    (void)h20;

    std::vector<int> out;
    while (!fh.empty())
    {
        out.push_back(fh.extractMin());
    }
    const std::vector<int> expected = {0, 1, 2, 3, 4, 5, 10, 20};
    EXPECT_EQ(out, expected);
}

TEST(FibonacciHeapTest, RemoveArbitraryNodesWorksForStringsWithoutNegInf)
{
    FibonacciHeap<std::string> fh;
    const NodeHandle<std::string> hA = fh.insert("alpha");
    const NodeHandle<std::string> hB = fh.insert("beta");
    const NodeHandle<std::string> hC = fh.insert("gamma");
    const NodeHandle<std::string> hD = fh.insert("delta");
    const NodeHandle<std::string> hE = fh.insert("epsilon");

    // Trigger consolidation so some nodes become children
    EXPECT_EQ(fh.extractMin(), "alpha");
    (void)hA;
    fh.remove(hC);
    fh.remove(hD);
    EXPECT_EQ(fh.size(), 2U);
    EXPECT_EQ(fh.extractMin(), "beta");
    EXPECT_EQ(fh.extractMin(), "epsilon");
    EXPECT_TRUE(fh.empty());
    (void)hB;
    (void)hE;
}

TEST(FibonacciHeapTest, MergeCombinesHeapsInConstantTime)
{
    FibonacciHeap<int> first;
    FibonacciHeap<int> second;
    first.insert(20);
    first.insert(50);
    second.insert(10);
    second.insert(30);

    first.merge(second);
    EXPECT_TRUE(second.empty());
    EXPECT_EQ(second.size(), 0U);
    EXPECT_EQ(first.size(), 4U);
    EXPECT_EQ(first.minimum(), 10);

    // Merge into empty heap & self-merge & merge empty
    FibonacciHeap<int> target;
    target.merge(second);
    EXPECT_TRUE(target.empty());
    target.merge(first);
    EXPECT_EQ(target.size(), 4U);
    EXPECT_EQ(target.minimum(), 10);
    target.merge(target);
    EXPECT_EQ(target.size(), 4U);

    EXPECT_EQ(target.extractMin(), 10);
    EXPECT_EQ(target.extractMin(), 20);
    EXPECT_EQ(target.extractMin(), 30);
    EXPECT_EQ(target.extractMin(), 50);
}

TEST(FibonacciHeapTest, RuleOfFiveDeepCopyAndMove)
{
    FibonacciHeap<int> original;
    for (int i = 1; i <= 7; ++i)
    {
        original.insert(i * 5);
    }
    EXPECT_EQ(original.extractMin(), 5);

    FibonacciHeap<int> copied(original);
    EXPECT_EQ(copied.size(), original.size());
    EXPECT_EQ(copied.minimum(), original.minimum());
    EXPECT_EQ(copied.extractMin(), 10);
    EXPECT_EQ(original.minimum(), 10);

    FibonacciHeap<int> assigned;
    assigned.insert(999);
    assigned = original;
    EXPECT_EQ(assigned.size(), original.size());
    EXPECT_EQ(assigned.minimum(), 10);

    FibonacciHeap<int> moved(std::move(assigned));
    EXPECT_TRUE(assigned.empty());
    EXPECT_EQ(moved.minimum(), 10);

    FibonacciHeap<int> moveAssigned;
    moveAssigned.insert(123);
    moveAssigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moveAssigned.minimum(), 10);
}

TEST(FibonacciHeapTest, KeysAndStreamOutput)
{
    FibonacciHeap<int> fh;
    std::ostringstream emptyOut;
    emptyOut << fh;
    EXPECT_EQ(emptyOut.str(), "FibonacciHeap{size: 0}");

    fh.insert(30);
    fh.insert(10);
    fh.insert(20);
    std::vector<int> allKeys = fh.keys();
    std::sort(allKeys.begin(), allKeys.end());
    EXPECT_EQ(allKeys, (std::vector<int>{10, 20, 30}));

    std::ostringstream out;
    out << fh;
    EXPECT_NE(out.str().find("size: 3"), std::string::npos);
    EXPECT_NE(out.str().find("min: 10"), std::string::npos);
}

TEST(FibonacciHeapTest, DuplicateKeysAndStressOrder)
{
    FibonacciHeap<int> fh;
    std::vector<int> handlesValues;
    for (int i = 50; i >= 1; --i)
    {
        fh.insert(i % 13);
        handlesValues.push_back(i % 13);
    }
    std::sort(handlesValues.begin(), handlesValues.end());
    std::vector<int> extracted;
    while (!fh.empty())
    {
        extracted.push_back(fh.extractMin());
    }
    EXPECT_EQ(extracted, handlesValues);
}

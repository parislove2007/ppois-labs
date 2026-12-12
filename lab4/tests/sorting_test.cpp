#include <algorithm>
#include <array>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "demo/Book.h"
#include "sorting/HeapSort.h"
#include "sorting/StoogeSort.h"

namespace
{

std::vector<int> shuffledNumbers(int count)
{
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(-1000, 1000);
    std::vector<int> numbers(static_cast<std::size_t>(count));
    std::generate(numbers.begin(), numbers.end(), [&distribution, &generator]() { return distribution(generator); });
    return numbers;
}

} // namespace

TEST(HeapSortTest, EmptyRangeStaysEmpty)
{
    std::vector<int> values;
    sorting::heapSort(values.begin(), values.end());
    EXPECT_TRUE(values.empty());
}

TEST(HeapSortTest, SingleElementStays)
{
    std::vector<int> values{7};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({7}));
}

TEST(HeapSortTest, SortsTwoElements)
{
    std::vector<int> values{2, 1};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2}));
}

TEST(HeapSortTest, SortsAlreadySorted)
{
    std::vector<int> values{1, 2, 3, 4, 5};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(HeapSortTest, SortsReverseSorted)
{
    std::vector<int> values{5, 4, 3, 2, 1};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2, 3, 4, 5}));
}

TEST(HeapSortTest, SortsDuplicates)
{
    std::vector<int> values{3, 1, 3, 2, 1, 2};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 1, 2, 2, 3, 3}));
}

TEST(HeapSortTest, SortsNegativeNumbers)
{
    std::vector<int> values{-5, 3, -1, 0, -3, 8};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({-5, -3, -1, 0, 3, 8}));
}

TEST(HeapSortTest, SortsPlainArray)
{
    int array[7] = {9, 4, 7, 1, 8, 2, 6};
    sorting::heapSort(array, array + 7);
    EXPECT_TRUE(std::is_sorted(std::begin(array), std::end(array)));
}

TEST(HeapSortTest, SortsPlainArrayOfStrings)
{
    std::string array[4] = {"pear", "apple", "fig", "date"};
    sorting::heapSort(array, array + 4);
    EXPECT_EQ(std::string(array[0]), "apple");
    EXPECT_EQ(std::string(array[3]), "pear");
}

TEST(HeapSortTest, SortsVectorOfStrings)
{
    std::vector<std::string> values{"pear", "apple", "fig", "date"};
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<std::string>({"apple", "date", "fig", "pear"}));
}

TEST(HeapSortTest, SortsVectorOfBooks)
{
    std::vector<demo::Book> books{
        demo::Book("Дюна", 412),
        demo::Book("Мы", 213),
        demo::Book("Идиот", 640),
    };
    sorting::heapSort(books.begin(), books.end());
    EXPECT_EQ(books[0], demo::Book("Дюна", 412));
    EXPECT_EQ(books[1], demo::Book("Идиот", 640));
    EXPECT_EQ(books[2], demo::Book("Мы", 213));
}

TEST(HeapSortTest, SortsDescendingWithComparator)
{
    std::vector<int> values{1, 5, 2, 9, 3};
    sorting::heapSort(values.begin(), values.end(), std::greater<int>());
    EXPECT_EQ(values, std::vector<int>({9, 5, 3, 2, 1}));
}

TEST(HeapSortTest, SortsBooksByPagesWithLambda)
{
    std::vector<demo::Book> books{
        demo::Book("Дюна", 412),
        demo::Book("Мы", 213),
        demo::Book("Идиот", 640),
    };
    sorting::heapSort(books.begin(), books.end(), [](const demo::Book& left, const demo::Book& right) {
        return left.pages() < right.pages();
    });
    EXPECT_EQ(books[0].pages(), 213);
    EXPECT_EQ(books[2].pages(), 640);
}

TEST(HeapSortTest, MatchesStdSortOnShuffledHundred)
{
    std::vector<int> values = shuffledNumbers(100);
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    sorting::heapSort(values.begin(), values.end());
    EXPECT_EQ(values, expected);
}

TEST(StoogeSortTest, EmptyRangeStaysEmpty)
{
    std::vector<int> values;
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_TRUE(values.empty());
}

TEST(StoogeSortTest, SingleElementStays)
{
    std::vector<int> values{7};
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({7}));
}

TEST(StoogeSortTest, SortsTwoElements)
{
    std::vector<int> values{2, 1};
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2}));
}

TEST(StoogeSortTest, SortsThreeElements)
{
    std::vector<int> values{3, 1, 2};
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2, 3}));
}

TEST(StoogeSortTest, SortsReverseSorted)
{
    std::vector<int> values{6, 5, 4, 3, 2, 1};
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 2, 3, 4, 5, 6}));
}

TEST(StoogeSortTest, SortsDuplicates)
{
    std::vector<int> values{3, 1, 3, 2, 1};
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<int>({1, 1, 2, 3, 3}));
}

TEST(StoogeSortTest, SortsPlainArray)
{
    int array[5] = {9, 4, 7, 1, 8};
    sorting::stoogeSort(array, array + 5);
    EXPECT_TRUE(std::is_sorted(std::begin(array), std::end(array)));
}

TEST(StoogeSortTest, SortsVectorOfStrings)
{
    std::vector<std::string> values{"pear", "apple", "fig", "date"};
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, std::vector<std::string>({"apple", "date", "fig", "pear"}));
}

TEST(StoogeSortTest, SortsVectorOfBooks)
{
    std::vector<demo::Book> books{
        demo::Book("Дюна", 412),
        demo::Book("Мы", 213),
        demo::Book("Идиот", 640),
    };
    sorting::stoogeSort(books.begin(), books.end());
    EXPECT_EQ(books[0], demo::Book("Дюна", 412));
    EXPECT_EQ(books[2], demo::Book("Мы", 213));
}

TEST(StoogeSortTest, SortsDescendingWithComparator)
{
    std::vector<int> values{1, 5, 2, 9, 3};
    sorting::stoogeSort(values.begin(), values.end(), std::greater<int>());
    EXPECT_EQ(values, std::vector<int>({9, 5, 3, 2, 1}));
}

TEST(StoogeSortTest, MatchesStdSortOnShuffledHundred)
{
    std::vector<int> values = shuffledNumbers(100);
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    sorting::stoogeSort(values.begin(), values.end());
    EXPECT_EQ(values, expected);
}

TEST(SortingAgreementTest, HeapAndStoogeProduceSameOrder)
{
    const std::vector<int> source = shuffledNumbers(60);
    std::vector<int> byHeap = source;
    std::vector<int> byStooge = source;
    sorting::heapSort(byHeap.begin(), byHeap.end());
    sorting::stoogeSort(byStooge.begin(), byStooge.end());
    EXPECT_EQ(byHeap, byStooge);
}

TEST(BookTest, StoresTitleAndPages)
{
    const demo::Book book("Дюна", 412);
    EXPECT_EQ(book.title(), "Дюна");
    EXPECT_EQ(book.pages(), 412);
}

TEST(BookTest, ComparesByTitleThenPages)
{
    const demo::Book first("Азазель", 300);
    const demo::Book second("Дюна", 412);
    const demo::Book third("Дюна", 700);
    EXPECT_TRUE(first < second);
    EXPECT_TRUE(second < third);
    EXPECT_TRUE(third > first);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(second <= third);
    EXPECT_TRUE(third >= second);
    EXPECT_TRUE(second >= second);
    EXPECT_FALSE(second < second);
    EXPECT_FALSE(second > second);
    EXPECT_FALSE(first >= second);
    EXPECT_FALSE(first > second);
}

TEST(BookTest, EqualityComparesBothFields)
{
    const demo::Book left("Дюна", 412);
    const demo::Book same("Дюна", 412);
    const demo::Book other("Дюна", 413);
    EXPECT_TRUE(left == same);
    EXPECT_TRUE(left != other);
    EXPECT_FALSE(left != same);
    EXPECT_FALSE(left == other);
}

TEST(BookTest, RejectsEmptyTitle)
{
    EXPECT_THROW(demo::Book("", 100), std::invalid_argument);
}

TEST(BookTest, RejectsNonPositivePages)
{
    EXPECT_THROW(demo::Book("Дюна", 0), std::invalid_argument);
    EXPECT_THROW(demo::Book("Дюна", -1), std::invalid_argument);
}

TEST(BookTest, PrintsTitleAndPages)
{
    const demo::Book book("Дюна", 412);
    std::ostringstream stream;
    stream << book;
    EXPECT_NE(stream.str().find("Дюна"), std::string::npos);
    EXPECT_NE(stream.str().find("412"), std::string::npos);
}

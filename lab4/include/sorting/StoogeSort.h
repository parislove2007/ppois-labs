#pragma once

#include <cstddef>
#include <functional>
#include <utility>

namespace sorting
{

namespace detail
{

/** @brief Число частей, на которые stooge sort делит диапазон. */
constexpr std::size_t kStoogePartCount = 3;

/** @brief Минимальная длина диапазона, на которой алгоритм рекурсирует. */
constexpr std::size_t kStoogeMinRecursiveSize = 3;

} // namespace detail

/**
 * @brief Обобщённая сортировка stooge sort.
 *
 * Учебный алгоритм: если крайние элементы диапазона нарушают
 * порядок — меняются местами; затем рекурсивно сортируются первые
 * 2/3 диапазона, последние 2/3 и снова первые 2/3. Работает с
 * массивами и стандартными динамическими контейнерами; элементы —
 * любого типа с компаратором порядка.
 *
 * Сложность: O(n^2.7095) — намеренно хуже практичных алгоритмов,
 * алгоритм неустойчив.
 *
 * @tparam RandomIt Итератор произвольного доступа.
 * @tparam Compare Функтор строгого порядка «меньше».
 */
template <typename RandomIt, typename Compare>
void stoogeSort(RandomIt first, RandomIt last, Compare compare)
{
    const std::size_t size = static_cast<std::size_t>(last - first);
    if (size < 2)
    {
        return;
    }
    if (compare(*(last - 1), *first))
    {
        std::swap(*first, *(last - 1));
    }
    if (size < detail::kStoogeMinRecursiveSize)
    {
        return;
    }
    const std::size_t third = size / detail::kStoogePartCount;
    const auto offset = static_cast<std::ptrdiff_t>(third);
    stoogeSort(first, last - offset, compare);
    stoogeSort(first + offset, last, compare);
    stoogeSort(first, last - offset, compare);
}

/**
 * @brief Перегрузка stoogeSort с порядком по возрастанию.
 */
template <typename RandomIt>
void stoogeSort(RandomIt first, RandomIt last)
{
    stoogeSort(first, last, std::less<>());
}

}

#pragma once

#include <cstddef>
#include <functional>
#include <utility>

namespace sorting
{

namespace detail
{

/** @brief Арность пирамиды: у узла i дети 2i+1 и 2i+2 (двоичная куча). */
constexpr std::size_t kHeapArity = 2;

/**
 * @brief Проталкивает узел вниз по пирамиде.
 * @param first Начало сортируемого диапазона.
 * @param parent Индекс просеиваемого узла.
 * @param size Число узлов текущей пирамиды.
 * @param compare Компаратор порядка («меньше»).
 */
template <typename RandomIt, typename Compare>
void siftDown(RandomIt first, std::size_t parent, std::size_t size, Compare compare)
{
    while (true)
    {
        const std::size_t left = kHeapArity * parent + 1;
        if (left >= size)
        {
            return;
        }
        std::size_t largest = left;
        const std::size_t right = left + 1;
        if (right < size && compare(first[largest], first[right]))
        {
            largest = right;
        }
        if (!compare(first[parent], first[largest]))
        {
            return;
        }
        std::swap(first[parent], first[largest]);
        parent = largest;
    }
}

} // namespace detail

/**
 * @brief Обобщённая пирамидальная сортировка (heapsort).
 *
 * Сортирует диапазон произвольного доступа: массив (пара указателей)
 * или стандартный динамический контейнер (std::vector, std::deque)
 * через пару итераторов. Элементы — любого встроенного или
 * пользовательского типа, порядок задаётся компаратором; перегрузка
 * без компаратора сортирует по возрастанию.
 *
 * Сложность: O(n log n) в худшем случае; дополнительная память O(1).
 * Алгоритм неустойчив: равные элементы могут меняться местами.
 *
 * @tparam RandomIt Итератор произвольного доступа.
 * @tparam Compare Функтор строгого порядка «меньше».
 */
template <typename RandomIt, typename Compare>
void heapSort(RandomIt first, RandomIt last, Compare compare)
{
    const std::size_t size = static_cast<std::size_t>(last - first);
    if (size < 2)
    {
        return;
    }
    for (std::size_t offset = size / detail::kHeapArity; offset > 0; --offset)
    {
        detail::siftDown(first, offset - 1, size, compare);
    }
    for (std::size_t boundary = size; boundary > 1; --boundary)
    {
        std::swap(first[0], first[boundary - 1]);
        detail::siftDown(first, 0, boundary - 1, compare);
    }
}

/**
 * @brief Перегрузка heapSort с порядком по возрастанию.
 */
template <typename RandomIt>
void heapSort(RandomIt first, RandomIt last)
{
    heapSort(first, last, std::less<>());
}

}

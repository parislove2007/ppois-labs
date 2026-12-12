#pragma once

#include <iosfwd>
#include <string>

namespace demo
{

/**
 * @brief Демонстрационный пользовательский тип для обобщённых алгоритмов.
 *
 * Книга с названием и числом страниц. Реализует operator< и
 * operator== (через них C++20 выводит весь набор сравнений), поэтому
 * подходит и как элемент сортируемого диапазона, и как значение
 * вершины графа.
 */
class Book
{
public:
    /**
     * @brief Создаёт книгу.
     * @param title Название; не может быть пустым.
     * @param pages Число страниц; должно быть положительным.
     * @throws std::invalid_argument Если название пусто или число
     *         страниц не положительно.
     */
    Book(std::string title, int pages);

    /** @return Название книги. */
    const std::string& title() const noexcept;

    /** @return Число страниц. */
    int pages() const noexcept;

    /** @brief Порядок: название, затем число страниц. */
    bool operator<(const Book& other) const noexcept;
    bool operator>(const Book& other) const noexcept;
    bool operator<=(const Book& other) const noexcept;
    bool operator>=(const Book& other) const noexcept;

    bool operator==(const Book& other) const noexcept;
    bool operator!=(const Book& other) const noexcept;

private:
    std::string title_;
    int pages_;
};

/** @brief Печатает книгу в виде «Название (N стр.)». */
std::ostream& operator<<(std::ostream& os, const Book& book);

}

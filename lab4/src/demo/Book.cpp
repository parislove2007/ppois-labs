#include "demo/Book.h"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace demo
{

Book::Book(std::string title, int pages)
    : title_(std::move(title)),
      pages_(pages)
{
    if (title_.empty())
    {
        throw std::invalid_argument("Название книги не может быть пустым");
    }
    if (pages_ <= 0)
    {
        throw std::invalid_argument("Число страниц должно быть положительным");
    }
}

const std::string& Book::title() const noexcept
{
    return title_;
}

int Book::pages() const noexcept
{
    return pages_;
}

bool Book::operator<(const Book& other) const noexcept
{
    if (title_ != other.title_)
    {
        return title_ < other.title_;
    }
    return pages_ < other.pages_;
}

bool Book::operator>(const Book& other) const noexcept
{
    return other < *this;
}

bool Book::operator<=(const Book& other) const noexcept
{
    return !(other < *this);
}

bool Book::operator>=(const Book& other) const noexcept
{
    return !(*this < other);
}

bool Book::operator==(const Book& other) const noexcept
{
    return title_ == other.title_ && pages_ == other.pages_;
}

bool Book::operator!=(const Book& other) const noexcept
{
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Book& book)
{
    os << book.title() << " (" << book.pages() << " стр.)";
    return os;
}

}

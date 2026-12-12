#include "ConsoleMenu.h"

#include <memory>
#include <sstream>

#include "demo/Book.h"
#include "sorting/HeapSort.h"
#include "sorting/StoogeSort.h"

namespace app
{

namespace
{

std::string commandOf(const std::string& line)
{
    std::istringstream parser(line);
    std::string command;
    parser >> command;
    return command;
}

std::string restAfterCommand(const std::string& line)
{
    std::istringstream parser(line);
    std::string command;
    std::string rest;
    parser >> command;
    std::getline(parser, rest);
    if (!rest.empty() && rest.front() == ' ')
    {
        rest.erase(0, 1);
    }
    return rest;
}

int parseVertex(const std::string& argument)
{
    std::istringstream parser(argument);
    int value = 0;
    parser >> value;
    return value;
}

bool parseTwoVertices(const std::string& argument, int& from, int& to)
{
    std::istringstream parser(argument);
    return static_cast<bool>(parser >> from >> to);
}

} // namespace

ConsoleMenu::ConsoleMenu(std::istream& in, std::ostream& out, graph::Graph<int>& graph)
    : in_(in),
      out_(out),
      graph_(graph)
{
}

void ConsoleMenu::run()
{
    showHelp();
    std::string line;
    while (true)
    {
        out_ << "> ";
        if (!std::getline(in_, line))
        {
            break;
        }
        if (line == "exit")
        {
            break;
        }
        if (!line.empty())
        {
            try
            {
                handleCommand(line);
            }
            catch (const graph::GraphException& error)
            {
                out_ << "Ошибка: " << error.what() << '\n';
            }
        }
    }
}

void ConsoleMenu::handleCommand(const std::string& line)
{
    const std::string command = commandOf(line);
    const std::string argument = restAfterCommand(line);
    if (command == "help")
    {
        showHelp();
    }
    else if (command == "heap")
    {
        doHeapSortArray();
    }
    else if (command == "stooge")
    {
        doStoogeSortArray();
    }
    else if (command == "heapvec")
    {
        doHeapSortVector();
    }
    else if (command == "stoogevec")
    {
        doStoogeSortVector();
    }
    else if (command == "books")
    {
        doBookSortDemo();
    }
    else if (command == "addv")
    {
        doAddVertex(argument);
    }
    else if (command == "adde")
    {
        doAddEdge(argument);
    }
    else if (command == "rmv")
    {
        doRemoveVertex(argument);
    }
    else if (command == "rme")
    {
        doRemoveEdge(argument);
    }
    else if (command == "hasv")
    {
        doHasVertex(argument);
    }
    else if (command == "hase")
    {
        doHasEdge(argument);
    }
    else if (command == "counts")
    {
        doCounts();
    }
    else if (command == "degrees")
    {
        doDegrees(argument);
    }
    else if (command == "edeg")
    {
        doEdgeDegree(argument);
    }
    else if (command == "list")
    {
        doListVertices();
    }
    else if (command == "rlist")
    {
        doListVerticesReverse();
    }
    else if (command == "edges")
    {
        doListEdges();
    }
    else if (command == "redges")
    {
        doListEdgesReverse();
    }
    else if (command == "incident")
    {
        doListIncident(argument);
    }
    else if (command == "adjacent")
    {
        doListAdjacent(argument);
    }
    else if (command == "radjacent")
    {
        doListAdjacentReverse(argument);
    }
    else if (command == "fadjacent")
    {
        doListAdjacentForward(argument);
    }
    else if (command == "print")
    {
        doPrint();
    }
    else if (command == "copy")
    {
        doCopyDemo();
    }
    else if (command == "erasei")
    {
        doEraseByIndex(argument);
    }
    else if (command == "clear")
    {
        graph_.clear();
        out_ << "Граф очищен\n";
    }
    else
    {
        out_ << "Неизвестная команда, введите help\n";
    }
}

void ConsoleMenu::showHelp()
{
    out_ << "Команды лабораторной №4 (обобщённое программирование):\n"
         << "Сортировки:\n"
         << "  heap            — heapsort массива введённых чисел\n"
         << "  stooge          — stooge sort массива введённых чисел\n"
         << "  heapvec         — heapsort std::vector<int>\n"
         << "  stoogevec       — stooge sort std::vector<int>\n"
         << "  books           — сортировка объектов Book с компараторами\n"
         << "Граф (значения вершин — целые числа):\n"
         << "  addv <v>        — добавить вершину\n"
         << "  adde <a> <b>    — добавить ребро a -> b\n"
         << "  rmv <v>         — удалить вершину\n"
         << "  rme <a> <b>     — удалить ребро a -> b\n"
         << "  hasv <v>        — есть ли вершина\n"
         << "  hase <a> <b>    — есть ли ребро\n"
         << "  counts          — число вершин и рёбер\n"
         << "  degrees <v>     — степени вершины (in, out, полная)\n"
         << "  edeg <a> <b>    — степень ребра\n"
         << "  list            — вершины в порядке добавления\n"
         << "  rlist           — вершины в обратном порядке (reverse)\n"
         << "  edges           — рёбра в порядке добавления\n"
         << "  redges          — рёбра в обратном порядке\n"
         << "  incident <v>    — рёбра, инцидентные вершине\n"
         << "  adjacent <v>    — смежные вершины (двунаправленный)\n"
         << "  radjacent <v>   — смежные вершины в обратном порядке\n"
         << "  fadjacent <v>   — смежные вершины (однонаправленный)\n"
         << "  print           — текстовое представление графа\n"
         << "  copy            — копирование через operator= и сравнение\n"
         << "  erasei <n>      — удалить n-ю вершину по итератору\n"
         << "  clear           — очистить граф\n"
         << "  help            — этот список\n"
         << "  exit            — выход\n";
}

void ConsoleMenu::doHeapSortArray()
{
    const std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    const std::unique_ptr<int[]> array(new int[numbers.size()]);
    std::copy(numbers.begin(), numbers.end(), array.get());
    sorting::heapSort(array.get(), array.get() + numbers.size());
    out_ << "Отсортированный массив: ";
    for (std::size_t index = 0; index < numbers.size(); ++index)
    {
        out_ << array[index] << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doStoogeSortArray()
{
    const std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    const std::unique_ptr<int[]> array(new int[numbers.size()]);
    std::copy(numbers.begin(), numbers.end(), array.get());
    sorting::stoogeSort(array.get(), array.get() + numbers.size());
    out_ << "Отсортированный массив: ";
    for (std::size_t index = 0; index < numbers.size(); ++index)
    {
        out_ << array[index] << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doHeapSortVector()
{
    std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    sorting::heapSort(numbers.begin(), numbers.end());
    out_ << "Отсортированный vector: ";
    printNumbers(numbers);
}

void ConsoleMenu::doStoogeSortVector()
{
    std::vector<int> numbers = readNumbers();
    if (numbers.empty())
    {
        out_ << "Пустой ввод\n";
        return;
    }
    sorting::stoogeSort(numbers.begin(), numbers.end());
    out_ << "Отсортированный vector: ";
    printNumbers(numbers);
}

void ConsoleMenu::doBookSortDemo()
{
    std::vector<demo::Book> books = {
        demo::Book("Дюна", 412),
        demo::Book("Основание", 255),
        demo::Book("Гиперион", 482),
        demo::Book("Идиот", 640),
        demo::Book("Мы", 213),
    };
    out_ << "Исходный список:\n";
    for (const demo::Book& book : books)
    {
        out_ << "  " << book << '\n';
    }
    sorting::heapSort(books.begin(), books.end());
    out_ << "heapSort по умолчанию (название, затем страницы):\n";
    for (const demo::Book& book : books)
    {
        out_ << "  " << book << '\n';
    }
    sorting::heapSort(books.begin(), books.end(), [](const demo::Book& left, const demo::Book& right) {
        return left.pages() < right.pages();
    });
    out_ << "heapSort по числу страниц (лямбда-компаратор):\n";
    for (const demo::Book& book : books)
    {
        out_ << "  " << book << '\n';
    }
    sorting::stoogeSort(books.begin(), books.end(), [](const demo::Book& left, const demo::Book& right) {
        return left.pages() > right.pages();
    });
    out_ << "stoogeSort по убыванию страниц (лямбда-компаратор):\n";
    for (const demo::Book& book : books)
    {
        out_ << "  " << book << '\n';
    }
}

void ConsoleMenu::doAddVertex(const std::string& argument)
{
    graph_.addVertex(parseVertex(argument));
    out_ << "Вершина добавлена\n";
}

void ConsoleMenu::doAddEdge(const std::string& argument)
{
    int from = 0;
    int to = 0;
    if (!parseTwoVertices(argument, from, to))
    {
        out_ << "Использование: adde <из> <в>\n";
        return;
    }
    graph_.addEdge(from, to);
    out_ << "Ребро добавлено\n";
}

void ConsoleMenu::doRemoveVertex(const std::string& argument)
{
    graph_.removeVertex(parseVertex(argument));
    out_ << "Вершина удалена\n";
}

void ConsoleMenu::doRemoveEdge(const std::string& argument)
{
    int from = 0;
    int to = 0;
    if (!parseTwoVertices(argument, from, to))
    {
        out_ << "Использование: rme <из> <в>\n";
        return;
    }
    graph_.removeEdge(from, to);
    out_ << "Ребро удалено\n";
}

void ConsoleMenu::doHasVertex(const std::string& argument)
{
    out_ << (graph_.containsVertex(parseVertex(argument)) ? "вершина есть" : "вершины нет") << '\n';
}

void ConsoleMenu::doHasEdge(const std::string& argument)
{
    int from = 0;
    int to = 0;
    if (!parseTwoVertices(argument, from, to))
    {
        out_ << "Использование: hase <из> <в>\n";
        return;
    }
    out_ << (graph_.containsEdge(from, to) ? "ребро есть" : "ребра нет") << '\n';
}

void ConsoleMenu::doCounts()
{
    out_ << "Вершин: " << graph_.vertexCount() << ", рёбер: " << graph_.edgeCount()
         << ", пустой: " << (graph_.empty() ? "да" : "нет") << '\n';
}

void ConsoleMenu::doDegrees(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Входящая: " << graph_.inDegree(value)
         << ", исходящая: " << graph_.outDegree(value)
         << ", полная: " << graph_.degree(value) << '\n';
}

void ConsoleMenu::doEdgeDegree(const std::string& argument)
{
    int from = 0;
    int to = 0;
    if (!parseTwoVertices(argument, from, to))
    {
        out_ << "Использование: edeg <из> <в>\n";
        return;
    }
    out_ << "Степень ребра: " << graph_.edgeDegree(from, to) << '\n';
}

void ConsoleMenu::doListVertices()
{
    out_ << "Вершины: ";
    for (auto it = graph_.cVerticesBegin(); it != graph_.cVerticesEnd(); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListVerticesReverse()
{
    out_ << "Вершины в обратном порядке: ";
    for (auto it = graph_.crVerticesBegin(); it != graph_.crVerticesEnd(); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListEdges()
{
    out_ << "Рёбра: ";
    for (auto it = graph_.cEdgesBegin(); it != graph_.cEdgesEnd(); ++it)
    {
        out_ << '(' << *it << ") ";
    }
    out_ << '\n';
}

void ConsoleMenu::doListEdgesReverse()
{
    out_ << "Рёбра в обратном порядке: ";
    for (auto it = graph_.crEdgesBegin(); it != graph_.crEdgesEnd(); ++it)
    {
        out_ << '(' << *it << ") ";
    }
    out_ << '\n';
}

void ConsoleMenu::doListIncident(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Инцидентные рёбра: ";
    for (auto it = graph_.cIncidentEdgesBegin(value); it != graph_.cIncidentEdgesEnd(value); ++it)
    {
        out_ << '(' << *it << ") ";
    }
    out_ << '\n';
}

void ConsoleMenu::doListAdjacent(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Смежные вершины: ";
    for (auto it = graph_.cAdjacentBegin(value); it != graph_.cAdjacentEnd(value); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListAdjacentReverse(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Смежные вершины в обратном порядке: ";
    for (auto it = graph_.crAdjacentBegin(value); it != graph_.crAdjacentEnd(value); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doListAdjacentForward(const std::string& argument)
{
    const int value = parseVertex(argument);
    out_ << "Смежные вершины (однонаправленный обход): ";
    for (auto it = graph_.cForwardAdjacentBegin(value); it != graph_.cForwardAdjacentEnd(value); ++it)
    {
        out_ << *it << ' ';
    }
    out_ << '\n';
}

void ConsoleMenu::doPrint()
{
    out_ << graph_ << '\n';
}

void ConsoleMenu::doCopyDemo()
{
    graph::Graph<int> copy;
    copy = graph_;
    copy.addVertex(1000);
    out_ << "Копия создана через operator= и дополнена вершиной 1000\n";
    out_ << "Копия равна оригиналу: " << (copy == graph_ ? "да" : "нет") << '\n';
    out_ << "Оригинал меньше изменённой копии: " << (graph_ < copy ? "да" : "нет") << '\n';
    out_ << "Вершин в оригинале не изменилось: " << graph_.vertexCount() << '\n';
}

void ConsoleMenu::doEraseByIndex(const std::string& argument)
{
    std::istringstream parser(argument);
    std::size_t index = 0;
    if (!(parser >> index))
    {
        out_ << "Использование: erasei <номер>\n";
        return;
    }
    auto position = graph_.verticesBegin();
    for (std::size_t step = 0; step < index; ++step)
    {
        if (position == graph_.verticesEnd())
        {
            break;
        }
        ++position;
    }
    if (position == graph_.verticesEnd())
    {
        out_ << "Индекс за пределами списка вершин\n";
        return;
    }
    graph_.eraseVertex(position);
    out_ << "Вершина удалена по итератору\n";
    doListVertices();
}

std::vector<int> ConsoleMenu::readNumbers()
{
    out_ << "Введите числа через пробел (пустая строка — конец): ";
    std::string line;
    std::getline(in_, line);
    std::istringstream parser(line);
    std::vector<int> numbers;
    int value = 0;
    while (parser >> value)
    {
        numbers.push_back(value);
    }
    return numbers;
}

void ConsoleMenu::printNumbers(const std::vector<int>& numbers)
{
    for (const int value : numbers)
    {
        out_ << value << ' ';
    }
    out_ << '\n';
}

}

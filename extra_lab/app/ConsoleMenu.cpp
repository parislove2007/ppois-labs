#include "ConsoleMenu.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace cli
{

namespace
{

std::string trim(const std::string& value)
{
    const std::size_t begin = value.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos)
    {
        return "";
    }
    const std::size_t end = value.find_last_not_of(" \t\r\n");
    return value.substr(begin, end - begin + 1);
}

std::string commandOf(const std::string& line)
{
    std::istringstream stream(line);
    std::string word;
    stream >> word;
    return word;
}

std::string restAfterCommand(const std::string& line)
{
    const std::size_t space = line.find_first_of(" \t");
    if (space == std::string::npos)
    {
        return "";
    }
    return trim(line.substr(space));
}

}

ConsoleMenu::ConsoleMenu(std::istream& in, std::ostream& out)
    : in_(in),
      out_(out)
{
}

void ConsoleMenu::run()
{
    showHelp();
    std::string line;
    while (out_ << "> " && std::getline(in_, line))
    {
        const std::string trimmed = trim(line);
        if (trimmed.empty())
        {
            continue;
        }
        if (commandOf(trimmed) == "exit")
        {
            break;
        }
        try
        {
            handleCommand(trimmed);
        }
        catch (const std::exception& error)
        {
            out_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void ConsoleMenu::showHelp()
{
    out_ << "Дополнительная лабораторная (вариант 5 — Фибоначчиева куча и BFS):\n"
         << "Фибоначчиева куча:\n"
         << "  hins <k>           — вставить ключ k (возвращает id узла)\n"
         << "  hmin               — показать минимум\n"
         << "  hext               — извлечь минимум (extractMin + consolidate)\n"
         << "  hdec <id> <newKey> — уменьшить ключ узла id (decreaseKey)\n"
         << "  hrm <id>           — удалить узел id\n"
         << "  hmerge <k1 k2 ...> — создать вторую кучу и слить за O(1)\n"
         << "  hprint             — показать состояние кучи и корни\n"
         << "  hclear             — очистить кучу\n"
         << "Граф и BFS:\n"
         << "  gmode <dir|undir>  — сменить режим графа (очищает граф)\n"
         << "  addv <v>           — добавить вершину\n"
         << "  adde <a> <b>       — добавить ребро\n"
         << "  bfs <start>        — обход в ширину и расстояния\n"
         << "  path <a> <b>       — кратчайший путь через BFS\n"
         << "  comps              — компоненты связности\n"
         << "  gprint             — списки смежности графа\n"
         << "  gclear             — очистить граф\n"
         << "Общие:\n"
         << "  help               — этот список\n"
         << "  exit               — выход\n";
}

void ConsoleMenu::handleCommand(const std::string& line)
{
    const std::string command = commandOf(line);
    const std::string argument = restAfterCommand(line);
    if (command == "help")
    {
        showHelp();
        return;
    }
    if (handleHeapCommand(command, argument) || handleGraphCommand(command, argument))
    {
        return;
    }
    out_ << "Неизвестная команда: " << command << " (введите help)\n";
}

bool ConsoleMenu::handleHeapCommand(const std::string& command, const std::string& argument)
{
    if (command == "hins") { doHeapInsert(argument); return true; }
    if (command == "hmin") { doHeapMin(); return true; }
    if (command == "hext") { doHeapExtract(); return true; }
    if (command == "hdec") { doHeapDecrease(argument); return true; }
    if (command == "hrm") { doHeapRemove(argument); return true; }
    if (command == "hmerge") { doHeapMerge(argument); return true; }
    if (command == "hprint") { doHeapPrint(); return true; }
    if (command == "hclear") { doHeapClear(); return true; }
    return false;
}

bool ConsoleMenu::handleGraphCommand(const std::string& command, const std::string& argument)
{
    if (command == "gmode") { doGraphMode(argument); return true; }
    if (command == "addv") { doAddVertex(argument); return true; }
    if (command == "adde") { doAddEdge(argument); return true; }
    if (command == "bfs") { doBfs(argument); return true; }
    if (command == "path") { doShortestPath(argument); return true; }
    if (command == "comps") { doComponents(); return true; }
    if (command == "gprint") { doGraphPrint(); return true; }
    if (command == "gclear") { doGraphClear(); return true; }
    return false;
}

void ConsoleMenu::doHeapInsert(const std::string& argument)
{
    const int key = parseInt(argument);
    const int id = nextHandleId_++;
    handles_[id] = heap_.insert(key);
    out_ << "Вставлен ключ " << key << " (id=" << id << ")\n";
}

void ConsoleMenu::doHeapMin()
{
    out_ << "Минимум: " << heap_.minimum() << '\n';
}

void ConsoleMenu::doHeapExtract()
{
    const heap::NodeHandle<int> minHandle = heap_.minimumHandle();
    dropHandle(minHandle);
    const int value = heap_.extractMin();
    out_ << "Извлечён минимум: " << value << " (корней осталось: " << heap_.rootCount() << ")\n";
}

void ConsoleMenu::doHeapDecrease(const std::string& argument)
{
    const auto [id, newKey] = parsePair(argument);
    const auto it = handles_.find(id);
    if (it == handles_.end())
    {
        throw extra::InvalidHandleException("Узел с таким id не найден");
    }
    heap_.decreaseKey(it->second, newKey);
    out_ << "Ключ узла id=" << id << " уменьшен до " << newKey << '\n';
}

void ConsoleMenu::doHeapRemove(const std::string& argument)
{
    const int id = parseInt(argument);
    const auto it = handles_.find(id);
    if (it == handles_.end())
    {
        throw extra::InvalidHandleException("Узел с таким id не найден");
    }
    heap_.remove(it->second);
    handles_.erase(it);
    out_ << "Узел id=" << id << " удалён\n";
}

void ConsoleMenu::doHeapMerge(const std::string& argument)
{
    std::istringstream stream(argument);
    heap::FibonacciHeap<int> other;
    int value = 0;
    std::size_t added = 0;
    while (stream >> value)
    {
        const int id = nextHandleId_++;
        handles_[id] = other.insert(value);
        ++added;
    }
    if (added == 0)
    {
        throw std::invalid_argument("Укажите хотя бы один ключ для слияния");
    }
    heap_.merge(other);
    out_ << "Слито элементов: " << added << ", всего в куче: " << heap_.size() << '\n';
}

void ConsoleMenu::doHeapPrint()
{
    out_ << heap_ << " (деревьев: " << heap_.rootCount() << ")\n";
}

void ConsoleMenu::doHeapClear()
{
    heap_.clear();
    handles_.clear();
    out_ << "Куча очищена\n";
}

void ConsoleMenu::doGraphMode(const std::string& argument)
{
    if (argument == "dir")
    {
        graph_ = bfs::Graph<int>(true);
        out_ << "Режим графа: ориентированный\n";
        return;
    }
    if (argument == "undir")
    {
        graph_ = bfs::Graph<int>(false);
        out_ << "Режим графа: неориентированный\n";
        return;
    }
    throw std::invalid_argument("Используйте gmode dir или gmode undir");
}

void ConsoleMenu::doAddVertex(const std::string& argument)
{
    const int vertex = parseInt(argument);
    graph_.addVertex(vertex);
    out_ << "Вершина " << vertex << " добавлена\n";
}

void ConsoleMenu::doAddEdge(const std::string& argument)
{
    const auto [from, to] = parsePair(argument);
    graph_.addEdge(from, to);
    out_ << "Ребро " << from << (graph_.isDirected() ? " -> " : " -- ") << to << " добавлено\n";
}

void ConsoleMenu::doBfs(const std::string& argument)
{
    const int start = parseInt(argument);
    const bfs::BfsResult<int> result = bfs::breadthFirstSearch(graph_, start);
    out_ << "Порядок BFS:";
    for (const int vertex : result.order)
    {
        out_ << ' ' << vertex;
    }
    out_ << "\nРасстояния:";
    for (const int vertex : result.order)
    {
        out_ << ' ' << vertex << "(d=" << result.distances.at(vertex) << ')';
    }
    out_ << '\n';
}

void ConsoleMenu::doShortestPath(const std::string& argument)
{
    const auto [start, target] = parsePair(argument);
    const std::vector<int> path = bfs::shortestPath(graph_, start, target);
    if (path.empty())
    {
        out_ << "Путь не найден\n";
        return;
    }
    out_ << "Кратчайший путь:";
    for (std::size_t i = 0; i < path.size(); ++i)
    {
        out_ << (i == 0 ? " " : " -> ") << path[i];
    }
    out_ << " (длина " << (path.size() - 1) << ")\n";
}

void ConsoleMenu::doComponents()
{
    const std::vector<std::vector<int>> components = bfs::connectedComponents(graph_);
    out_ << "Компонент связности: " << components.size() << '\n';
    for (std::size_t i = 0; i < components.size(); ++i)
    {
        out_ << "  [" << (i + 1) << "]:";
        for (const int vertex : components[i])
        {
            out_ << ' ' << vertex;
        }
        out_ << '\n';
    }
}

void ConsoleMenu::doGraphPrint()
{
    out_ << graph_ << '\n';
}

void ConsoleMenu::doGraphClear()
{
    graph_.clear();
    out_ << "Граф очищен\n";
}

void ConsoleMenu::dropHandle(heap::NodeHandle<int> target)
{
    const auto it = std::find_if(handles_.begin(), handles_.end(), [target](const auto& entry) {
        return entry.second == target;
    });
    if (it != handles_.end())
    {
        handles_.erase(it);
    }
}

int ConsoleMenu::parseInt(const std::string& text)
{
    std::istringstream stream(text);
    int value = 0;
    std::string extraToken;
    if (!(stream >> value) || (stream >> extraToken))
    {
        throw std::invalid_argument("Ожидалось одно целое число");
    }
    return value;
}

std::pair<int, int> ConsoleMenu::parsePair(const std::string& text)
{
    std::istringstream stream(text);
    int first = 0;
    int second = 0;
    std::string extraToken;
    if (!(stream >> first >> second) || (stream >> extraToken))
    {
        throw std::invalid_argument("Ожидалось два целых числа");
    }
    return {first, second};
}

}

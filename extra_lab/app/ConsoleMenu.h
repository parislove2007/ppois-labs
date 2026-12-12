#pragma once

#include <iostream>
#include <map>
#include <string>

#include "bfs/BreadthFirstSearch.h"
#include "heap/FibonacciHeap.h"

namespace cli
{

/**
 * @brief Интерактивное консольное меню для Фибоначчиевой кучи и алгоритма BFS.
 *
 * Отделено от доменной логики: взаимодействует с FibonacciHeap и bfs::Graph
 * исключительно через их публичный интерфейс.
 */
class ConsoleMenu
{
public:
    ConsoleMenu(std::istream& in, std::ostream& out);

    /** @brief Запускает цикл чтения и выполнения команд до exit или EOF. */
    void run();

private:
    void showHelp();
    void handleCommand(const std::string& line);
    bool handleHeapCommand(const std::string& command, const std::string& argument);
    bool handleGraphCommand(const std::string& command, const std::string& argument);

    void doHeapInsert(const std::string& argument);
    void doHeapMin();
    void doHeapExtract();
    void doHeapDecrease(const std::string& argument);
    void doHeapRemove(const std::string& argument);
    void doHeapMerge(const std::string& argument);
    void doHeapPrint();
    void doHeapClear();

    void doGraphMode(const std::string& argument);
    void doAddVertex(const std::string& argument);
    void doAddEdge(const std::string& argument);
    void doBfs(const std::string& argument);
    void doShortestPath(const std::string& argument);
    void doComponents();
    void doGraphPrint();
    void doGraphClear();

    void dropHandle(heap::NodeHandle<int> target);
    static int parseInt(const std::string& text);
    static std::pair<int, int> parsePair(const std::string& text);

    std::istream& in_;
    std::ostream& out_;
    heap::FibonacciHeap<int> heap_;
    std::map<int, heap::NodeHandle<int>> handles_;
    int nextHandleId_ = 1;
    bfs::Graph<int> graph_{false};
};

}

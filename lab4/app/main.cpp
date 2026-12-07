#include <iostream>

#include "ConsoleMenu.h"

int main()
{
    graph::Graph<int> graph;
    app::ConsoleMenu menu(std::cin, std::cout, graph);
    menu.run();
    return 0;
}

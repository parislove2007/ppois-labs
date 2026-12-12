#include <iostream>

#include "ConsoleMenu.h"

int main()
{
    cli::ConsoleMenu menu(std::cin, std::cout);
    menu.run();
    return 0;
}

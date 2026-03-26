#include <iostream>
#include "SingleLinkedList.h"
#include "LinkedList.h"

int main()
{
    std::cout << "Hello World!\n";
    SingleLinkedList<std::string> list;
    list.PrintToConsole();
    list.Append("5");
    list.PrintToConsole();
    list.Append("5");
    list.PrintToConsole();
    list.Append("5");
    list.PrintToConsole();
    list.Append("5");
    list.PrintToConsole();
    list.Clear();
    list.PrintToConsole();

    LinkedList<int> doblist;
    doblist.PrintToConsole();
    doblist.Append(12);
    doblist.PrintToConsole();
    doblist.Append(84);
    doblist.PrintToConsole();
    doblist.Append(1);
    doblist.Clear();
    doblist.PrintToConsole();

    std::cout << (list.IsContain("5") ? "True" : "False") << std::endl;
}



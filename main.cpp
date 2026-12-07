#include "include/String.h"
#include <iostream>
// g++ -std=c++17 -Wall -Wextra main.cpp src/String.cpp -o main.exe
int main()
{
    String a("Programming");

    String b = a.substring(3, 4);
    std::cout << b << std::endl;
    return 0;
}

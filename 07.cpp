#include "header.h"
#include <iostream>

int main()
{
    int a = 5;
    int b = 10;
    std::cout << "Sum: " << sum(a, b) << std::endl;
    return 0;
}

// g++ 7.cpp header.cpp -o 7
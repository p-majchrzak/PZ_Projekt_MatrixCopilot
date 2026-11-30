#include "matrix.h"

#include <exception>
#include <iostream>

int main()
{
    try {
        matrix created(2);
        std::cout << "Matrix construction succeeded.\n";
    } catch (const std::exception& error) {
        std::cerr << "Matrix construction failed: " << error.what() << '\n';
        return 1;
    }
}

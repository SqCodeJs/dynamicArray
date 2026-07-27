#include "DynamicArray.h"
#include <iostream>
int podwoj(const int& x) { return x * 2; }
int main()
{
    DynamicArray numbers;
    numbers.push_back(10);
    numbers.push_back(30);
    numbers.insert(1, 20);
    numbers.push_front(5);
    DynamicArray test = numbers.map(podwoj);

    std::cout << "DynamicArray contents: ";

    for (int i = 0; i < numbers.size(); i++)
    {
        std::cout << numbers[i] << ' ';
    }
    std::cout << '\n';
    std::cout << "DynamicArray maped contents: ";
    for (int i = 0; i < test.size(); i++)
    {
        std::cout << test[i] << ' ';
    }

    std::cout << '\n';
    return 0;
}

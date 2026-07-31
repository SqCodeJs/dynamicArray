#include "DynamicArray.h"
#include "DynamicArrayTest.h"
#include <initializer_list>
#include <iostream>
#include <string>

DynamicArrayTest::DynamicArrayTest(const DynamicArray& array) : array_(array) {}

void DynamicArrayTest::compare_arrays(std::initializer_list<int> example_array, const std::string& test_name)
{
    std::cout << "---------------" << "\n";
    std::cout << "Start test: " << test_name << "\n";

    if (!compare_arrays_sizes(example_array.size()))
    {
        std::cout << "Test fail, compared arrays are not the same size!" << "\n";
        return;
    }

    bool isPassed = true;

    for (size_t i = 0; i < example_array.size(); ++i)
    {
        int value = *(example_array.begin() + i);
        int expected_value = array_[i];

        if (value == expected_value)
        {
            display_compare_item_test_message(true, value, expected_value);
        }
        else
        {
            isPassed = false;
            display_compare_item_test_message(false, value, expected_value);
        }
    }

    std::cout << test_name << ": " << (isPassed ? "passed" : "fail") << "\n";
    std::cout << "---------------" << "\n";
    std::cout << "\n";
}

void DynamicArrayTest::display_compare_item_test_message(bool isEqual, int array_value, int expected_value)
{
    constexpr const char* GREEN = "\033[32m";
    constexpr const char* RED = "\033[31m";
    constexpr const char* RESET = "\033[0m";

    std::cout << (isEqual ? GREEN : RED) << (isEqual ? "  ✓ " : "  ✗ ") << array_value << (isEqual ? "  == " : "  != ")
              << expected_value << RESET << '\n';
}

bool DynamicArrayTest::compare_arrays_sizes(int example_array_size) { return array_.size() == example_array_size; }

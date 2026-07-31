#pragma once

#include "DynamicArray.h"
#include <initializer_list>
#include <string>

class DynamicArrayTest
{
public:
    explicit DynamicArrayTest(const DynamicArray& array);

    void compare_arrays(std::initializer_list<int> example_array, const std::string& test_name);

private:
    void display_compare_item_test_message(bool isEqual, int array_value, int expected_value);
    bool compare_arrays_sizes(int example_array_size);

    const DynamicArray& array_;
    static constexpr const char* GREEN = "\033[32m";
    static constexpr const char* RED = "\033[31m";
    static constexpr const char* RESET = "\033[0m";
};

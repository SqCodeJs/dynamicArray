#pragma once

#include "DynamicArray.h"
#include <initializer_list>

namespace test_utils
{
    void fill_array(DynamicArray& tested_array, std::initializer_list<int> example_array);
    int double_element(int x);
}

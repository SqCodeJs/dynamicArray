#include "test_utils.h"

namespace test_utils
{
    void fill_array(DynamicArray& tested_array, std::initializer_list<int> example_array)
    {
        for (int value : example_array)
        {
            tested_array.push_back(value);
        }
    }

    int double_element(int x) { return x * 2; }
}

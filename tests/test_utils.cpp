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

    int sum_fn(int acc, int x) { return acc + x; };
}

#include "DynamicArray.h"
#include "DynamicArrayTest.h"
#include "test_utils.h"
#include <initializer_list>
#include <iostream>
#include <string>

int main()
{
    DynamicArray test_array;
    std::string test_name = "Fill array by push back";

    test_utils::fill_array(test_array, {4, 5, 34, 2, 96, 0});
    DynamicArrayTest check_array(test_array);
    check_array.compare_arrays({4, 5, 34, 2, 96, 0}, test_name);

    test_name = "Push front";
    test_array.push_front(2);
    check_array.compare_arrays({4, 5, 34, 2, 96, 0}, test_name);
    check_array.compare_arrays({2, 4, 5, 34, 2, 96, 0}, test_name);

    test_name = "Insert";
    test_array.insert(2, 10);
    check_array.compare_arrays({2, 4, 10, 5, 34, 2, 96, 0}, test_name);

    DynamicArray test_mapped = test_array.map(test_utils::double_element);
    DynamicArrayTest check_array_mapped(test_mapped);

    test_name = "Map (double_element)";
    check_array_mapped.compare_arrays({4, 8, 20, 10, 68, 4, 192, 0}, test_name);

    test_name = "Pop back";
    test_mapped.pop_back();
    check_array_mapped.compare_arrays({4, 8, 20, 10, 68, 4, 192}, test_name);

    return 0;
}

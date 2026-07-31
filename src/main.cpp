#include "DynamicArray.h"
#include "test_utils.h"
#include <initializer_list>
#include <iostream>
#include <string>

class DynamicArrayTest
{
public:
    explicit DynamicArrayTest(const DynamicArray& array) : array_(array) {}

    void compare_arrays(std::initializer_list<int> example_array, const std::string& test_name)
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

private:
    void display_compare_item_test_message(bool isEqual, int array_value, int expected_value)
    {
        constexpr const char* GREEN = "\033[32m";
        constexpr const char* RED = "\033[31m";
        constexpr const char* RESET = "\033[0m";

        std::cout << (isEqual ? GREEN : RED) << (isEqual ? "  ✓ " : "  ✗ ") << array_value
                  << (isEqual ? "  == " : "  != ") << expected_value << RESET << '\n';
    }

    bool compare_arrays_sizes(int example_array_size) { return array_.size() == example_array_size; }

    const DynamicArray& array_;
};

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

    return 0;
}

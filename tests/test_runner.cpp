#include "test_runner.h"

#include "DynamicArray.h"
#include "DynamicArrayTest.h"
#include "test_utils.h"

#include <initializer_list>
#include <string>
#include <utility>

namespace tests
{
    void run_all()
    {
        std::string test_name;

        DynamicArray test_array;
        test_name = "Push back: appends elements in insertion order";
        test_utils::fill_array(test_array, {4, 5, 34, 2, 96, 0});
        DynamicArrayTest check_array(test_array);
        check_array.compare_arrays({4, 5, 34, 2, 96, 0}, test_name);

        test_name = "Meta-test: framework detects size mismatch (this should FAIL)";
        test_array.push_front(2);
        check_array.compare_arrays({4, 5, 34, 2, 96, 0}, test_name);

        test_name = "Push front: prepends element and preserves existing order";
        check_array.compare_arrays({2, 4, 5, 34, 2, 96, 0}, test_name);

        test_name = "Insert: shifts middle elements and keeps order";
        test_array.insert(2, 10);
        check_array.compare_arrays({2, 4, 10, 5, 34, 2, 96, 0}, test_name);

        DynamicArray test_mapped = test_array.map(test_utils::double_element);
        DynamicArrayTest check_array_mapped(test_mapped);

        test_name = "Map: applies double_element to every value";
        check_array_mapped.compare_arrays({4, 8, 20, 10, 68, 4, 192, 0}, test_name);

        test_name = "Pop back: removes the last element";
        test_mapped.pop_back();
        check_array_mapped.compare_arrays({4, 8, 20, 10, 68, 4, 192}, test_name);

        // --- map with lambdas ---
        DynamicArray tripled = test_array.map([](int x) { return x * 3; });
        DynamicArrayTest check_tripled(tripled);
        test_name = "Map: applies a no-capture lambda to every value";
        check_tripled.compare_arrays({6, 12, 30, 15, 102, 6, 288, 0}, test_name);

        int factor = 10;
        DynamicArray scaled = test_array.map([factor](int x) { return x * factor; });
        DynamicArrayTest check_scaled(scaled);
        test_name = "Map: applies a capturing lambda to every value";
        check_scaled.compare_arrays({20, 40, 100, 50, 340, 20, 960, 0}, test_name);

        // --- copy constructor: creates an independent deep copy ---
        DynamicArray copy_source;
        test_utils::fill_array(copy_source, {10, 20});
        DynamicArray copied = copy_source;

        copy_source[0] = 99;
        copied[1] = 77;

        DynamicArrayTest check_copy_source(copy_source);
        test_name = "Copy constructor: source stays independent after copy";
        check_copy_source.compare_arrays({99, 20}, test_name);

        DynamicArrayTest check_copied(copied);
        test_name = "Copy constructor: copy is independent from source";
        check_copied.compare_arrays({10, 77}, test_name);

        // --- move constructor: transfers ownership, leaves source empty ---
        DynamicArray move_source;
        test_utils::fill_array(move_source, {10, 20, 30});
        DynamicArray moved_to = std::move(move_source);

        DynamicArrayTest check_moved_to(moved_to);
        test_name = "Move constructor: destination receives the values";
        check_moved_to.compare_arrays({10, 20, 30}, test_name);

        DynamicArrayTest check_move_source(move_source);
        test_name = "Move constructor: source is empty after move";
        check_move_source.compare_arrays({}, test_name);

        // --- pop_front ---
        DynamicArray pop_front_array;
        test_utils::fill_array(pop_front_array, {10, 20, 30});
        pop_front_array.pop_front();

        DynamicArrayTest check_pop_front(pop_front_array);
        test_name = "Pop front: removes the first element and shifts remaining values";
        check_pop_front.compare_arrays({20, 30}, test_name);

        DynamicArray empty_for_pop_front;
        empty_for_pop_front.pop_front();

        DynamicArrayTest check_empty_pop_front(empty_for_pop_front);
        test_name = "Pop front: on an empty array leaves it unchanged";
        check_empty_pop_front.compare_arrays({}, test_name);

        // --- insert edge cases ---
        DynamicArray insert_begin_array;
        test_utils::fill_array(insert_begin_array, {20, 30});
        insert_begin_array.insert(0, 10);

        DynamicArrayTest check_insert_begin(insert_begin_array);
        test_name = "Insert: at the beginning shifts existing elements right";
        check_insert_begin.compare_arrays({10, 20, 30}, test_name);

        DynamicArray insert_end_array;
        test_utils::fill_array(insert_end_array, {10, 20});
        insert_end_array.insert(insert_end_array.size(), 30);

        DynamicArrayTest check_insert_end(insert_end_array);
        test_name = "Insert: at the end behaves like append";
        check_insert_end.compare_arrays({10, 20, 30}, test_name);

        DynamicArray insert_invalid_array;
        test_utils::fill_array(insert_invalid_array, {10, 20});
        insert_invalid_array.insert(-1, 5);
        insert_invalid_array.insert(99, 5);

        DynamicArrayTest check_insert_invalid(insert_invalid_array);
        test_name = "Insert: with an invalid index leaves the array unchanged";
        check_insert_invalid.compare_arrays({10, 20}, test_name);

        // --- const operator[] reads through a const view ---
        DynamicArray const_view_array;
        test_utils::fill_array(const_view_array, {10, 20, 30});
        const DynamicArray& const_view = const_view_array;

        DynamicArrayTest check_const_view(const_view);
        test_name = "Const operator[]: reads values through a const view";
        check_const_view.compare_arrays({10, 20, 30}, test_name);

        // --- copy assignment ---
        DynamicArray copy_assign_source;
        test_utils::fill_array(copy_assign_source, {4, 9});

        DynamicArray copy_assign_target;
        test_utils::fill_array(copy_assign_target, {1, 2});
        copy_assign_target = copy_assign_source;
        copy_assign_source[0] = 100;

        DynamicArrayTest check_copy_assign_target(copy_assign_target);
        test_name = "Copy assignment: replaces existing contents with a deep copy";
        check_copy_assign_target.compare_arrays({4, 9}, test_name);

        DynamicArray self_assign_array;
        test_utils::fill_array(self_assign_array, {4, 9});
        self_assign_array = self_assign_array;

        DynamicArrayTest check_self_assign(self_assign_array);
        test_name = "Copy assignment: handles self-assignment without modifying data";
        check_self_assign.compare_arrays({4, 9}, test_name);

        DynamicArray empty_copy_source;
        DynamicArray copy_assign_target_2;
        test_utils::fill_array(copy_assign_target_2, {1, 2});
        copy_assign_target_2 = empty_copy_source;

        DynamicArrayTest check_copy_assign_cleared(copy_assign_target_2);
        test_name = "Copy assignment: from an empty source clears the target";
        check_copy_assign_cleared.compare_arrays({}, test_name);

        // --- move assignment ---
        DynamicArray move_assign_source;
        test_utils::fill_array(move_assign_source, {4, 9});

        DynamicArray move_assign_target;
        test_utils::fill_array(move_assign_target, {1, 2, 3});
        move_assign_target = std::move(move_assign_source);

        DynamicArrayTest check_move_assign_target(move_assign_target);
        test_name = "Move assignment: transfers ownership to the target";
        check_move_assign_target.compare_arrays({4, 9}, test_name);

        DynamicArrayTest check_move_assign_source(move_assign_source);
        test_name = "Move assignment: leaves the source empty";
        check_move_assign_source.compare_arrays({}, test_name);

        DynamicArray self_move_array;
        test_utils::fill_array(self_move_array, {5, 6});
        DynamicArray& self_move_alias = self_move_array;
        self_move_array = std::move(self_move_alias);

        DynamicArrayTest check_self_move(self_move_array);
        test_name = "Move assignment: handles self-move without data loss";
        check_self_move.compare_arrays({5, 6}, test_name);

        DynamicArray reused_source;
        test_utils::fill_array(reused_source, {10});
        DynamicArray reused_moved = std::move(reused_source);
        reused_source.push_back(77);

        DynamicArrayTest check_reused_source(reused_source);
        test_name = "Move constructor: moved-from array can be reused afterward";
        check_reused_source.compare_arrays({77}, test_name);

        DynamicArray empty_move_source;
        DynamicArray empty_moved = std::move(empty_move_source);

        DynamicArrayTest check_empty_moved(empty_moved);
        test_name = "Move constructor: moving an empty array leaves the destination empty";
        check_empty_moved.compare_arrays({}, test_name);

        DynamicArrayTest check_empty_move_source(empty_move_source);
        test_name = "Move constructor: moving an empty array leaves the source empty";
        check_empty_move_source.compare_arrays({}, test_name);
    }
}

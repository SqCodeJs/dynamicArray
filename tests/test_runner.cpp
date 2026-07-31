#include "test_runner.h"

#include "DynamicArray.h"
#include "DynamicArrayTest.h"
#include "test_utils.h"

#include <initializer_list>
#include <iostream>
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

        // --- filter with lambdas ---
        DynamicArray filter_source;
        test_utils::fill_array(filter_source, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

        // pass: keep values greater than 5
        DynamicArray greater_than_five = filter_source.filter([](int x) { return x > 5; });
        DynamicArrayTest check_greater_than_five(greater_than_five);
        test_name = "Filter: keeps values matching a no-capture predicate";
        check_greater_than_five.compare_arrays({6, 7, 8, 9, 10}, test_name);

        // pass: predicate with capture
        int threshold = 3;
        DynamicArray above_threshold = filter_source.filter([threshold](int x) { return x > threshold; });
        DynamicArrayTest check_above_threshold(above_threshold);
        test_name = "Filter: keeps values matching a capturing predicate";
        check_above_threshold.compare_arrays({4, 5, 6, 7, 8, 9, 10}, test_name);

        // edge: all elements match
        DynamicArray all_pass = filter_source.filter([](int x) { return x > 0; });
        DynamicArrayTest check_all_pass(all_pass);
        test_name = "Filter: keeps every element when predicate always matches";
        check_all_pass.compare_arrays({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, test_name);

        // edge: no elements match
        DynamicArray none_pass = filter_source.filter([](int x) { return x > 100; });
        DynamicArrayTest check_none_pass(none_pass);
        test_name = "Filter: returns empty array when predicate matches nothing";
        check_none_pass.compare_arrays({}, test_name);

        // edge: filter on empty array
        DynamicArray empty_source;
        DynamicArray empty_filtered = empty_source.filter([](int x) { return x > 0; });
        DynamicArrayTest check_empty_filtered(empty_filtered);
        test_name = "Filter: on empty array returns empty array";
        check_empty_filtered.compare_arrays({}, test_name);

        // isolation: source is unchanged after filter (metoda jest const)
        DynamicArrayTest check_filter_source(filter_source);
        test_name = "Filter: leaves the source array unchanged";
        check_filter_source.compare_arrays({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, test_name);

        // filter → map chain: expressiveness check
        DynamicArray even_doubled =
            filter_source.filter([](int x) { return x % 2 == 0; }).map([](int x) { return x * 2; });
        DynamicArrayTest check_even_doubled(even_doubled);
        test_name = "Filter + map chain: composes two operations correctly";
        check_even_doubled.compare_arrays({4, 8, 12, 16, 20}, test_name);

        // === reduce ===

        DynamicArray reduce_source;
        test_utils::fill_array(reduce_source, {1, 2, 3, 4, 5});

        int sum = reduce_source.reduce(test_utils::sum_fn, 0);
        test_name = "Reduce: sums elements with a free function";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (sum == 15 ? "  ✓ " : "  ✗ ") << sum << " == 15\n";
        std::cout << test_name << ": " << (sum == 15 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // product with a no-capture lambda
        int product = reduce_source.reduce([](int acc, int x) { return acc * x; }, 1);
        test_name = "Reduce: multiplies elements with a no-capture lambda";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (product == 120 ? "  ✓ " : "  ✗ ") << product << " == 120\n";
        std::cout << test_name << ": " << (product == 120 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // capturing lambda: scaled sum
        int scale = 10;
        int scaled_sum = reduce_source.reduce([scale](int acc, int x) { return acc + x * scale; }, 0);
        test_name = "Reduce: scales elements with a capturing lambda";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (scaled_sum == 150 ? "  ✓ " : "  ✗ ") << scaled_sum << " == 150\n";
        std::cout << test_name << ": " << (scaled_sum == 150 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // T != int: concatenation to a string
        std::string joined =
            reduce_source.reduce([](std::string acc, int x) { return acc + std::to_string(x); }, std::string{});
        test_name = "Reduce: accumulates into std::string (T != int)";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (joined == "12345" ? "  ✓ " : "  ✗ ") << "\"" << joined << "\" == \"12345\"\n";
        std::cout << test_name << ": " << (joined == "12345" ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: empty array returns init
        DynamicArray empty_reduce;
        int result_from_empty = empty_reduce.reduce([](int acc, int x) { return acc + x; }, 42);
        test_name = "Reduce: on empty array returns init";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (result_from_empty == 42 ? "  ✓ " : "  ✗ ") << result_from_empty << " == 42\n";
        std::cout << test_name << ": " << (result_from_empty == 42 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // === forEach ===

        // pass: accumulate a sum through a side effect
        DynamicArray for_each_source;
        test_utils::fill_array(for_each_source, {1, 2, 3, 4, 5});

        int side_effect_sum = 0;
        for_each_source.forEach([&side_effect_sum](int x) { side_effect_sum += x; });
        test_name = "forEach: reaches every element (side-effect sum)";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (side_effect_sum == 15 ? "  ✓ " : "  ✗ ") << side_effect_sum << " == 15\n";
        std::cout << test_name << ": " << (side_effect_sum == 15 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // pass: count invocations
        int call_count = 0;
        for_each_source.forEach([&call_count](int) { call_count++; });
        test_name = "forEach: is invoked exactly size() times";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (call_count == 5 ? "  ✓ " : "  ✗ ") << call_count << " == 5\n";
        std::cout << test_name << ": " << (call_count == 5 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: empty array — no invocations
        DynamicArray empty_for_each;
        int empty_calls = 0;
        empty_for_each.forEach([&empty_calls](int) { empty_calls++; });
        test_name = "forEach: on empty array does not invoke the callback";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (empty_calls == 0 ? "  ✓ " : "  ✗ ") << empty_calls << " == 0\n";
        std::cout << test_name << ": " << (empty_calls == 0 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // isolation: source is unchanged after forEach
        DynamicArrayTest check_for_each_source(for_each_source);
        test_name = "forEach: leaves the source array unchanged";
        check_for_each_source.compare_arrays({1, 2, 3, 4, 5}, test_name);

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

        // === findIndex (predicate) ===

        DynamicArray find_source;
        test_utils::fill_array(find_source, {10, 20, 30, 40, 50});

        // pass: found via no-capture predicate
        int idx_gt_25 = find_source.findIndex([](int x) { return x > 25; });
        test_name = "findIndex: returns first index matching a no-capture predicate";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_gt_25 == 2 ? "  ✓ " : "  ✗ ") << idx_gt_25 << " == 2\n";
        std::cout << test_name << ": " << (idx_gt_25 == 2 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // pass: capturing predicate
        int target = 40;
        int idx_target = find_source.findIndex([target](int x) { return x == target; });
        test_name = "findIndex: returns first index matching a capturing predicate";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_target == 3 ? "  ✓ " : "  ✗ ") << idx_target << " == 3\n";
        std::cout << test_name << ": " << (idx_target == 3 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: no match -> -1
        int idx_none = find_source.findIndex([](int x) { return x > 999; });
        test_name = "findIndex: returns -1 when no element matches";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_none == -1 ? "  ✓ " : "  ✗ ") << idx_none << " == -1\n";
        std::cout << test_name << ": " << (idx_none == -1 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: empty array -> -1
        DynamicArray empty_find;
        int idx_empty = empty_find.findIndex([](int x) { return x == 0; });
        test_name = "findIndex: on empty array returns -1";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_empty == -1 ? "  ✓ " : "  ✗ ") << idx_empty << " == -1\n";
        std::cout << test_name << ": " << (idx_empty == -1 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: first element matches -> 0
        int idx_first = find_source.findIndex([](int x) { return x == 10; });
        test_name = "findIndex: returns 0 when the first element matches";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_first == 0 ? "  ✓ " : "  ✗ ") << idx_first << " == 0\n";
        std::cout << test_name << ": " << (idx_first == 0 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: last element matches -> size - 1
        int idx_last = find_source.findIndex([](int x) { return x == 50; });
        test_name = "findIndex: returns last index when only the last element matches";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_last == 4 ? "  ✓ " : "  ✗ ") << idx_last << " == 4\n";
        std::cout << test_name << ": " << (idx_last == 4 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // pass: findIndex stops at the FIRST match (not the last)
        DynamicArray duplicates;
        test_utils::fill_array(duplicates, {10, 20, 10, 20});
        int idx_first_dup = duplicates.findIndex([](int x) { return x == 20; });
        test_name = "findIndex: returns the FIRST match, not any later one";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_first_dup == 1 ? "  ✓ " : "  ✗ ") << idx_first_dup << " == 1\n";
        std::cout << test_name << ": " << (idx_first_dup == 1 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // const-callability: findIndex must be usable on a const view
        const DynamicArray& const_viewed_array = find_source;
        int idx_const = const_viewed_array.findIndex([](int x) { return x == 30; });
        test_name = "findIndex: callable through a const reference";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_const == 2 ? "  ✓ " : "  ✗ ") << idx_const << " == 2\n";
        std::cout << test_name << ": " << (idx_const == 2 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // === indexOf (value) ===

        int idx_of_30 = find_source.indexOf(30);
        test_name = "indexOf: returns index of an existing value";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_of_30 == 2 ? "  ✓ " : "  ✗ ") << idx_of_30 << " == 2\n";
        std::cout << test_name << ": " << (idx_of_30 == 2 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: missing value -> -1
        int idx_of_missing = find_source.indexOf(999);
        test_name = "indexOf: returns -1 for a missing value";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_of_missing == -1 ? "  ✓ " : "  ✗ ") << idx_of_missing << " == -1\n";
        std::cout << test_name << ": " << (idx_of_missing == -1 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: empty array -> -1
        int idx_of_empty = empty_find.indexOf(10);
        test_name = "indexOf: on empty array returns -1";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_of_empty == -1 ? "  ✓ " : "  ✗ ") << idx_of_empty << " == -1\n";
        std::cout << test_name << ": " << (idx_of_empty == -1 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";

        // edge: duplicates — indexOf returns the FIRST match
        int idx_of_dup = duplicates.indexOf(20);
        test_name = "indexOf: returns the FIRST match when duplicates exist";
        std::cout << "---------------\n";
        std::cout << "Start test: " << test_name << "\n";
        std::cout << (idx_of_dup == 1 ? "  ✓ " : "  ✗ ") << idx_of_dup << " == 1\n";
        std::cout << test_name << ": " << (idx_of_dup == 1 ? "passed" : "fail") << "\n";
        std::cout << "---------------\n\n";
    }
}

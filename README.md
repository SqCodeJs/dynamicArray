# DynamicArray

Custom dynamic array in C++ (simplified `std::vector<int>`), built as a learning
project — manual memory management, Rule of Five, functional API.

## Features

- Elements: `push_back`, `push_front`, `pop_back`, `pop_front`, `insert`, `operator[]` (read/write), `size`
- Rule of Five: destructor, copy ctor, copy assignment, move ctor, move assignment — with self-assignment and self-move safety
- Functional (template callbacks): `map`, `filter`, `reduce` (`T` accumulator), `forEach`
- Search: `findIndex(predicate)`, `indexOf(value)` — return `-1` if not found
- Chainable: `arr.filter(...).map(...)`

## Build

```bash
mkdir -p build && cd build && cmake .. && make
./main
valgrind --leak-check=full ./main
```

## Tests

In-tree framework (`DynamicArrayTest`) with colored output. Covers Rule of Five,
functional API with three callback flavors (function, no-capture lambda, capturing
lambda), edge cases, and `filter().map()` chaining.

## Roadmap

### Done
- [x] Full element API + Rule of Five
- [x] `map` / `filter` / `reduce` / `forEach` as templates
- [x] `findIndex` / `indexOf`
- [x] Split into `.h` / `.cpp`, shared realloc helper

### Next
- [ ] `DynamicArray<T>` — templatization

### Ideas for later
- Iteration: `begin()` / `end()` + iterators
- API: `erase`, `clear`, `contains`, `front`/`back`, `empty`, `operator==`
- Capacity: `reserve`, `shrink_to_fit`
- Algorithms: `sort`, `reverse`
- Errors: `at()` with `std::out_of_range`, exceptions instead of silent `return`
- Robustness: `-Werror`, generic test helper

# DynamicArray

A custom dynamic array implementation in C++ (a simplified `std::vector<int>`
equivalent), built as a learning project focused on manual memory management,
copy semantics, and the Rule of Five.

## Features

- Automatic resizing with capacity doubling (amortized O(1) `push_back`)
- `push_back`, `push_front`, `pop_front`, `set`, `getSize`, `operator[]`
- Copy constructor and copy assignment operator with:
  - self-assignment protection
  - strong exception guarantee (allocate first, free after)
  - full state reset when assigning an empty array

## Build and run

Using CMake (recommended — picks up new files in `src/` automatically):

```bash
cmake -S . -B build
cmake --build build
./build/main
```

Or directly with g++:

```bash
g++ -std=c++20 -Wall -Wextra -g -Iinclude src/*.cpp -o main
./main
```

## Memory leak check

```bash
valgrind --leak-check=full ./main
```

Expected result: all heap blocks freed, 0 errors.

## Testing approach

The `main` function exercises every code path, including edge cases:
self-assignment, copying from an empty array, and assigning an empty
array to a non-empty one. Note: a clean Valgrind report only proves the
exercised paths are leak-free — untested code paths can still hide bugs.

## Roadmap

- [ ] `map` / `filter` / `reduce`
- [ ] Consistent capacity strategy
- [ ] Header/tests file separation, test namespace
- [ ] Template version: `DynamicArray<T>`

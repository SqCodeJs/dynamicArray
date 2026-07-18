#include "DynamicArray.h"
#include <iostream>
#include <utility>

int main()
{
    // --- push_back ---
    std::cout << "push_back: ";
    DynamicArray numbers;
    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_back(30);

    for (int i = 0; i < numbers.size(); i++)
    {
        std::cout << numbers[i] << " ";
    }
    std::cout << "\n";

    // --- pop_front ---
    std::cout << "pop_front: ";
    numbers.pop_front();

    for (int i = 0; i < numbers.size(); i++)
    {
        std::cout << numbers[i] << " ";
    }
    std::cout << "\n";

    // --- push_front ---
    std::cout << "push_front: ";
    numbers.push_front(7);

    for (int i = 0; i < numbers.size(); i++)
    {
        std::cout << numbers[i] << " ";
    }
    std::cout << "\n";

    // --- copy assignment: full -> full ---
    std::cout << "copy assignment (full -> full): ";
    DynamicArray source;
    source.push_back(4);
    source.push_back(9);

    numbers = source;

    for (int i = 0; i < numbers.size(); i++)
    {
        std::cout << numbers[i] << " ";
    }
    std::cout << "\n";

    // --- copy assignment: self-assignment ---
    std::cout << "copy assignment (self-assignment): ";
    source = source;

    for (int i = 0; i < source.size(); i++)
    {
        std::cout << source[i] << " ";
    }
    std::cout << "\n";

    // --- copy constructor: from non-empty ---
    std::cout << "copy constructor (from non-empty): ";
    DynamicArray copied = numbers;

    for (int i = 0; i < copied.size(); i++)
    {
        std::cout << copied[i] << " ";
    }
    std::cout << "\n";

    // --- copy elision: no copy constructor call expected (C++17) ---
    std::cout << "copy elision (no copy ctor call expected): ";
    DynamicArray elided = DynamicArray();

    for (int i = 0; i < elided.size(); i++)
    {
        std::cout << elided[i] << " ";
    }
    std::cout << "\n";

    // --- copy constructor: from empty ---
    std::cout << "copy constructor (from empty): ";
    DynamicArray emptySource;
    DynamicArray copiedFromEmpty = emptySource;

    for (int i = 0; i < copiedFromEmpty.size(); i++)
    {
        std::cout << copiedFromEmpty[i] << " ";
    }
    std::cout << "\n";

    // --- copy assignment: full -> empty ---
    std::cout << "copy assignment (full -> empty): ";
    DynamicArray target;

    DynamicArray fullSource;
    fullSource.push_back(10);
    fullSource.push_front(5);
    fullSource.push_front(1);
    fullSource.pop_front(); // fullSource is now {5, 10}

    target = fullSource;

    for (int i = 0; i < target.size(); i++)
    {
        std::cout << target[i] << " ";
    }
    std::cout << "\n";

    // --- copy assignment: empty -> full (else branch, frees old data) ---
    DynamicArray emptyAssignSource;
    fullSource = emptyAssignSource;

    std::cout << "copy assignment (empty -> full), size = " << fullSource.size() << "\n";

    // ===== MOVE SEMANTICS TESTS =====

    // --- move constructor: steals from source ---
    std::cout << "move ctor (moved-to expected 10 20 30): ";
    DynamicArray moveSource;
    moveSource.push_back(10);
    moveSource.push_back(20);
    moveSource.push_back(30);

    DynamicArray movedTo = std::move(moveSource); // move ctor

    for (int i = 0; i < movedTo.size(); i++)
    {
        std::cout << movedTo[i] << " ";
    }
    std::cout << "\n";

    std::cout << "move ctor (moved-from expected size = 0): size = " << moveSource.size() << "\n";

    // --- move assignment: full -> full ---
    std::cout << "move assignment (moved-to expected 4 9): ";
    DynamicArray moveAssignSource;
    moveAssignSource.push_back(4);
    moveAssignSource.push_back(9);

    DynamicArray moveAssignTarget;
    moveAssignTarget.push_back(1);
    moveAssignTarget.push_back(2);
    moveAssignTarget.push_back(3); // te dane musza zostac zwolnione przy move (Valgrind to sprawdzi)

    moveAssignTarget = std::move(moveAssignSource); // move assignment

    for (int i = 0; i < moveAssignTarget.size(); i++)
    {
        std::cout << moveAssignTarget[i] << " ";
    }
    std::cout << "\n";

    std::cout << "move assignment (moved-from expected size = 0): size = " << moveAssignSource.size() << "\n";

    // --- move assignment: self-move (legal, must not corrupt) ---
    std::cout << "self-move (expected 5 6, size = 2): ";
    DynamicArray selfMove;
    selfMove.push_back(5);
    selfMove.push_back(6);

    selfMove = std::move(selfMove);

    for (int i = 0; i < selfMove.size(); i++)
    {
        std::cout << selfMove[i] << " ";
    }
    std::cout << "size = " << selfMove.size() << "\n";

    // --- move from empty: destructor of moved-from must stay safe ---
    std::cout << "move from empty (expected size = 0): ";
    DynamicArray emptyMoveSource;
    DynamicArray emptyMoved = std::move(emptyMoveSource);

    std::cout << "size = " << emptyMoved.size() << "\n";

    // --- moved-from object must be REUSABLE (valid empty state) ---
    std::cout << "reuse after move (expected 77): ";
    moveSource.push_back(77); // okradziony wczesniej — ma dzialac jak swiezy

    for (int i = 0; i < moveSource.size(); i++)
    {
        std::cout << moveSource[i] << " ";
    }
    std::cout << "\n";
    return 0;
}

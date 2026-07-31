#pragma once

class DynamicArray
{
private:
    int* data_;
    int size_;
    int capacity_;
    int* copyInto(const int* source, int count, int new_capacity, int destination_offset = 0) const;

public:
    DynamicArray();
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other);

    ~DynamicArray();

    void push_back(int value);
    void pop_back();
    void push_front(int value);
    void pop_front();
    void insert(int index, int value);
    DynamicArray map(int (*function)(int)) const;
    int size() const;

    int& operator[](int i);
    const int& operator[](int i) const;

    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other);
};

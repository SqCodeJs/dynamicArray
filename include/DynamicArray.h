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
    int size() const;

    int& operator[](int i);
    const int& operator[](int i) const;

    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other);

    template <typename Func>
    DynamicArray map(Func function) const
    {
        DynamicArray mappedArray;

        if (size_ == 0)
        {
            return mappedArray;
        }

        int* new_data = new int[size_];

        for (int i = 0; i < size_; i++)
        {
            new_data[i] = function(data_[i]);
        }

        mappedArray.capacity_ = size_;
        mappedArray.size_ = size_;
        mappedArray.data_ = new_data;

        return mappedArray;
    }
};

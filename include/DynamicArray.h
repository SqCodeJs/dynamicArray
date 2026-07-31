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
    int indexOf(int element) const;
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

    template <typename Func>
    void forEach(Func function) const
    {

        for (int i = 0; i < size_; i++)
        {
            function(data_[i]);
        }
    }

    template <typename Func>
    DynamicArray filter(Func function) const
    {
        DynamicArray filteredArray;

        if (size_ == 0)
        {
            return filteredArray;
        }

        int* new_data = new int[size_];
        int count = 0;

        for (int i = 0; i < size_; i++)
        {
            if (function(data_[i]))
            {
                new_data[count] = data_[i];
                count++;
            }
        }

        filteredArray.data_ = new_data;
        filteredArray.size_ = count;
        filteredArray.capacity_ = size_;

        return filteredArray;
    }

    template <typename Func>
    int findIndex(Func function) const
    {
        for (int i = 0; i < size_; i++)
        {
            if (function(data_[i]))
            {
                return i;
            }
        }

        return -1;
    }

    template <typename F, typename T>
    T reduce(F function, T init) const
    {
        T accumulator = init;

        for (int i = 0; i < size_; i++)
        {
            accumulator = function(accumulator, data_[i]);
        }

        return accumulator;
    }
};

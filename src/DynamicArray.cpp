#include "DynamicArray.h"

DynamicArray::DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

DynamicArray::DynamicArray(const DynamicArray& other) : data_(nullptr), size_(other.size_), capacity_(other.size_)
{
    if (size_ == 0)
    {
        return;
    }

    int* new_data = new int[capacity_];

    for (int i = 0; i < size_; i++)
    {
        new_data[i] = other[i];
    }

    data_ = new_data;
}

DynamicArray::DynamicArray(DynamicArray&& other) : data_(other.data_), size_(other.size_), capacity_(other.size_)
{
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

DynamicArray::~DynamicArray() { delete[] data_; }

void DynamicArray::push_back(int value)
{
    if (size_ == capacity_)
    {
        capacity_ = (capacity_ == 0) ? 1 : capacity_ * 2;
        int* new_data = new int[capacity_];

        for (int i = 0; i < size_; i++)
        {
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
    }

    data_[size_] = value;
    size_++;
}

void DynamicArray::pop_back()
{
    if (size_ == 0)
    {
        return;
    }

    size_--;
}

void DynamicArray::push_front(int value)
{
    if (size_ == capacity_)
    {
        capacity_ = (capacity_ == 0) ? 1 : capacity_ * 2;

        int* new_data = new int[capacity_];
        new_data[0] = value;

        for (int i = 0; i < size_; i++)
        {
            new_data[i + 1] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
    }
    else
    {
        for (int i = size_; i > 0; i--)
        {
            data_[i] = data_[i - 1];
        }

        data_[0] = value;
    }

    size_++;
}

void DynamicArray::pop_front()
{
    if (size_ == 0)
    {
        return;
    }

    size_--;

    for (int i = 0; i < size_; i++)
    {
        data_[i] = data_[i + 1];
    }
}

void DynamicArray::insert(int index, int value)
{
    if (index < 0 || index > size_)
    {
        return;
    }

    if (size_ == capacity_)
    {
        int new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
        int* new_data = new int[new_capacity];
        int new_size = size_ + 1;

        for (int i = 0; i < new_size; i++)
        {
            if (index == i)
            {
                new_data[i] = value;
            }
            else if (index > i)
            {
                new_data[i] = data_[i];
            }
            else
            {
                new_data[i] = data_[i - 1];
            }
        }

        delete[] data_;

        data_ = new_data;
        capacity_ = new_capacity;
    }
    else
    {
        for (int i = size_; i > index; i--)
        {
            data_[i] = data_[i - 1];
        }

        data_[index] = value;
    }

    size_++;
}

DynamicArray DynamicArray::map(int (*function)(int)) const
{
    DynamicArray mappedArray;

    if (function == nullptr || size_ == 0)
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

int DynamicArray::size() const { return size_; }

int& DynamicArray::operator[](int i) { return data_[i]; }
const int& DynamicArray::operator[](int i) const { return data_[i]; }

DynamicArray& DynamicArray::operator=(const DynamicArray& other)
{
    if (this == &other)
    {
        return *this;
    }

    if (other.size_ > 0)
    {
        int* new_data = new int[other.capacity_];

        for (int i = 0; i < other.size_; i++)
        {
            new_data[i] = other[i];
        }

        delete[] data_;

        size_ = other.size_;
        capacity_ = other.capacity_;
        data_ = new_data;
    }
    else
    {
        delete[] data_;

        data_ = nullptr;
        capacity_ = 0;
        size_ = 0;
    }

    return *this;
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other)
{
    if (this == &other)
    {
        return *this;
    }

    delete[] data_;

    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return *this;
}

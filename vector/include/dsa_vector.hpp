#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace dsa {

// Dynamic array that owns its elements in one contiguous block.
// Invariants: size_ <= capacity_, and capacity_ is the allocated length of data_.
template <typename T>
class Vector {
public:
    Vector();                                   // O(1)
    ~Vector();                                  // O(n)

    Vector(const Vector& other);                // O(n)
    Vector& operator=(const Vector& other);     // O(n)

    Vector(Vector&& other) noexcept;            // O(1)
    Vector& operator=(Vector&& other) noexcept; // O(n): releases the old elements

    // Capacity
    std::size_t size() const;                   // O(1)
    std::size_t capacity() const;               // O(1)
    bool empty() const;                         // O(1)
    void reserve(std::size_t new_capacity);     // O(n), keeps the elements, may increase capacity

    // Element access
    T& operator[](std::size_t index);           // O(1), no bounds check
    const T& operator[](std::size_t index) const;
    T& at(std::size_t index);                   // O(1), throws std::out_of_range
    const T& at(std::size_t index) const;

    // Modifiers
    void push_back(const T& value);             // Amortized O(1)
    void push_back(T&& value);                  // O(1) if no reallocation, otherwise amortized O(1)
    void pop_back();                            // O(1), throws std::out_of_range if empty
    void clear();                               // O(1), keeps the capacity

private:
    void grow();                                // O(n), doubles the capacity

    T* data_;
    std::size_t size_;
    std::size_t capacity_;
};

// ----- Construction, copy, move -----

template <typename T>
Vector<T>::Vector() : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
Vector<T>::~Vector() {
    delete[] data_;
}

template <typename T>
Vector<T>::Vector(const Vector& other)
    : data_(new T[other.size_]), size_(other.size_), capacity_(other.size_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

template <typename T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
    if (this == &other) {
        return *this;
    }

    T* temp = new T[other.size_];
    for (std::size_t i = 0; i < other.size_; ++i) {
        temp[i] = other.data_[i];
    }

    delete[] data_;
    data_ = temp;
    size_ = other.size_;
    capacity_ = other.size_;
    return *this;
}

template <typename T>
Vector<T>::Vector(Vector&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template <typename T>
Vector<T>& Vector<T>::operator=(Vector&& other) noexcept {
    if (this == &other) {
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

// ----- Capacity -----

template <typename T>
std::size_t Vector<T>::size() const {
    return size_;
}

template <typename T>
std::size_t Vector<T>::capacity() const {
    return capacity_;
}

template <typename T>
bool Vector<T>::empty() const {
    return size_ == 0;
}

template <typename T>
void Vector<T>::reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    T* temp = new T[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        temp[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = temp;
    capacity_ = new_capacity;
}

// ----- Element access -----

template <typename T>
T& Vector<T>::operator[](std::size_t index) {
    return data_[index];
}

template <typename T>
const T& Vector<T>::operator[](std::size_t index) const {
    return data_[index];
}

template <typename T>
T& Vector<T>::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Vector::at: index out of range");
    }
    return data_[index];
}

template <typename T>
const T& Vector<T>::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Vector::at: index out of range");
    }
    return data_[index];
}

// ----- Modifiers -----

template <typename T>
void Vector<T>::push_back(const T& value) {
    if (size_ == capacity_) {
        T copy = value;                    // save it while the old array is alive
        grow();
        data_[size_++] = std::move(copy);
        return;
    }
    data_[size_++] = value;
}

template <typename T>
void Vector<T>::push_back(T&& value) {
    if (size_ == capacity_) {
        T tmp = std::move(value);                    // save it while the old array is alive
        grow();
        data_[size_++] = std::move(tmp);
        return;
    }
    data_[size_++] = std::move(value);
}

template <typename T>
void Vector<T>::pop_back() {
    if (empty()) {
        throw std::out_of_range("Vector::pop_back: vector is empty");
    }
    --size_;
}

template <typename T>
void Vector<T>::clear() {
    size_ = 0;
}

template <typename T>
void Vector<T>::grow() {
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
}

}  // namespace dsa

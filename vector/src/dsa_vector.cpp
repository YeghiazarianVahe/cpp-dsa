#include "dsa_vector.hpp"
#include <stdexcept>

    namespace dsa {

    Vector::Vector() : data_(nullptr), size_(0), capacity_(0) {}

    Vector::~Vector() {
        delete[] data_;
    }

    Vector::Vector(const Vector& other) :
        data_(new int[other.size_]), size_(other.size_), capacity_(other.size_){
            for (std::size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
    }

    Vector& Vector::operator=(const Vector& other) {
        if (this == &other) {
            return *this;
        }
        int* temp = new int[other.size_];
        for (std::size_t i = 0; i < other.size_; ++i) {
            temp[i] = other.data_[i];
        }
        delete[] data_;
        data_ = temp;
        size_ = other.size_;
        capacity_ = other.size_;
        return *this;
    }

    Vector::Vector(Vector&& other) noexcept :
        data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Vector& Vector::operator=(Vector&& other) noexcept {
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

    std::size_t Vector::size() const {
        return size_;
    }

    std::size_t Vector::capacity() const {
        return capacity_;
    }

    bool Vector::empty() const {
        return size_ == 0;
    }

    void Vector::push_back(int value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_++] = value;
    }

    int& Vector::operator[](std::size_t index) {
        return data_[index];
    }

    const int& Vector::operator[](std::size_t index) const {
        return data_[index];
    }

    int& Vector::at(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range.");
        }
        return data_[index];
    }

    const int& Vector::at(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range.");
        }
        return data_[index];
    }

    void Vector::clear() {
        size_ = 0;
    }

    void Vector::pop_back() {
        if (empty()) {
            throw std::out_of_range("Vector is empty.");
        }
        --size_;
    }

    void Vector::grow() {
        std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
        int* temp = new int[new_capacity];
        for(std::size_t i = 0; i < size_; ++i) {
            temp[i] = data_[i];
        }
        delete[] data_;
        data_ = temp;
        capacity_ = new_capacity;
    }

} // namespace dsa

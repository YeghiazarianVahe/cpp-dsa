#pragma once
#include <cstddef>

namespace dsa {

    class Vector {
        public:
            Vector();
            ~Vector();
            Vector(const Vector& other);
            Vector& operator=(const Vector& other);
            Vector(Vector&& other) noexcept;
            Vector& operator=(Vector&& other) noexcept;

            std::size_t size() const;
            std::size_t capacity() const;
            bool empty() const;

            void push_back(int value);
            int& operator[](std::size_t index);
            const int& operator[](std::size_t index) const;

            int& at(std::size_t index);
            const int& at(std::size_t index) const;

            void clear();
            void pop_back();

        private:
            int* data_;
            std::size_t size_;
            std::size_t capacity_;

            void grow();
    };

} // namespace dsa

#include <iostream>
#include <memory>
#include <cmath>
#include <stdexcept>
#include <concepts>
#include "point.h"
#include "trapezia.h"
#include "rectangle.h"
#include "rhomble.h"

template <class T>
class Array {
    std::unique_ptr<std::shared_ptr<Figure<T>>[]> items;
    size_t length = 0;
    size_t capacity = 0;

    void expand(size_t new_capacity) {
        if (new_capacity <= capacity) return;
        auto new_items = std::make_unique<std::shared_ptr<Figure<T>>[]>(new_capacity);
        for (size_t i = 0; i < length; ++i)
            new_items[i] = std::move(items[i]);
        items = std::move(new_items);
        capacity = new_capacity;
    }

public:
    Array() = default;

    ~Array() = default;

    Array(Array&& other) noexcept
        : items(std::move(other.items)), length(other.length), capacity(other.capacity) {
        other.length = 0;
        other.capacity = 0;
    }

    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            items = std::move(other.items);
            length = other.length;
            capacity = other.capacity;
            other.length = 0;
            other.capacity = 0;
        }
        return *this;
    }

    
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void push_back(std::shared_ptr<Figure<T>> s) {
        if (length == capacity) expand(capacity == 0 ? 1 : capacity * 2);
        items[length++] = std::move(s);
    }

    void remove(size_t idx) {
        if (idx >= length) throw std::out_of_range("Index out of range");
        for (size_t i = idx; i < length - 1; ++i)
            items[i] = std::move(items[i + 1]);
        items[--length].reset();
    }

    double total_area() const {
        double sum = 0.0;
        for (size_t i = 0; i < length; ++i)
            sum += items[i]->area_calculate();
        return sum;
    }

    void array_print() const {
        for (size_t i = 0;i<length;i++){
            items[i] -> print();
            std::cout << "-=-=-==--==-=-=-=-=-=-=-=-=-=-=-=-=-"<<std::endl;
        }
        return;
    }

    std::shared_ptr<Figure<T>>& operator[](size_t idx) {
        if (idx >= length) throw std::out_of_range("Index out of range");
        return items[idx];
    }

    size_t size() const { return length; }
};

//g++ array.cpp -o l -std=c++20   - запуск с версией 20
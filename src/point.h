#pragma once
#include <iostream>
#include <memory>
#include <cmath>
#include <stdexcept>
#include <concepts>
template <typename T>
concept sum_types = std::convertible_to<T, double>;


template <sum_types T>
class Point{
public: 
    T x;
    T y;
    Point():x(0),y(0){}
    Point(T coord_x, T coord_y):x(coord_x),y(coord_y){}
};

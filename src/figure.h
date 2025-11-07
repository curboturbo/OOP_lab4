#pragma once
#include "point.h"


template <typename T>
concept Scalar = std::is_scalar_v<T>;
template <Scalar T>
class Figure {
public:
    Figure() = default;
    virtual ~Figure() noexcept = default;

    virtual double area_calculate() const = 0;
    virtual Point<T> center() const = 0;
    virtual void print() const = 0;
};
#pragma once
#include "point.h"
#include "figure.h"
#include <iostream>
#include <memory>
#include <cmath>
#include <stdexcept>
#include <concepts>
template <Scalar T>
class Trapezia: public Figure<T>{

private:

    std::unique_ptr<Point<T>> a;
    std::unique_ptr<Point<T>> b;
    std::unique_ptr<Point<T>> c;
    std::unique_ptr<Point<T>> d;
public:

    Trapezia(Point<T> a1, Point<T> b1, Point<T> c1, Point<T> d1)
        : a(std::make_unique<Point<T>>(a1)),
          b(std::make_unique<Point<T>>(b1)),
          c(std::make_unique<Point<T>>(c1)),
          d(std::make_unique<Point<T>>(d1)) {}

    
    Trapezia(const Trapezia& other)
    : a(std::make_unique<Point<T>>(*other.a)),
      b(std::make_unique<Point<T>>(*other.b)),
      c(std::make_unique<Point<T>>(*other.c)),
      d(std::make_unique<Point<T>>(*other.d)) {}


    Trapezia& operator=(Trapezia&& other) noexcept {
    if (this == &other) return *this;
    a = std::move(other.a);
    b = std::move(other.b);
    c = std::move(other.c);
    d = std::move(other.d);
    return *this;
    }


      
    

    bool operator==(const Trapezia<T>& other) const {
    const double epsilon = 1e-9;
    return std::abs(a->x - other.a->x) < epsilon &&
           std::abs(b->x - other.b->x) < epsilon &&
           std::abs(c->x - other.c->x) < epsilon &&
           std::abs(d->x - other.d->x) < epsilon &&
           std::abs(a->y - other.a->y) < epsilon &&
           std::abs(b->y - other.b->y) < epsilon &&
           std::abs(c->y - other.c->y) < epsilon &&
           std::abs(d->y - other.d->y) < epsilon;
    }


    double area_calculate() const override {
        //площадь по методу гаусса как в прошлой лабе
        double obhod = a->x * b->y + b->x*c->y + c->x*d->y + d->x*a->y;
        double replaced_obhod = a->y*b->x + b->y*c->x + c->y*d->x + d->y*a->x;
        double S = std::abs(obhod - replaced_obhod) / 2.0;
        return S;
    }


    Point<T> center() const override{
        return Point<T>((a->x+b->x+c->x+d->x)/4,(a->y+b->y+c->y+d->y)/4);
    }

    void print() const{
        std::cout<<"Тип фигуры: трапеция"<<std::endl;
        std::cout<<"Площадь "<<this->area_calculate()<<std::endl;
        std::cout << "Point 1("<< a->x <<" "<< a->y <<")"<<std::endl;
        std::cout <<"Point 2("<< b->x <<" "<< b->y<<")"<<std::endl;
        std::cout << "Poin3("<<c->x <<" "<< c->y<<")"<<std::endl;
        std::cout <<"Point 4("<< d->x <<" "<< d->y<<")"<<std::endl;
        Point<T> center_point = this->center();
        std::cout << "Центр фигуры (среднее взвешенное): ("
              << center_point.x << ", " << center_point.y << ")"
              << std::endl;
    }


    friend std::ostream& operator<<(std::ostream& os, const Trapezia& cette_figure) {
        os << "Trapezia coordinates (like a list of Point<T> elements): ["
           << "(" << cette_figure.a->x << ", " << cette_figure.a->y << "), "
           << "(" << cette_figure.b->x << ", " << cette_figure.b->y << "), "
           << "(" << cette_figure.c->x << ", " << cette_figure.c->y << "), "
           << "(" << cette_figure.d->x << ", " << cette_figure.d->y << ")]";
        return os;
    }


    operator double() {
        return area_calculate();
    }
};

template <typename T>
std::istream& operator>>(std::istream& is, Trapezia<T>& r) {
    T x1, y1, x2, y2, x3, y3, x4, y4;
    is >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
    r = Trapezia<T>({x1, y1}, {x2, y2}, {x3, y3}, {x4, y4});
    return is;
}
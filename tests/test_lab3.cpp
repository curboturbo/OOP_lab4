#include <gtest/gtest.h>

#include <gtest/gtest.h>
#include <memory>
#include <cmath>
#include "../src/rhomble.h"
#include "../src/rectangle.h"
#include "../src/trapezia.h"
#include "../src/main.cpp"

using T = double;


TEST(RhombleTest, AreaCalculation) {
    Rhomble<T> r({0,2},{2,0},{0,-2},{-2,0});
    double expected = (0.5) * ( std::sqrt(std::pow(0 - 0,2) + std::pow(2 - (-2),2)) * 
                               std::sqrt(std::pow(2 - (-2),2) + std::pow(0 - 0,2)) );
    EXPECT_DOUBLE_EQ(r.area_calculate(), expected);
}

TEST(RhombleTest, CenterCalculation) {
    Rhomble<T> r({0,2},{2,0},{0,-2},{-2,0});
    Point<T> c = r.center();
    EXPECT_DOUBLE_EQ(c.x, 0.0);
    EXPECT_DOUBLE_EQ(c.y, 0.0);
}

TEST(RhombleTest, DoubleCastOperator) {
    Rhomble<T> r({0,3},{4,0},{0,-3},{-4,0});
    EXPECT_DOUBLE_EQ(static_cast<double>(r), r.area_calculate());
}

TEST(RhombleTest, EqualityOperator) {
    Rhomble<T> r1({1,1},{2,2},{3,3},{4,4});
    Rhomble<T> r2(r1);
    EXPECT_TRUE(r1 == r2);
}


TEST(RectangleTest, AreaCalculation) {
    Rectangle<T> rect({0,0},{4,0},{4,3},{0,3});
    EXPECT_DOUBLE_EQ(rect.area_calculate(), 12.0);
}

TEST(RectangleTest, CenterCalculation) {
    Rectangle<T> rect({0,0},{4,0},{4,2},{0,2});
    Point<T> c = rect.center();
    EXPECT_DOUBLE_EQ(c.x, 2.0);
    EXPECT_DOUBLE_EQ(c.y, 1.0);
}

TEST(RectangleTest, EqualityOperator) {
    Rectangle<T> r1({0,0},{1,0},{1,1},{0,1});
    Rectangle<T> r2(r1);
    EXPECT_TRUE(r1 == r2);
}


TEST(TrapeziaTest, AreaCalculation) {
    Trapezia<T> trap({0,0},{4,0},{3,2},{1,2});
    EXPECT_DOUBLE_EQ(trap.area_calculate(), 6.0);
}

TEST(TrapeziaTest, CenterCalculation) {
    Trapezia<T> trap({0,0},{4,0},{3,2},{1,2});
    Point<T> c = trap.center();
    EXPECT_DOUBLE_EQ(c.x, 2.0);
    EXPECT_DOUBLE_EQ(c.y, 1.0);
}

TEST(TrapeziaTest, EqualityOperator) {
    Trapezia<T> t1({0,0},{2,0},{2,1},{0,1});
    Trapezia<T> t2(t1);
    EXPECT_TRUE(t1 == t2);
}


TEST(ArrayTest, TotalAreaAndSize) {
    Array<T> arr;
    auto rh = std::make_shared<Rhomble<T>>(Point<T>{0,0},Point<T>{1,0},Point<T>{1,1},Point<T>{0,1});
    auto rect = std::make_shared<Rectangle<T>>(Point<T>{0,0},Point<T>{2,0},Point<T>{2,1},Point<T>{0,1});
    arr.push_back(rh);
    arr.push_back(rect);
    EXPECT_EQ(arr.size(), 2u);
    double expectedTotal = rh->area_calculate() + rect->area_calculate();
    EXPECT_DOUBLE_EQ(arr.total_area(), expectedTotal);
}

TEST(ArrayTest, RemoveAndSize) {
    Array<T> arr;
    auto rh = std::make_shared<Rhomble<T>>(Point<T>{0,0},Point<T>{1,0},Point<T>{1,1},Point<T>{0,1});
    arr.push_back(rh);
    EXPECT_EQ(arr.size(), 1u);
    arr.remove(0);
    EXPECT_EQ(arr.size(), 0u);
    EXPECT_DOUBLE_EQ(arr.total_area(), 0.0);
}

TEST(ArrayTest, RemoveInvalidIndexThrows) {
    Array<T> arr;
    EXPECT_THROW(arr.remove(100), std::out_of_range);
}

TEST(ArrayTest, PushBackExpands) {
    Array<T> arr;
    for(int i = 0; i < 10; i++){
        arr.push_back(std::make_shared<Rhomble<T>>(Point<T>{i,i}, Point<T>{i+1,i}, Point<T>{i+1,i+1}, Point<T>{i,i+1}));
    }
    EXPECT_EQ(arr.size(), 10u);
    EXPECT_GT(arr.total_area(), 0.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
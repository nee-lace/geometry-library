#ifndef POINT_HPP
#define POINT_HPP

#include <cmath>
#include <iostream>

template<typename T = double>
struct Point {
    T x, y;
    
    Point() : x(0), y(0) {}
    Point(T x_, T y_) : x(x_), y(y_) {}
    
    Point operator+(const Point& other) const {
        return Point(x + other.x, y + other.y);
    }
    
    Point operator-(const Point& other) const {
        return Point(x - other.x, y - other.y);
    }
    
    T cross(const Point& other) const {
        return x * other.y - y * other.x;
    }
    
    T dot(const Point& other) const {
        return x * other.x + y * other.y;
    }
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }
};

#endif
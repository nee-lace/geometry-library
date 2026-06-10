# Geometry Library - Point in Polygon & Line Intersection

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Header-only](https://img.shields.io/badge/header--only-yellow.svg)]()

A lightweight, **header-only C++17 library** for geometric computations.

## Features
- ✅ **Point-in-Polygon** – Ray casting algorithm, O(n) time
- ✅ **Line Segment Intersection** – O(1) time using cross products
- ✅ **Template-based** – Works with `int`, `float`, `double`
- ✅ **No external dependencies** – Pure STL

## Quick Start

```cpp
#include "point_in_polygon.hpp"
#include "line_intersection.hpp"

// Check if point is inside polygon
std::vector<Point<double>> polygon = {{0,0}, {2,0}, {2,2}, {1,3}, {0,2}};
Point<double> p(1, 1);
bool inside = pointInPolygon(p, polygon);

// Find intersection of two line segments
Point<double> a(0,0), b(4,4), c(0,4), d(4,0);
auto intersection = intersectionPoint(a, b, c, d);
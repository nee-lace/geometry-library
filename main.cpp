#include "point_in_polygon.hpp"
#include "line_intersection.hpp"
#include <iostream>

using namespace Geometry;

int main() {
    std::cout << "========== GEOMETRY LIBRARY DEMO ==========\n\n";
    
    // ========== 1. POINT IN POLYGON ==========
    std::cout << "1. POINT-IN-POLYGON (Ray Casting Algorithm)\n";
    std::cout << "   -----------------------------------------\n";
    
    // Define a pentagon
    std::vector<Point<double>> pentagon = {
        {0, 0}, {2, 0}, {2, 2}, {1, 3}, {0, 2}
    };
    
    Point<double> inside(1, 1);
    Point<double> outside(3, 1);
    Point<double> onEdge(1, 0);
    
    std::cout << "Polygon: (0,0) -> (2,0) -> (2,2) -> (1,3) -> (0,2)\n";
    std::cout << "Point (1,1) inside? " << (pointInPolygon(inside, pentagon) ? "YES" : "NO") << "\n";
    std::cout << "Point (3,1) inside? " << (pointInPolygon(outside, pentagon) ? "YES" : "NO") << "\n";
    std::cout << "Point (1,0) on edge? " << (pointInPolygon(onEdge, pentagon) ? "YES (boundary)" : "NO") << "\n\n";
    
    // ========== 2. LINE SEGMENT INTERSECTION ==========
    std::cout << "2. LINE SEGMENT INTERSECTION\n";
    std::cout << "   --------------------------\n";
    
    // Intersecting segments
    Point<double> s1(0, 0), s2(4, 4);
    Point<double> s3(0, 4), s4(4, 0);
    
    auto intersect = intersectionPoint(s1, s2, s3, s4);
    std::cout << "Segment A: (0,0) -> (4,4)\n";
    std::cout << "Segment B: (0,4) -> (4,0)\n";
    if (intersect.has_value()) {
        std::cout << "Intersection point: " << intersect.value() << "\n";
    } else {
        std::cout << "No intersection\n";
    }
    
    // Non-intersecting segments
    Point<double> t1(0, 0), t2(2, 0);
    Point<double> t3(0, 2), t4(2, 2);
    
    auto noIntersect = intersectionPoint(t1, t2, t3, t4);
    std::cout << "\nSegment C: (0,0) -> (2,0)\n";
    std::cout << "Segment D: (0,2) -> (2,2)\n";
    if (noIntersect.has_value()) {
        std::cout << "Intersection point: " << noIntersect.value() << "\n";
    } else {
        std::cout << "No intersection (parallel segments)\n";
    }
    
    // ========== 3. COMPLEXITY SUMMARY ==========
    std::cout << "\n3. ALGORITHM COMPLEXITIES\n";
    std::cout << "   -----------------------\n";
    std::cout << "• Point-in-Polygon: O(n) where n = number of polygon vertices\n";
    std::cout << "• Segment Intersection: O(1) using only cross product operations\n";
    std::cout << "• Memory: O(1) extra space (no dynamic allocation)\n";
    
    std::cout << "\n========== DEMO COMPLETE ==========\n";
    
    return 0;
}
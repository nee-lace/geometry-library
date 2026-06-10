#ifndef LINE_INTERSECTION_HPP
#define LINE_INTERSECTION_HPP

#include "point.hpp"
#include <optional>

namespace Geometry {

// Check if two segments (p1,q1) and (p2,q2) intersect
template<typename T>
bool segmentsIntersect(const Point<T>& p1, const Point<T>& q1,
                       const Point<T>& p2, const Point<T>& q2) {
    
    auto orientation = [](const Point<T>& a, const Point<T>& b, const Point<T>& c) {
        T val = (b.y - a.y) * (c.x - b.x) - (b.x - a.x) * (c.y - b.y);
        if (val == 0) return 0;
        return (val > 0) ? 1 : 2;
    };
    
    auto onSegment = [](const Point<T>& a, const Point<T>& b, const Point<T>& c) {
        return (b.x <= std::max(a.x, c.x) && b.x >= std::min(a.x, c.x) &&
                b.y <= std::max(a.y, c.y) && b.y >= std::min(a.y, c.y));
    };
    
    int o1 = orientation(p1, q1, p2);
    int o2 = orientation(p1, q1, q2);
    int o3 = orientation(p2, q2, p1);
    int o4 = orientation(p2, q2, q1);
    
    // General case
    if (o1 != o2 && o3 != o4)
        return true;
    
    // Special collinear cases
    if (o1 == 0 && onSegment(p1, p2, q1)) return true;
    if (o2 == 0 && onSegment(p1, q2, q1)) return true;
    if (o3 == 0 && onSegment(p2, p1, q2)) return true;
    if (o4 == 0 && onSegment(p2, q1, q2)) return true;
    
    return false;
}

// Find intersection point of two line segments (if they intersect)
template<typename T>
std::optional<Point<T>> intersectionPoint(const Point<T>& p1, const Point<T>& q1,
                                           const Point<T>& p2, const Point<T>& q2) {
    
    if (!segmentsIntersect(p1, q1, p2, q2)) {
        return std::nullopt;
    }
    
    // Line-line intersection using determinant method
    T A1 = q1.y - p1.y;
    T B1 = p1.x - q1.x;
    T C1 = A1 * p1.x + B1 * p1.y;
    
    T A2 = q2.y - p2.y;
    T B2 = p2.x - q2.x;
    T C2 = A2 * p2.x + B2 * p2.y;
    
    T det = A1 * B2 - A2 * B1;
    
    if (det == 0) {
        return std::nullopt;  // Parallel lines (shouldn't happen if segments intersect)
    }
    
    T x = (B2 * C1 - B1 * C2) / det;
    T y = (A1 * C2 - A2 * C1) / det;
    
    return Point<T>(x, y);
}

} // namespace Geometry

#endif
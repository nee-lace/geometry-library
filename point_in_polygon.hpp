#ifndef POINT_IN_POLYGON_HPP
#define POINT_IN_POLYGON_HPP

#include "point.hpp"
#include <vector>

namespace Geometry {

// Returns orientation of ordered triplet (p, q, r)
// 0 = collinear, 1 = clockwise, 2 = counter-clockwise
template<typename T>
int orientation(const Point<T>& p, const Point<T>& q, const Point<T>& r) {
    T val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;
    return (val > 0) ? 1 : 2;
}

// Check if point q lies on segment pr
template<typename T>
bool onSegment(const Point<T>& p, const Point<T>& q, const Point<T>& r) {
    return (q.x <= std::max(p.x, r.x) && q.x >= std::min(p.x, r.x) &&
            q.y <= std::max(p.y, r.y) && q.y >= std::min(p.y, r.y));
}

// Ray casting algorithm to check if point is inside polygon
// Polygon vertices should be in order (clockwise or counter-clockwise)
template<typename T>
bool pointInPolygon(const Point<T>& point, const std::vector<Point<T>>& polygon) {
    int n = polygon.size();
    if (n < 3) return false;
    
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        const Point<T>& p1 = polygon[i];
        const Point<T>& p2 = polygon[(i + 1) % n];
        
        // Check if point is on the boundary
        if (orientation(p1, point, p2) == 0 && onSegment(p1, point, p2)) {
            return true;  // Point lies on edge
        }
        
        // Cast horizontal ray to the right
        if ((p1.y > point.y) != (p2.y > point.y)) {
            T xIntersect = p1.x + (point.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
            
            if (xIntersect > point.x) {
                count++;
            }
        }
    }
    
    return (count % 2) == 1;  // Odd = inside, Even = outside
}

} // namespace Geometry

#endif
#ifndef CAPENGINE_RECTANGLE_H
#define CAPENGINE_RECTANGLE_H

#include <ostream>

#include "captypes.h"

namespace CapEngine {

//! class to  represent a 2D rectangle
class Rectangle {
   public:
    double x;
    double y;
    double width;
    double height;

    Rectangle();
    Rectangle(double xIn, double yIn, double widthIn, double heightIn);
    Rectangle(const Rect& rect);

    friend bool operator==(const Rectangle& in_lhs, const Rectangle& in_rhs);

    [[nodiscard]] Rect toRect() const;
};

Rectangle join(const Rectangle& in_left, const Rectangle& in_right);

//! structure to represent a 2D point.
struct Point {
    double x = 0;
    double y = 0;

    bool operator==(const Point&) const = default;
};

std::ostream& operator<<(std::ostream& stream, const CapEngine::Point& point);
std::ostream& operator<<(std::ostream& stream, const CapEngine::Rectangle& rectangle);
}  // namespace CapEngine

#endif  // CAPENGINE_RECTANGLE_H

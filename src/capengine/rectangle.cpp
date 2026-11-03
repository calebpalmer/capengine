#include "rectangle.h"

#include <cmath>

namespace CapEngine {

//! Default constructor.
Rectangle::Rectangle()
{
}

//! Constructor.
/**
 \param xIn
   The x-coordinate.
 \param yIn
   The y-coordinate.
 \param widthIn
   The width.
 \param heightIn
   The height.
*/
Rectangle::Rectangle(double xIn, double yIn, double widthIn, double heightIn)
    : x(xIn), y(yIn), width(widthIn), height(heightIn)
{
}

//! Constructor from a Rect.
/**
 \param rect
   The Rect object.
*/
Rectangle::Rectangle(const Rect& rect) : x(rect.x), y(rect.y), width(rect.w), height(rect.h)
{
}

//! Converts the Rectangle to a Rect.
/**
 \return
   The Rect object.
*/
Rect Rectangle::toRect() const
{
    return {static_cast<int>(std::round(x)), static_cast<int>(std::round(y)), static_cast<int>(std::round(width)),
            static_cast<int>(std::round(height))};
}

//! Joins two rectangles together to make a single greater rectangle.
/**
 \param in_left
   The first rectangle.
 \param in_right
   The second rectangle.
 \return
   The joined rectangles.
*/
Rectangle join(const Rectangle& in_left, const Rectangle& in_right)
{
    // calculate x and y
    Rectangle rect{in_left.x <= in_right.x ? in_left.x : in_right.x, in_left.y <= in_right.y ? in_left.y : in_right.y,
                   0, 0};

    // calculate width
    if (in_left.x + in_left.width >= in_right.x + in_right.width) {
        rect.width = in_left.x + in_left.width - rect.x;
    }
    else {
        rect.width = in_right.x + in_right.width - rect.x;
    }

    // calculate height
    if (in_left.y + in_left.height >= in_right.y + in_right.height) {
        rect.height = in_left.y + in_left.height - rect.y;
    }
    else {
        rect.height = in_right.y + in_right.height - rect.y;
    }

    return rect;
}

//! Overload for streaming Point.
/**
 \param stream
   The output stream.
 \param point
   The point object.
 \return
   The output stream.
*/
std::ostream& operator<<(std::ostream& stream, const Point& point)
{
    stream << "Point{" << point.x << ", " << point.y << "}";
    return stream;
}

//! Overload for streaming Rectangle.
/**
 \param stream
   The output stream.
 \param rectangle
   The rectangle object.
 \return
   The output stream.
*/
std::ostream& operator<<(std::ostream& stream, const Rectangle& rectangle)
{
    stream << "Rectangle (" << rectangle.x << ", " << rectangle.y << ", " << rectangle.width << " x "
           << rectangle.height << ")";

    return stream;
}

//! Equality operator for Rectangle.
/**
 \param in_lhs
   The left-hand side rectangle.
 \param in_rhs
   The right-hand side rectangle.
 \return
   True if the rectangles are equal, false otherwise.
*/
bool operator==(const Rectangle& in_lhs, const Rectangle& in_rhs)
{
    return in_lhs.x == in_rhs.x && in_lhs.y == in_rhs.y && in_lhs.width == in_rhs.width &&
           in_lhs.height == in_rhs.height;
}

}  // namespace CapEngine

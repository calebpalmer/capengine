#include "collision.h"

#include <algorithm>
#include <boost/log/trivial.hpp>
#include <boost/throw_exception.hpp>
#include <cmath>
#include <functional>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <variant>
#include <boost/range/adaptor/reversed.hpp>

#include "CapEngineException.h"
#include "locator.h"
#include "logging.h"
#include "physics.h"
#include "scanconvert.h"
#include "tiledmap.h"
#include "tiledtilelayer.h"

using namespace std;

namespace CapEngine {

//! Detects if a point is within a rectangle.
/**
 \param point
   The point.
 \param rect
   The rect.
 \return
   True if point is in rect. False otherwise.
*/
bool pointInRect(const Point& point, const Rectangle& rect)
{
    return point.x >= rect.x && point.x <= rect.x + rect.width && point.y >= rect.y && point.y <= rect.y + rect.height;
}

//! Detects collision between two minimum bounding rectangles.
/**
 \param r1
   The first rectangle.
 \param r2
   The second rectangle.
 \return
   The type of collision.
*/
CollisionType detectMBRCollision(const Rectangle& r1, const Rectangle& r2)
{
    const double left1 = r1.x;
    const double left2 = r2.x;
    const double top1 = r1.y + r1.height;
    const double top2 = r2.y + r2.height;
    const double bottom1 = r1.y;
    const double bottom2 = r2.y;
    const double right1 = r1.x + r1.width;
    const double right2 = r2.x + r2.width;

    if (bottom1 >= top2 || bottom2 >= top1)
        return COLLISION_NONE;
    if (right1 <= left2 || right2 <= left1)
        return COLLISION_NONE;

    // objects collided.  What side? TODO
    return COLLISION_GENERAL;
}

//! Detects the side of collision between two rectangles.
/**
 Determines which side of r1 is hit by r2 using minimum overlap detection.
 Computes the overlap distance on all four sides and returns the side with
 the minimum overlap, indicating the collision direction.
 \param r1
   The first rectangle.
 \param r2
   The second rectangle.
 \param in_representativePointMethod
   The algorithm to use for generating a representative point
 \param in_preferLeftRight
   Prefer collisions reported on left or right when it could go either way.
 \return
   The side of r1 where collision occurs (COLLISION_LEFT, COLLISION_RIGHT,
   COLLISION_TOP, or COLLISION_BOTTOM), or COLLISION_NONE if no collision.
*/
std::optional<BoxCollision> detectBoxCollision(const Rectangle& a, const Rectangle& b,
                                               RepresentativePointMethod in_representativePointMethod,
                                               bool in_preferLeftRight)
{
    double aXmin = a.x;
    double aXmax = a.x + a.width;
    double aYmin = a.y;
    double aYmax = a.y + a.height;
    double bXmin = b.x;
    double bXmax = b.x + b.width;
    double bYmin = b.y;
    double bYmax = b.y + b.height;

    bool overlapX = aXmin < bXmax && aXmax > bXmin;
    bool overlapY = aYmin < bYmax && aYmax > bYmin;

    // If there is no overlap on one or both of the axis then
    // there is no collision
    if (!overlapX || not overlapY) {
        return std::nullopt;
    }

    double overlapLeft = bXmax - aXmin;    // b hits a's left
    double overlapRight = aXmax - bXmin;   // b hits a's right
    double overlapBottom = bYmax - aYmin;  // b hits a's bottom
    double overlapTop = aYmax - bYmin;     // b hits as top

    BoxCollision boxCollision;

    double minOverlap = std::min({overlapLeft, overlapRight, overlapBottom, overlapTop});

    // Figure out first which side has our collision
    if (minOverlap == overlapLeft) {
        boxCollision.collisionType = CollisionType::COLLISION_LEFT;
        boxCollision.collisionNormal = Vector{-1.0};
    }
    if (minOverlap == overlapRight) {
        boxCollision.collisionType = CollisionType::COLLISION_RIGHT;
        boxCollision.collisionNormal = Vector{1.0};
    }
    if (minOverlap == overlapBottom &&
        (!in_preferLeftRight || (minOverlap != overlapLeft && minOverlap != overlapRight))) {
        boxCollision.collisionType = CollisionType::COLLISION_BOTTOM;
        boxCollision.collisionNormal = Vector{0.0, -1.0};
    }
    if (minOverlap == overlapTop &&
        (!in_preferLeftRight || (minOverlap != overlapLeft && minOverlap != overlapRight))) {
        boxCollision.collisionType = CollisionType::COLLISION_TOP;
        boxCollision.collisionNormal = Vector{0.0, 1.0};
    }

    // Figure out a representative point
    if (in_representativePointMethod == RepresentativePointMethod::Simple) {
        Point representativePoint;
        Point centerB{b.x + (b.width / 2.0), b.y + (b.height / 2.0)};
        if (boxCollision.collisionNormal.x == 1) {  // A's right
            representativePoint.x = aXmax;
            representativePoint.y = std::clamp(centerB.y, aYmin, aYmax);
        }
        else if (boxCollision.collisionNormal.x == -1) {  // A's left
            representativePoint.x = aXmin;
            representativePoint.y = std::clamp(centerB.y, aYmin, aYmax);
        }
        else if (boxCollision.collisionNormal.y == 1) {  // A's top
            representativePoint.y = aYmax;
            representativePoint.x = std::clamp(centerB.x, aXmin, aXmax);
        }
        else if (boxCollision.collisionNormal.y == -1) {  // A's bottom
            representativePoint.y = aYmin;
            representativePoint.x = std::clamp(centerB.x, aXmin, aXmax);
        }
        boxCollision.representativePoint = representativePoint;
    }
    else if (in_representativePointMethod == RepresentativePointMethod::IntersectionRectangle) {
        // Create an overlap rectangle so we can choose a representative point of intersection
        float iXmin = max(aXmin, bXmin);
        float iYmin = max(aYmin, bYmin);
        float iXmax = min(aXmax, bXmax);
        float iYmax = min(aYmax, bYmax);

        Point representativePoint{(iXmin + iXmax) * 0.5f, (iYmin + iYmax) * 0.5f};
        boxCollision.representativePoint = representativePoint;
    }

    return boxCollision;
}

std::optional<BoxCollision> detectBoxCollisionWithContactManifold(const Rectangle&, const Rectangle&,
                                                                  RepresentativePointMethod, bool)
{
    // TODO Contact manifold is a more accurate way to perform physics on collisions
    // It returns more than one representative contact point
    BOOST_THROW_EXCEPTION(std::runtime_error{"Not Implemented"});
}

//! Detects if a rectangle is outside another (interior) rectangle.
/**
 \param r1
   The rectangle that should be inside.
 \param r2
   The rectangle that should contain r1.
 \return
   The side of collision if r1 is outside r2, otherwise COLLISION_NONE.
*/
CollisionType detectMBRCollisionInterior(const Rectangle& r1, const Rectangle& r2)
{
    if (r1.x < r2.x) {
        return COLLISION_LEFT;
    }
    if (r1.x + r1.width > r2.x + r2.width) {
        return COLLISION_RIGHT;
    }
    if (r1.y < r2.y) {
        return COLLISION_BOTTOM;
    }
    if (r1.y + r1.height > r2.y + r2.height) {
        return COLLISION_TOP;
    }

    return COLLISION_NONE;
}

//! Determines the spatial relation between two rectangles.
/**
 \param r1
   The first rectangle.
 \param r2
   The second rectangle.
 \return
   The relation (TOUCH, OUTSIDE, INSIDE).
*/
Relation MBRRelate(const Rectangle& r1, const Rectangle& r2)
{
    if (detectMBRCollision(r1, r2) != COLLISION_NONE) {
        return TOUCH;
    }

    if (detectMBRCollisionInterior(r1, r2) != COLLISION_NONE) {
        return OUTSIDE;
    }

    return INSIDE;
}

//! Determines the spatial relation of a point to a rectangle.
/**
 \param x
   The x-coordinate of the point.
 \param y
   The y-coordinate of the point.
 \param r
   The rectangle.
 \return
   The relation (INSIDE, OUTSIDE).
*/
Relation MBRRelate(int x, int y, const Rectangle& r)
{
    if ((x >= r.x && x <= r.x + r.width) && (y >= r.y && y <= r.y + r.height)) {
        return INSIDE;
    }
    // should add case for touch at some point
    else {
        return OUTSIDE;
    }
}

// anonymous functions for bitmap collision detection
namespace {

//! Detects a collision with the top part of a rectangle against a bitmap.
/**
 \param rect
   The rectangle to check.
 \param bitmapSurface
   The surface of the bitmap.
 \param collisionPoint
   The point of collision (out-parameter).
 \return
   True if a collision was detected, false otherwise.
*/
bool detectTopBitmapCollision(const CapEngine::Rectangle& rect, const Surface* bitmapSurface, Vector& collisionPoint)
{
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;

    CAP_THROW_NULL(bitmapSurface, "Surface is null");
    CAP_THROW_NULL(Locator::videoManager, "VideoManager not found.");

    const auto width = Locator::videoManager->getSurfaceWidth(bitmapSurface);
    const auto height = Locator::videoManager->getSurfaceHeight(bitmapSurface);

    // start from halfway up and scan toward the top to find the first solid pixel
    int y = static_cast<int>(rect.y + (rect.height / 2.0));
    for (; y <= rect.y + rect.height; y++) {
        for (int x = rect.x; x < rect.x + rect.width; x++) {
            if (y < 0 || y >= height || x < 0 or x >= width)
                continue;

            getPixelComponents(bitmapSurface, x, y, &r, &g, &b, &a, CoordinateSystem::YUP);
            if (r == 0x00 && g == 0x00 && b == 0x00) {
                collisionPoint.setX(x);
                collisionPoint.setY(y);
                collisionPoint.setZ(0);
                return true;
            }
        }
    }
    return false;
}

//! Detects a collision with the bottom part of a rectangle against a bitmap.
/**
 \param rect
   The rectangle to check.
 \param bitmapSurface
   The surface of the bitmap.
 \param collisionPoint
   The point of collision (out-parameter).
 \return
   True if a collision was detected, false otherwise.
*/
bool detectBottomBitmapCollision(const CapEngine::Rectangle& rect, const Surface* bitmapSurface, Vector& collisionPoint)
{
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;

    CAP_THROW_NULL(bitmapSurface, "Surface is null");
    CAP_THROW_NULL(Locator::videoManager, "VideoManager not found.");

    const auto width = Locator::videoManager->getSurfaceWidth(bitmapSurface);
    const auto height = Locator::videoManager->getSurfaceHeight(bitmapSurface);

    // start from halfway down and scan to the bottom
    int y = rect.y + (rect.height / 2);
    for (; y >= rect.y; y--) {
        for (int x = rect.x; x < rect.x + rect.width; x++) {
            if (y < 0 || y >= height || x < 0 or x >= width)
                continue;

            getPixelComponents(bitmapSurface, x, y, &r, &g, &b, &a, CoordinateSystem::YUP);
            if (r == 0x00 && g == 0x00 && b == 0x00) {
                collisionPoint.setX(x);
                collisionPoint.setY(y);
                collisionPoint.setZ(0);
                return true;
            }
        }
    }
    return false;
}

//! Detects a collision with the right part of a rectangle against a bitmap.
/**
 \param rect
   The rectangle to check.
 \param bitmapSurface
   The surface of the bitmap.
 \param collisionPoint
   The point of collision (out-parameter).
 \return
   True if a collision was detected, false otherwise.
*/
bool detectRightBitmapCollision(const CapEngine::Rectangle& rect, const Surface* bitmapSurface, Vector& collisionPoint)
{
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;

    CAP_THROW_NULL(bitmapSurface, "Surface is null");
    CAP_THROW_NULL(Locator::videoManager, "VideoManager not found.");

    const auto width = Locator::videoManager->getSurfaceWidth(bitmapSurface);
    const auto height = Locator::videoManager->getSurfaceHeight(bitmapSurface);

    int x = rect.x + (rect.width / 2);
    for (; x < rect.x + rect.width; x++) {
        for (int y = rect.y; y < rect.y + rect.height; y++) {
            if (y < 0 || y >= height || x < 0 or x >= width)
                continue;

            getPixelComponents(bitmapSurface, x, y, &r, &g, &b, &a, CoordinateSystem::YUP);
            if (r == 0x00 && g == 0x00 && b == 0x00) {
                collisionPoint.setX(x);
                collisionPoint.setY(y);
                collisionPoint.setZ(0);
                return true;
            }
        }
    }
    return false;
}

//! Detects a collision with the left part of a rectangle against a bitmap.
/**
 \param rect
   The rectangle to check.
 \param bitmapSurface
   The surface of the bitmap.
 \param collisionPoint
   The point of collision (out-parameter).
 \return
   True if a collision was detected, false otherwise.
*/
bool detectLeftBitmapCollision(const CapEngine::Rectangle& rect, const Surface* bitmapSurface, Vector& collisionPoint)
{
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;

    CAP_THROW_NULL(bitmapSurface, "Surface is null");
    CAP_THROW_NULL(Locator::videoManager, "VideoManager not found.");

    const auto width = Locator::videoManager->getSurfaceWidth(bitmapSurface);
    const auto height = Locator::videoManager->getSurfaceHeight(bitmapSurface);

    int x = rect.x + (rect.width / 2);
    for (; x >= rect.x; x--) {
        for (int y = rect.y; y < rect.y + rect.height; y++) {
            if (y < 0 || y >= height || x < 0 or x >= width)
                continue;

            getPixelComponents(bitmapSurface, x, y, &r, &g, &b, &a, CoordinateSystem::YUP);
            if (r == 0x00 && g == 0x00 && b == 0x00) {
                collisionPoint.setX(x);
                collisionPoint.setY(y);
                collisionPoint.setZ(0);
                return true;
            }
        }
    }
    return false;
}

}  // namespace

//! Detects bitmap collision for a rectangle.
/**
 \param rect
   The rectangle to check.
 \param bitmapSurface
   The bitmap surface.
 \return
   A vector of collision types and points.
*/
// assumes 32bpp surface
std::vector<std::pair<CollisionType, Vector>> detectBitmapCollision(const CapEngine::Rectangle& rect,
                                                                    const Surface* bitmapSurface)
{
    CAP_THROW_NULL(bitmapSurface, "Surface is null");
    std::vector<std::pair<CollisionType, Vector>> collisionTypes;
    Vector collisionPoint;

    // check top collision
    if (detectTopBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        collisionTypes.emplace_back(COLLISION_TOP, collisionPoint);
    }

    // check bottom collision
    if (detectBottomBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        collisionTypes.emplace_back(COLLISION_BOTTOM, collisionPoint);
    }

    // check left side collition
    if (detectLeftBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        collisionTypes.emplace_back(COLLISION_LEFT, collisionPoint);
    }

    // check left side collition
    if (detectRightBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        collisionTypes.emplace_back(COLLISION_RIGHT, collisionPoint);
    }

    return collisionTypes;
}

//! Detects bitmap collisions for a rectangle.
/**
 \param rect
   The rectangle to check.
 \param bitmapSurface
   The bitmap surface.
 \return
   A vector of pixel collisions.
*/
vector<PixelCollision> detectBitmapCollisions(const Rectangle& rect, const Surface* bitmapSurface)
{
    CAP_THROW_NULL(bitmapSurface, "Surface is null");
    vector<PixelCollision> pixelCollisions;
    Vector collisionPoint;

    // check bottom collision
    if (detectBottomBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        PixelCollision pixelCollision;
        pixelCollision.collisionType = COLLISION_BOTTOM;
        pixelCollision.collisionPoint = collisionPoint;
        pixelCollisions.push_back(pixelCollision);
    }

    // check top collision
    if (detectTopBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        PixelCollision pixelCollision;
        pixelCollision.collisionType = COLLISION_TOP;
        pixelCollision.collisionPoint = collisionPoint;
        pixelCollisions.push_back(pixelCollision);
    }

    // check left side collition
    if (detectLeftBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        PixelCollision pixelCollision;
        pixelCollision.collisionType = COLLISION_LEFT;
        pixelCollision.collisionPoint = collisionPoint;
        pixelCollisions.push_back(pixelCollision);
    }

    // check left side collition
    if (detectRightBitmapCollision(rect, bitmapSurface, collisionPoint)) {
        PixelCollision pixelCollision;
        pixelCollision.collisionType = COLLISION_RIGHT;
        pixelCollision.collisionPoint = collisionPoint;
        pixelCollisions.push_back(pixelCollision);
    }

    return pixelCollisions;
}

//! Detects bitmap collisions for a set of rectangles.
/**
 \param in_rects
   The rectangles to check, paired with a collision type hint.
 \param in_bitmapSurface
   The bitmap surface.
 \return
   A vector of pixel collisions.
*/
std::vector<PixelCollision> detectBitmapCollisions(std::vector<std::pair<CollisionType, Rectangle>> const& in_rects,
                                                   const Surface* in_bitmapSurface)
{
    CAP_THROW_NULL(in_bitmapSurface, "Surface is null");
    std::vector<PixelCollision> pixelCollisions;

    Vector collisionPoint;
    PixelCollision pixelCollision;

    auto addCollision = [&](CollisionType type) {
        pixelCollision.collisionType = type;
        pixelCollision.collisionPoint = collisionPoint;
        pixelCollision.vectorType = COLLISIONVECTORTYPE_POINT;
        pixelCollisions.push_back(pixelCollision);
    };

    for (auto&& i : in_rects) {
        CollisionType collisionType = i.first;
        Rectangle rect = i.second;

        switch (collisionType) {
            case COLLISION_BOTTOM:
                if (detectBottomBitmapCollision(rect, in_bitmapSurface, collisionPoint))
                    addCollision(collisionType);
                break;
            case COLLISION_TOP:
                if (detectTopBitmapCollision(rect, in_bitmapSurface, collisionPoint))
                    addCollision(collisionType);
                break;
            case COLLISION_LEFT:
                if (detectLeftBitmapCollision(rect, in_bitmapSurface, collisionPoint))
                    addCollision(collisionType);
                break;
            case COLLISION_RIGHT:
                if (detectRightBitmapCollision(rect, in_bitmapSurface, collisionPoint))
                    addCollision(collisionType);
                break;
            default: {
                std::ostringstream msg;
                msg << "Unsupported Collision Type \"" << collisionType << "\"";
                BOOST_LOG_SEV(CapEngine::log, boost::log::trivial::warning) << msg.str();
            }
        }
    }

    return pixelCollisions;
}

//! Detects bitmap collisions and calculates tangents.
/**
 \param in_rects
   The rectangles to check.
 \param in_bitmapSurface
   The bitmap surface.
 \return
   A vector of pixel collisions with tangents.
*/
std::vector<PixelCollision> detectBitmapCollisionsWithTangents(
    std::vector<std::pair<CollisionType, Rectangle>> const& in_rects, const Surface* in_bitmapSurface)
{
    CAP_THROW_NULL(in_bitmapSurface, "Surface is null");
    std::vector<PixelCollision> pixelCollisions = detectBitmapCollisions(in_rects, in_bitmapSurface);

    auto findPredicate = [](const CollisionType in_collisionType, const PixelCollision& in_pixelCollision) {
        return in_collisionType == in_pixelCollision.collisionType;
    };

    auto topCollision = std::find_if(pixelCollisions.begin(), pixelCollisions.end(),
                                     std::bind(findPredicate, COLLISION_TOP, std::placeholders::_1));
    auto bottomCollision = std::find_if(pixelCollisions.begin(), pixelCollisions.end(),
                                        std::bind(findPredicate, COLLISION_BOTTOM, std::placeholders::_1));
    auto rightCollision = std::find_if(pixelCollisions.begin(), pixelCollisions.end(),
                                       std::bind(findPredicate, COLLISION_RIGHT, std::placeholders::_1));
    auto leftCollision = std::find_if(pixelCollisions.begin(), pixelCollisions.end(),
                                      std::bind(findPredicate, COLLISION_LEFT, std::placeholders::_1));

    std::vector<PixelCollision> pixelCollisionWithTangents;

    // bottom
    if (bottomCollision != pixelCollisions.end() && rightCollision != pixelCollisions.end()) {
        Vector tangent = rightCollision->collisionPoint - bottomCollision->collisionPoint;
        PixelCollision collision = {COLLISION_BOTTOM, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    if (bottomCollision != pixelCollisions.end() && leftCollision != pixelCollisions.end()) {
        Vector tangent = leftCollision->collisionPoint - bottomCollision->collisionPoint;
        PixelCollision collision = {COLLISION_BOTTOM, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    // top
    if (topCollision != pixelCollisions.end() && rightCollision != pixelCollisions.end()) {
        Vector tangent = rightCollision->collisionPoint - topCollision->collisionPoint;
        PixelCollision collision = {COLLISION_TOP, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    if (topCollision != pixelCollisions.end() && leftCollision != pixelCollisions.end()) {
        Vector tangent = leftCollision->collisionPoint - topCollision->collisionPoint;
        PixelCollision collision = {COLLISION_TOP, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    // right
    if (rightCollision != pixelCollisions.end() && topCollision != pixelCollisions.end()) {
        Vector tangent = topCollision->collisionPoint - rightCollision->collisionPoint;
        PixelCollision collision = {COLLISION_RIGHT, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    if (rightCollision != pixelCollisions.end() && bottomCollision != pixelCollisions.end()) {
        Vector tangent = bottomCollision->collisionPoint - rightCollision->collisionPoint;
        PixelCollision collision = {COLLISION_RIGHT, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    // left
    if (leftCollision != pixelCollisions.end() && topCollision != pixelCollisions.end()) {
        Vector tangent = topCollision->collisionPoint - leftCollision->collisionPoint;
        PixelCollision collision = {COLLISION_LEFT, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    if (leftCollision != pixelCollisions.end() && bottomCollision != pixelCollisions.end()) {
        Vector tangent = bottomCollision->collisionPoint - leftCollision->collisionPoint;
        PixelCollision collision = {COLLISION_LEFT, tangent, COLLISIONVECTORTYPE_LINE};
        pixelCollisionWithTangents.push_back(collision);
    }

    return pixelCollisionWithTangents;
}

std::vector<TileCollision> detectTileCollisions(const Rectangle& in_rect, const TiledMap& in_map)
{
    if (in_rect.x < 0 || in_rect.y < 0 || in_rect.x + in_rect.width > in_map.pixelWidth() ||
        in_rect.y + in_rect.height > in_map.pixelHeight()) {
        BOOST_LOG_SEV(CapEngine::log, boost::log::trivial::warning)
            << "Rectangle does not fit within bounds of map. " << in_rect;
    }

    std::vector<TileCollision> collisions;

    int tileWidth = in_map.tileWidth();
    int tileHeight = in_map.tileHeight();
    double tinyBuffer = 1e-6;

    int minCol = std::floor(in_rect.x / tileWidth);
    int minRow = std::floor(in_rect.y / tileHeight);
    int maxCol = std::floor((in_rect.x + in_rect.width - tinyBuffer) / tileWidth);
    int maxRow = std::floor((in_rect.y + in_rect.height - tinyBuffer) / tileHeight);
    // tinyBuffer used to avoid off-by-one when the right/bottom edge sits exactly on a tile boundary

    for (int row = minRow; row <= maxRow; row++) {
        for (int col = minCol; col <= maxCol; col++) {
            for (auto&& layer : in_map.layers()) {
                // in_rect is bottom up but tiled is top-down so flip the row
                int tiledRow = in_map.height() - 1 - row;

                // Tiled layers don't necessarily span the entire map so we need to make sure that the tile is in
                // the bounds of the layer.
                if (tiledRow < layer.y() || tiledRow >= layer.y() + layer.height() || col < layer.x() ||
                    col >= layer.x() + layer.width()) {
                    continue;
                }

                int layerRow = tiledRow - layer.y();
                int layerCol = col - layer.x();
                int index = layerRow * layer.width() + layerCol;

                // first use the tile index to find the global tiled id
                // to use to lookup in the tilesets
                CAP_THROW_ASSERT(static_cast<unsigned long>(index) < layer.data().size());
                unsigned int raw = layer.data()[index];
                TiledTileLayer::GlobalTileInfo globalTileInfo = getGlobalTileInfo(raw);
                unsigned int gid = globalTileInfo.globalTileId;
                if (gid == 0) {
                    continue;
                }

                for (auto&& tileset : boost::adaptors::reverse(in_map.tilesets())) {
                    CAP_THROW_NULL(tileset);
                    if (tileset->firstGid() <= gid) {
                        unsigned int localId = gid - tileset->firstGid();

                        if (tileset->tiles().contains(localId)) {
                            auto tile = tileset->tiles().at(localId);
                            if (tile.properties.contains("solid")) {
                                auto val = tile.properties.at("solid");
                                if (std::holds_alternative<bool>(val) && std::get<bool>(val)) {
                                    collisions.emplace_back(gid, Rectangle{static_cast<double>(col * tileWidth),
                                                                           static_cast<double>(row * tileHeight),
                                                                           static_cast<double>(tileWidth),
                                                                           static_cast<double>(tileHeight)});
                                }
                            }
                        }

                        break;
                    }
                }
            }
        }
    }

    return collisions;
}

    Rectangle resolveInteriorCollision(Rectangle const& r1, Rectangle const& r2, CollisionType collisionType)
    {
        if (collisionType == CollisionType::COLLISION_LEFT) {
            return Rectangle{r2.x, r1.y, r1.width, r1.height};
        }
        if (collisionType == CollisionType::COLLISION_RIGHT) {
            return Rectangle{r1.x - ((r1.x + r1.width) - (r2.x + r2.width)), r1.y, r1.width, r1.height};
        }
        if (collisionType == CollisionType::COLLISION_TOP) {
            return Rectangle{r1.x, r1.y - ((r1.y + r1.height) - (r2.y + r2.height)), r1.width, r1.height};
        }
        if (collisionType == CollisionType::COLLISION_BOTTOM) {
            return Rectangle{r1.x, r2.y, r1.width, r1.height};
        }

        return Rectangle{};
    }

    //! Overload for streaming CollisionType.
    /**
     \param stream
       The output stream.
     \param collisionType
       The collision type.
     \return
       The output stream.
    */
    std::ostream& operator<<(std::ostream& stream, const CollisionType& collisionType)
    {
        using namespace CapEngine;

        std::string repr;

        switch (collisionType) {
            case COLLISION_NONE:
                repr = "COLLISION_NONE";
                break;
            case COLLISION_GENERAL:
                repr = "COLLISION_GENERAL";
                break;
            case COLLISION_ONX:
                repr = "COLLISION_ONX";
                break;
            case COLLISION_ONY:
                repr = "COLLISION_ONY";
                break;
            case COLLISION_LEFT:
                repr = "COLLISION_LEFT";
                break;
            case COLLISION_RIGHT:
                repr = "COLLISION_RIGHT";
                break;
            case COLLISION_TOP:
                repr = "COLLISION_TOP";
                break;
            case COLLISION_BOTTOM:
                repr = "COLLISION_BOTTOM";
                break;
        }
        stream << repr;
        return stream;
    }

    //! Overload for streaming PixelCollision.
    /**
     \param stream
       The output stream.
     \param pixelCollision
       The pixel collision object.
     \return
       The output stream.
    */
    std::ostream& operator<<(std::ostream& stream, const PixelCollision& pixelCollision)
    {
        std::ostringstream repr;
        repr << pixelCollision.collisionType << " @ " << pixelCollision.collisionPoint;

        stream << repr.str();
        return stream;
    }

    //! Overload for streaming CollisionClass.
    /**
     \param stream
       The output stream.
     \param collisionClass
       The collision class.
     \return
       The output stream.
    */
    std::ostream& operator<<(std::ostream& stream, const CollisionClass& collisionClass)
    {
        using namespace CapEngine;

        std::string repr;

        switch (collisionClass) {
            case COLLISION_UNKNOWN:
                repr = "COLLISION_UNKNOWN";
                break;
            case COLLISION_WALL:
                repr = "COLLISION_WALL";
                break;
            case COLLISION_PROJECTILE:
                repr = "COLLISION_PROJECTILE";
                break;
            case COLLISION_ENTITY:
                repr = "COLLISION_ENTITY";
                break;
            case COLLISION_BITMAP:
                repr = "COLLISION_BITMAP";
                break;
        }

        stream << repr;
        return stream;
    }

}  // namespace CapEngine

#include <gtest/gtest.h>

#include <optional>

#include "../tiledmap.h"
#include "../collision.h"
#include "testutils.h"

namespace CapEngine::testing {

TEST(CollisionTest, TestDetectBoxCollision_IntersectionRectangle)
{
    // no collision
    {
        Rectangle a{0, 0, 2, 2};
        Rectangle b{3, 3, 2, 2};

        ASSERT_EQ(std::nullopt, detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle));
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{3, 0, 4, 4};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_RIGHT, collision->collisionType);
        ASSERT_EQ((Vector{1.0, 0.0}), collision->collisionNormal);
        ASSERT_EQ((Point{3.5, 2.0}), collision->representativePoint);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{2, 3, 3, 3};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_TOP, collision->collisionType);
        ASSERT_EQ((Vector{0.0, 1.0}), collision->collisionNormal);
        ASSERT_EQ((Point{3.0, 3.5}), collision->representativePoint);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{3, 3, 3, 3};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_RIGHT, collision->collisionType);
        ASSERT_EQ((Vector{1.0, 0.0}), collision->collisionNormal);
        ASSERT_EQ((Point{3.5, 3.5}), collision->representativePoint);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{4, 4, 3, 3};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_EQ(std::nullopt, collision);
    }

    {
        Rectangle a{0, 0, 3, 3};
        Rectangle b{2, 3, 3, 3};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_EQ(std::nullopt, collision);
    }

    {
        Rectangle a{2, 2, 3, 3};
        Rectangle b{0, 0, 3, 3};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_LEFT, collision->collisionType);
        ASSERT_EQ((Vector{-1.0, 0.0}), collision->collisionNormal);
        ASSERT_EQ((Point{2.5, 2.5}), collision->representativePoint);
    }

    {
        Rectangle a{1, 2, 3, 3};
        Rectangle b{0, 0, 3, 3};

        const std::optional<BoxCollision> collision =
            detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_BOTTOM, collision->collisionType);
        ASSERT_EQ((Vector{0.0, -1.0}), collision->collisionNormal);
        ASSERT_EQ((Point{2.0, 2.5}), collision->representativePoint);
    }
}

TEST(CollisionTest, TestDetectBoxCollision_Simple)
{
    // no collision
    {
        Rectangle a{0, 0, 2, 2};
        Rectangle b{3, 3, 2, 2};

        ASSERT_EQ(std::nullopt, detectBoxCollision(a, b, RepresentativePointMethod::IntersectionRectangle));
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{3, 0, 4, 4};

        const std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_RIGHT, collision->collisionType);
        ASSERT_EQ((Vector{1.0, 0.0}), collision->collisionNormal);
        ASSERT_EQ((Point{4.0, 2.0}), collision->representativePoint);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{2, 3, 3, 3};

        const std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_TOP, collision->collisionType);
        ASSERT_EQ((Vector{0.0, 1.0}), collision->collisionNormal);
        ASSERT_EQ((Point{3.5, 4.0}), collision->representativePoint);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{3, 3, 3, 3};

        // prefer left/right collisions
        std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_RIGHT, collision->collisionType);
        ASSERT_EQ((Vector{1.0, 0.0}), collision->collisionNormal);
        ASSERT_EQ((Point{4.0, 4.0}), collision->representativePoint);

        // prefer up/down collisions
        collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple, false);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_TOP, collision->collisionType);
        ASSERT_EQ((Vector{0.0, 1.0}), collision->collisionNormal);
        ASSERT_EQ((Point{4.0, 4.0}), collision->representativePoint);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{4, 4, 3, 3};

        const std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_EQ(std::nullopt, collision);
    }

    {
        Rectangle a{0, 0, 3, 3};
        Rectangle b{2, 3, 3, 3};

        const std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_EQ(std::nullopt, collision);
    }

    {
        Rectangle a{2, 2, 3, 3};
        Rectangle b{0, 0, 3, 3};

        // prefer left/rigt
        std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_LEFT, collision->collisionType);
        ASSERT_EQ((Vector{-1.0, 0.0}), collision->collisionNormal);
        ASSERT_EQ((Point{2.0, 2.0}), collision->representativePoint);

        collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple, false);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_BOTTOM, collision->collisionType);
        ASSERT_EQ((Vector{0.0, -1.0}), collision->collisionNormal);
        ASSERT_EQ((Point{2.0, 2.0}), collision->representativePoint);
    }

    {
        Rectangle a{1, 2, 3, 3};
        Rectangle b{0, 0, 3, 3};

        const std::optional<BoxCollision> collision = detectBoxCollision(a, b, RepresentativePointMethod::Simple);
        ASSERT_NE(std::nullopt, collision);
        ASSERT_EQ(CollisionType::COLLISION_BOTTOM, collision->collisionType);
        ASSERT_EQ((Vector{0.0, -1.0}), collision->collisionNormal);
        ASSERT_EQ((Point{1.5, 2.0}), collision->representativePoint);
    }
}

TEST(CollisionTest, TestDetectMBRCollisionInteror)
{
    // no collision interior
    {
        Rectangle a{2, 2, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_NONE, detectMBRCollisionInterior(a, b));
    }

    // collision on left
    {
        Rectangle a{-1, 0, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_LEFT, detectMBRCollisionInterior(a, b));
    }

    // collision on right
    {
        Rectangle a{4, 0, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_RIGHT, detectMBRCollisionInterior(a, b));
    }

    // collision on bottom
    {
        Rectangle a{0, -1, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_BOTTOM, detectMBRCollisionInterior(a, b));
    }

    // collision on top
    {
        Rectangle a{0, 4, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_TOP, detectMBRCollisionInterior(a, b));
    }

    // outside left
    {
        Rectangle a{-2, 0, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_LEFT, detectMBRCollisionInterior(a, b));
    }

    // outside right
    {
        Rectangle a{5, 0, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_RIGHT, detectMBRCollisionInterior(a, b));
    }

    // outside top
    {
        Rectangle a{0, 5, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_TOP, detectMBRCollisionInterior(a, b));
    }

    // outside bottom
    {
        Rectangle a{0, -2, 2, 2};
        Rectangle b{0, 0, 5, 5};

        ASSERT_EQ(CollisionType::COLLISION_BOTTOM, detectMBRCollisionInterior(a, b));
    }
}

TEST(CollisionTest, TestDetectMBRCollision)
{
    // no collision
    {
        Rectangle a{0, 0, 2, 2};
        Rectangle b{3, 3, 2, 2};

        ASSERT_EQ(CollisionType::COLLISION_NONE, detectMBRCollision(a, b));
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{3, 0, 4, 4};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_NE(CollisionType::COLLISION_NONE, collision);
        ASSERT_EQ(CollisionType::COLLISION_GENERAL, collision);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{2, 3, 3, 3};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_NE(CollisionType::COLLISION_NONE, collision);
        ASSERT_EQ(CollisionType::COLLISION_GENERAL, collision);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{3, 3, 3, 3};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_NE(CollisionType::COLLISION_NONE, collision);
        ASSERT_EQ(CollisionType::COLLISION_GENERAL, collision);
    }

    {
        Rectangle a{0, 0, 4, 4};
        Rectangle b{4, 4, 3, 3};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_EQ(CollisionType::COLLISION_NONE, collision);
    }

    {
        Rectangle a{0, 0, 3, 3};
        Rectangle b{2, 3, 3, 3};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_EQ(CollisionType::COLLISION_NONE, collision);
    }

    {
        Rectangle a{2, 2, 3, 3};
        Rectangle b{0, 0, 3, 3};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_NE(CollisionType::COLLISION_NONE, collision);
        ASSERT_EQ(CollisionType::COLLISION_GENERAL, collision);
    }

    {
        Rectangle a{1, 2, 3, 3};
        Rectangle b{0, 0, 3, 3};

        const CollisionType collision = detectMBRCollision(a, b);
        ASSERT_NE(CollisionType::COLLISION_NONE, collision);
        ASSERT_EQ(CollisionType::COLLISION_GENERAL, collision);
    }
}

TEST(CollisionTest, TestResolveInteriorCollision)
{
    // Test bottom collision
    {
        Rectangle a{20.0, 2.0, 2.0, 2.0};
        Rectangle b{18.5, 3.0, 4.0, 4.0};

        Rectangle resolvedA = resolveInteriorCollision(a, b, CollisionType::COLLISION_BOTTOM);
        ASSERT_EQ((Rectangle{20.0, 3.0, 2.0, 2.0}), resolvedA);
    }

    // Test top collision
    {
        Rectangle a{20.0, 6.0, 2.0, 2.0};
        Rectangle b{18.5, 3.0, 4.0, 4.0};

        Rectangle resolvedA = resolveInteriorCollision(a, b, CollisionType::COLLISION_TOP);
        ASSERT_EQ((Rectangle{20.0, 5.0, 2.0, 2.0}), resolvedA);
    }

    // Test left collision
    {
        Rectangle a{18.0, 4.0, 2.0, 2.0};
        Rectangle b{18.5, 3.0, 4.0, 4.0};

        Rectangle resolvedA = resolveInteriorCollision(a, b, CollisionType::COLLISION_LEFT);
        ASSERT_EQ((Rectangle{18.5, 4.0, 2.0, 2.0}), resolvedA);
    }

    // Test right collision
    {
        Rectangle a{22.0, 4.0, 2.0, 2.0};
        Rectangle b{18.0, 3.0, 4.0, 4.0};

        Rectangle resolvedA = resolveInteriorCollision(a, b, CollisionType::COLLISION_RIGHT);
        ASSERT_EQ((Rectangle{20.0, 4.0, 2.0, 2.0}), resolvedA);
    }
}

TEST(CollisionTest, TestDetectTileCollision)
{
    std::filesystem::path mapPath = CapEngine::testing::getTestFilePath() / "tiled" / "testcollisionsmap.tmj";
    CapEngine::TiledMap map(mapPath);

    // No collision, perfect tile alignment
    {
        Rectangle rect{0.0, 0.0, 32.0, 32.0};
        std::vector<TileCollision> tileCollisions = detectTileCollisions(rect, map);
        ASSERT_EQ(0, tileCollisions.size());
    }

    // No collision, imperfect tile alignment
    {
        Rectangle rect{8.0, 8.0, 32.0, 32.0};
        std::vector<TileCollision> tileCollisions = detectTileCollisions(rect, map);
        ASSERT_EQ(0, tileCollisions.size());
    }

    // No collision, perfect tile alignment, touching corner
    {
        Rectangle rect{16.0, 16.0, 32.0, 32.0};
        std::vector<TileCollision> tileCollisions = detectTileCollisions(rect, map);
        ASSERT_EQ(0, tileCollisions.size());
    }

    // No collision, perfect tile alignment, touching side side
    {
        Rectangle rect{16.0, 32.0, 32.0, 32.0};
        std::vector<TileCollision> tileCollisions = detectTileCollisions(rect, map);
        ASSERT_EQ(0, tileCollisions.size());
    }

    // No collision, perfect tile alignment, touching bottom side
    {
        Rectangle rect{32.0, 16.0, 32.0, 32.0};
        std::vector<TileCollision> tileCollisions = detectTileCollisions(rect, map);
        ASSERT_EQ(0, tileCollisions.size());
    }

    // One collision, perfect tile alignment
    {
        Rectangle rect{32.0, 32.0, 32.0, 32.0};
        std::vector<TileCollision> tileCollisions = detectTileCollisions(rect, map);
        ASSERT_EQ(1, tileCollisions.size());
    }
}

}  // namespace CapEngine::testing

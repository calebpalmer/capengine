#include <capengine/tiledutils.h>

#include "capengine/rectangle.h"
#include "gtest/gtest.h"
#include "testutils.h"

namespace CapEngine::testing {

TEST(TiledUtilsTest, TestPublishEvents)
{
    std::filesystem::path mapPath = CapEngine::testing::getTestFilePath() / "tiled" / "testmap.json";
    CapEngine::TiledMap map(mapPath);

    std::vector<std::unique_ptr<GameEvent>> events = getTiledMapEvents(map, Rectangle{8, 8, 16, 16});
    ASSERT_EQ(1, events.size());
}

}  // namespace CapEngine::testing

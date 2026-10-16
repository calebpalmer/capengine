#include <capengine/CapEngineException.h>
#include <capengine/captypes.h>
#include <capengine/locator.h>
#include <capengine/tiledtileset.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <jsoncons/json.hpp>
#include <variant>

#include "testutils.h"

namespace CapEngine::testing {

TEST(TiledTilesetTest, TestConstructor)
{
    std::filesystem::path mapPath = CapEngine::testing::getTestFilePath() / "tiled" / "tileset.tsj";
    std::ifstream f(mapPath);
    ASSERT_TRUE(f);
    jsoncons::json json = jsoncons::json::parse(f);
    CapEngine::TiledTileset tileset{"test.tmj", json, 1};

    ASSERT_EQ("test.tmj", tileset.name());
    ASSERT_EQ("tileset.png", tileset.image());
    ASSERT_EQ(480, tileset.imageWidth());
    ASSERT_EQ(320, tileset.imageHeight());
    ASSERT_EQ(1, tileset.firstGid());

    const auto& tiles = tileset.tiles();
    // there are 6 tiles but only 1 has a property so
    // tiled only adds one tile in the array
    ASSERT_EQ(1, tiles.size());

    auto&& tile = tiles.at(31);
    ASSERT_EQ(1, tile.properties.size());

    ASSERT_TRUE(tile.properties.contains("solid"));
    auto value = tile.properties.at("solid");

    ASSERT_TRUE(std::holds_alternative<bool>(value));
    ASSERT_TRUE(std::get<bool>(value));
}

TEST(TiledTilesetTest, TestLoadTexture)
{
    std::filesystem::path tilesetPath = CapEngine::testing::getTestFilePath() / "tiled" / "tileset.tsj";
    auto tileset = CapEngine::TiledTileset::create("test.tmj", tilesetPath, 1);

    ASSERT_NO_THROW(tileset.loadTexture());

    auto texture = tileset.texture();
    ASSERT_EQ(480, CapEngine::Locator::videoManager->getTextureWidth(*texture));
    ASSERT_EQ(320, CapEngine::Locator::videoManager->getTextureHeight(*texture));
    ASSERT_EQ(1, tileset.firstGid());
}

TEST(TiledTilesetTest, TestTileRect)
{
    std::filesystem::path mapPath = CapEngine::testing::getTestFilePath() / "tiled" / "tileset.tsj";
    auto tileset = CapEngine::TiledTileset::create("test.tmj", mapPath, 0);

    ASSERT_EQ(Rectangle(0, 0, 16, 16), tileset.tileRect(0));
    ASSERT_EQ(Rectangle(16, 0, 16, 16), tileset.tileRect(1));
    ASSERT_EQ(Rectangle(32, 0, 16, 16), tileset.tileRect(2));
}

}  // namespace CapEngine::testing

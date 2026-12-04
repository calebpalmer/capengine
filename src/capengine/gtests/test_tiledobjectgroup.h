#include <capengine/tiledobjectgroup.h>
#include <gtest/gtest.h>

#include <jsoncons/json.hpp>
#include <memory>

#include "capengine/tiledtileset.h"

namespace CapEngine::testing {

namespace {
const jsoncons::json kTestObjects = jsoncons::json::parse(R"(
{
"id": 1,
"name": "TestObjectGroup",
"objects":
  [
    {
      "type":"superclass",
      "height": 120.0,
      "id":1,
      "name":"superobject",
      "rotation":0,
      "visible":true,
      "width":150.0,
      "x": 103.2,
      "y": 0.0,
      "properties":[
        {
         "name":"capengine-font-ttf",
         "type":"string",
         "value":"tahoma.ttf"
        }
     ]
    },
    {
      "type":"superclass",
      "height": 120.0,
      "id":2,
      "name":"superobject2",
      "rotation":0,
      "visible":true,
      "width":150.0,
      "x":203.2,
      "y":44.4
    },
    {
      "type":"subclass",
      "height": 100.0,
      "id":3,
      "name":"sadsubobject",
      "rotation":0,
      "visible":true,
      "width":80.0,
      "x":10.0,
      "y":90.0
    }
  ]
}
)");
}

TEST(TiledObjectGroupTest, TestObjectFromJson)
{
    jsoncons::json objectJson = jsoncons::json::parse(R"(
{
  "type":"superclass",
  "height": 120.0,
  "id":1,
  "name":"superobject",
  "rotation":0,
  "visible":true,
  "width":150.0,
  "x":103.2,
  "y":0.0
})");

    const int dummyMapHeight = 320;
    TiledObjectGroup::Object object{objectJson, dummyMapHeight};
    ASSERT_EQ(object.class_, "superclass");
    ASSERT_EQ(object.name, "superobject");
    ASSERT_EQ(object.visible, true);
    ASSERT_EQ(object.width, 150.0);
    ASSERT_EQ(object.height, 120.0);
    ASSERT_EQ(object.x, 103.2);
    ASSERT_EQ(object.y, 200);
}

TEST(TiledObjectGroupTest, TestObjectGroupFromJson)
{
    std::vector<std::unique_ptr<TiledTileset>> tilesets;
    TiledObjectGroup objectGroup{kTestObjects, 64, 64, tilesets};

    auto const& objects = objectGroup.objects();
    ASSERT_EQ(3, objects.size());

    auto const& object = objects.find("1");
    ASSERT_NE(objects.end(), object);

    auto const& object2 = objects.find("2");
    ASSERT_NE(objects.end(), object);

    auto const& object3 = objects.find("3");
    ASSERT_NE(objects.end(), object);

    auto nonConstObjects = objectGroup.objects();
}

TEST(TileOBjectGroupTest, TestFindObjectByName)
{
    std::vector<std::unique_ptr<TiledTileset>> tilesets;
    const int dummyMapWidth = 64;
    const int dummyMapHeight = 320;
    TiledObjectGroup objectGroup{kTestObjects, dummyMapWidth, dummyMapHeight, tilesets};

    auto maybeObject = objectGroup.objectByName("superobject");
    ASSERT_TRUE(maybeObject.has_value());
    auto object = maybeObject.value();
    ASSERT_EQ(object.class_, "superclass");
    ASSERT_EQ(object.name, "superobject");
    ASSERT_EQ(object.visible, true);
    ASSERT_EQ(object.width, 150.0);
    ASSERT_EQ(object.height, 120.0);
    ASSERT_EQ(object.x, 103.2);
    ASSERT_EQ(object.y, 200.0);

    auto maybeObject2 = objectGroup.objectByName("superobject2");
    ASSERT_TRUE(maybeObject2.has_value());
    auto object2 = maybeObject2.value();
    ASSERT_EQ(object2.class_, "superclass");
    ASSERT_EQ(object2.name, "superobject2");
    ASSERT_EQ(object2.visible, true);
    ASSERT_EQ(object2.width, 150.0);
    ASSERT_EQ(object2.height, 120.0);
    ASSERT_EQ(object2.x, 203.2);
    ASSERT_EQ(object2.y, 155.6);

    auto maybeObject3 = objectGroup.objectByName("sadsubobject");
    ASSERT_TRUE(maybeObject3.has_value());
    auto object3 = maybeObject3.value();
    ASSERT_EQ(object3.class_, "subclass");
    ASSERT_EQ(object3.name, "sadsubobject");
    ASSERT_EQ(object3.visible, true);
    ASSERT_EQ(object3.width, 80.0);
    ASSERT_EQ(object3.height, 100.0);
    ASSERT_EQ(object3.x, 10.0);
    ASSERT_EQ(object3.y, 130.0);

    // test object not found
    auto maybeObject4 = objectGroup.objectByName("notfound");
    ASSERT_FALSE(maybeObject4.has_value());
}

}  // namespace CapEngine::testing

#include "tiledutils.h"
#include <boost/format/exceptions.hpp>
#include <memory>
#include "collision.h"
#include "tiledobjectgroup.h"
#include "locator.h"

namespace CapEngine {

namespace {

constexpr std::string_view kEventClass{"event"};

}

TiledMapObjectEvent::TiledMapObjectEvent(CapEngine::TiledObjectGroup::Object in_object) : m_object(std::move(in_object))
{
}

std::vector<std::unique_ptr<GameEvent>> getTiledMapEvents(const TiledMap& in_map, const Rectangle& in_rect)
{
    std::vector<std::unique_ptr<GameEvent>> events;
    // for all object groups
    for (auto&& objectGroup : in_map.objectGroups()) {
        // for all objects
        for ([[maybe_unused]] auto&& [_, object] : objectGroup.objects()) {
            CollisionType collision = detectMBRCollision(in_rect, object.rect());
            if (collision == COLLISION_NONE) {
                continue;
            }

            if (object.class_ != kEventClass) {
                continue;
            }

            events.emplace_back(std::make_unique<TiledMapObjectEvent>(object));
        }
    }

    return events;
}

void publishTiledMapEvents(const TiledMap& in_map, const Rectangle& in_rect)
{
    for (auto&& event : getTiledMapEvents(in_map, in_rect)) {
        CapEngine::Locator::getEventSubscriber().m_gameEventSignal(*event);
    }
}

}  // namespace CapEngine

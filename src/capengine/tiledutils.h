#ifndef CAPENGINE_TILEDUTILS_H
#define CAPENGINE_TILEDUTILS_H

#include <memory>
#include "gameevent.h"
#include "tiledmap.h"
#include "tiledobjectgroup.h"

namespace CapEngine {

struct TiledMapObjectEvent : public GameEvent {
    TiledMapObjectEvent(TiledObjectGroup::Object in_object);

    [[nodiscard]] std::string type() const override
    {
        return "MapEvent";
    };

    TiledObjectGroup::Object m_object;
};

void publishTiledMapEvents(const TiledMap& in_map, const Rectangle& in_rect);
std::vector<std::unique_ptr<GameEvent>> getTiledMapEvents(const TiledMap& in_map, const Rectangle& in_rect);

}  // namespace CapEngine

#endif /* CAPENGINE_TILEDUTILS_H */

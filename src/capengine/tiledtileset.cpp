#include "tiledtileset.h"

#include <boost/throw_exception.hpp>
#include <fstream>
#include <optional>
#include <utility>

#include "CapEngineException.h"
#include "VideoManager.h"
#include "captypes.h"
#include "collision.h"
#include "locator.h"
#include "logging.h"

namespace CapEngine {

TiledTileset::TiledTileset(std::string in_name, const jsoncons::json& in_data, int in_firstGid,
                           std::optional<std::filesystem::path> in_path)
    : m_name(std::move(in_name)), m_path(std::move(in_path)), m_firstGid(in_firstGid), m_texture(getNullTexturePtr())
{
    if (m_path) {
        m_image = m_path->parent_path() / in_data["image"].as<std::string>();
    }
    else {
        m_image = in_data["image"].as<std::string>();
    }

    m_imageHeight = in_data["imageheight"].as<int>();
    m_imageWidth = in_data["imagewidth"].as<int>();
    m_tileWidth = in_data["tilewidth"].as<int>();
    m_tileHeight = in_data["tileheight"].as<int>();

    if (in_data.contains("tileoffset")) {
        BOOST_THROW_EXCEPTION(CapEngineException("\"tileoffset\" property not yet supported."));
    }

    if (in_data.contains("grid")) {
        BOOST_THROW_EXCEPTION(CapEngineException("\"grid\" property not yet supported."));
    }

    if (in_data.contains("tiles")) {
        for (auto&& tile : in_data["tiles"].array_range()) {
            auto gid = tile["id"].as<unsigned int>();
            std::map<std::string, Tile::PropertyValue> properties;
            if (tile.contains("properties")) {
                for (auto&& property : tile["properties"].array_range()) {
                    auto type = property["type"].as<std::string>();
                    if (type == "bool") {
                        properties.emplace(property["name"].as<std::string>(),
                                           Tile::PropertyValue{property["value"].as<bool>()});
                    }
                    else {
                        BOOST_LOG_SEV(CapEngine::log, boost::log::trivial::debug)
                            << "Unhandled tile property type '" << type << "'";
                    }
                }
            }
            m_tiles.emplace(gid, Tile{gid, properties});
        }
    }
}

TiledTileset TiledTileset::create(std::string in_name, std::filesystem::path in_path, int in_firstGid)
{
    std::ifstream f{in_path};
    auto json = jsoncons::json::parse(f);
    return TiledTileset(std::move(in_name), json, in_firstGid, in_path);
}

const std::string& TiledTileset::image() const
{
    return m_image;
}

const std::string& TiledTileset::name() const
{
    return m_name;
}

unsigned int TiledTileset::firstGid() const
{
    return m_firstGid;
}

int TiledTileset::imageWidth() const
{
    return m_imageWidth;
}
int TiledTileset::imageHeight() const
{
    return m_imageHeight;
}
int TiledTileset::tileWidth() const
{
    return m_tileWidth;
}
int TiledTileset::tileHeight() const
{
    return m_tileHeight;
}

void TiledTileset::loadTexture()
{
    m_texture = CapEngine::Locator::videoManager->loadImagePtr(m_image);
}

std::optional<Texture*> TiledTileset::texture()
{
    if (!m_texture) {
        this->loadTexture();
    }
    return m_texture.get();
}

Rectangle TiledTileset::tileRect(unsigned int in_tileId) const
{
    unsigned int xTile = in_tileId % (this->imageWidth() / this->tileWidth());
    unsigned int yTile = in_tileId / (this->imageWidth() / this->tileWidth());

    return Rectangle{static_cast<double>(xTile * this->tileWidth()), static_cast<double>(yTile * this->tileHeight()),
                     static_cast<double>(this->tileWidth()), static_cast<double>(this->tileHeight())};
}

void TiledTileset::drawTile(uint32_t in_gid, Texture* io_texture, int in_x, int in_y, std::optional<int> in_destWidth,
                            std::optional<int> in_destHeight)
{
    if (m_firstGid > in_gid) {
        CAP_THROW(CapEngineException{"Global Tiled id does not exist in this tileset: " + std::to_string(in_gid)});
    }

    int tileId = static_cast<int>(in_gid) - m_firstGid;
    int xTile = tileId % (m_imageWidth / m_tileWidth);
    int yTile = tileId / (m_imageWidth / m_tileWidth);

    // get the tile from the tileset
    if (!m_texture) {
        this->loadTexture();
    }
    assert(m_texture != nullptr);

    SDL_Rect srcRect{xTile * m_tileWidth, yTile * m_tileHeight, m_tileWidth, m_tileHeight};
    SDL_Rect dstRect{in_x, in_y, in_destWidth.has_value() ? *in_destWidth : m_tileWidth,
                     in_destHeight.has_value() ? *in_destHeight : m_tileHeight};
    Locator::getVideoManager().drawTexture(io_texture, m_texture.get(), dstRect, srcRect);
}

const std::map<unsigned int, TiledTileset::Tile>& TiledTileset::tiles() const
{
    return m_tiles;
}

}  // namespace CapEngine

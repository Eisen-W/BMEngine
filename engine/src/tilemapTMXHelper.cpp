#include "constants.hpp"
#include "raylib.h"
#include "tilemap.hpp"
#include <cstdio>

// HELPER FUNCTIONS

// new helper functions for tmx
const TMXObjectGroup* Tilemap::getObjectGroup(const std::string& name) const
{
    for(auto& g : objectGroups)
    {
        if(g.name == name) return &g;
    }
    return nullptr;
}

std::string Tilemap::tsxToTexurePath(const std::string& tsxPath, 
    const std::string& prefix, const std::string& format
)
{
    size_t slash = tsxPath.find_last_of("/\\");
    std::string filename = (slash == std::string::npos) ? tsxPath : tsxPath.substr(slash + 1);

    //strip extension
    size_t dot = filename.find_last_of('.');
    if(dot != std::string::npos) filename = filename.substr(0, dot);

    return prefix + filename + '.' + format;
}

MapType Tilemap::resolveMapType(const std::string& name)
{
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if(lower.find("collision") != std::string::npos) return MapType::COLLISION;
    if(lower.find("object") != std::string::npos) return MapType::OBJECT;
    if(lower.find("visual") != std::string::npos) return MapType::VISUAL;
    return MapType::VISUAL;
}

// ========================================================================
// old helper functions carried over from old tilemap

TMap& Tilemap::getMap(const MapType id)
{
  return maps.at(id).data;
}

TileLayer& Tilemap::getTileLayer(MapType mtype, Layer layer)
{
  return maps.at(mtype).data.at(layer);
}

void Tilemap::updateCache(int x, int y, Layer layer, MapType mtype)
{
  if(tilesets.empty()) return;

  // Remove existing entry at this world pos
  auto& tiles = drawCache[layer];

  tiles.erase(
    std::remove_if(tiles.begin(), tiles.end(), 
      [&](const TileInstance& t)
          {
            return t.pos.x == static_cast<float>(x * TILE_SIZE) &&
                    t.pos.y == static_cast<float>(y * TILE_SIZE);
          }),
          tiles.end()
  );

  // look up tile id
  auto& layers = getMap(mtype);
  auto it = layers.find(layer);
  if(it == layers.end()) { printf("layer not found\n"); return; }
  
  const int localID = it->second[y][x];
  if(localID < 0) {return;}

  // build new instance
  int tsIdx = 0;

  TileInstance tile;
  tile.tilesetIndex = tsIdx;

  tile.src = Rectangle{
    static_cast<float>((localID % tilesets[tsIdx].tilesPerRow) * TILE_SIZE),
    static_cast<float>((localID / tilesets[tsIdx].tilesPerRow) * TILE_SIZE),
    static_cast<float>(TILE_SIZE),
    static_cast<float>(TILE_SIZE)
  };

  tile.pos = {static_cast<float>(x * TILE_SIZE),
              static_cast<float>(y * TILE_SIZE)
  };

  tiles.push_back(tile);
}

void Tilemap::destroyTile(int x, int y, Layer layer, MapType mtype)
{
  if(x < 0 || y < 0 || x >= mapWidth || y >= mapHeight) {return;}

  auto& layers = getMap(mtype);

  auto it = layers.find(layer);
  if(it == layers.end())
  {
    printf("layer not found for maptype\n");
    return;
  }

  auto& currentLayer = it->second;

  if(currentLayer[y][x] == -1) {return;}
  currentLayer[y][x] = -1;
  updateCache(x, y, layer, mtype);
}

void Tilemap::setTile(int x, int y, int spriteVal, Layer layer, MapType mtype)
{
  if(x < 0 || y < 0 || x >= mapWidth || y >= mapHeight) {return;}

  auto& layers = getMap(mtype);

  auto it = layers.find(layer);
  if(it == layers.end())
  {
    printf("layer not found for maptype\n");
    return;
  }

  auto& currentLayer = it->second;

  if(currentLayer[y][x] == spriteVal) {return;}
  currentLayer[y][x] = spriteVal;
  updateCache(x, y, layer, mtype);
}
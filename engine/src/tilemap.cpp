#include "tilemap.hpp"
#include "constants.hpp"

#include "engine.hpp"
#include "engine_constants.hpp"
#include "raylib.h"
#include <algorithm>
#include <cstring>
#include <vector>

//HELPERS =============================
TMap& Tilemap::getMap(const MapType id)
{
  return maps.at(id).data;
}

TileLayer& Tilemap::getTileLayer(MapType mtype, Layer layer)
{
  return maps.at(mtype).data.at(layer);
}
//=======================================

void Tilemap::LoadFiles(std::vector<MapLoad> files, std::string TsPath, int width, int height)
{
  mapWidth = width;
  mapHeight = height;
  tilesetPath = TsPath;
  Texture2D &tileset = BME.AM.getTexture(tilesetPath);
  tilesPerRow = tileset.width / TILE_SIZE;
  
  for(auto& file : files)
  {
    FILE *f = fopen(file.path.c_str(), "r");
    if(!f) { printf("failed to open file: %s", file.path.c_str()); return; }
  
    TileLayer tl(mapHeight, std::vector<int>(mapWidth));
    for(int y = 0; y < mapHeight; y++){
      for(int x = 0; x < mapWidth; x++){
        fscanf(f, "%d", &tl[y][x]);
        fgetc(f);
      }
    }

    maps[file.id].data[file.layer] = std::move(tl);
    fclose(f);
  }
  buildDrawCache();
}

/*
void Tilemap::LoadTMX(std::string tmxPath, std::string mapID)
{
  tinyxml2::XMLDocument doc;
  doc.LoadFile(tmxPath.c_str());

  tinyxml2::XMLElement* map = doc.FirstChildElement("map");
  mapWidth = map->IntAttribute("width");
  mapHeight = map->IntAttribute("height");

  int layerIndex = 0;

  for(tinyxml2::XMLElement* child = map->FirstChildElement(); child; child = child->NextSiblingElement())
  {
    if(strcmp(child->Name(), "tileset") == 0)
    {
      // store first gid
    }
    else if(strcmp(child->Name(), "layer") == 0)
    {
      tinyxml2::XMLElement* data = child->FirstChildElement("data");
      const char* csv = data->GetText();

      TileLayer tl(mapHeight, std::vector<int>(mapWidth));

      int x = 0, y = 0;
      const char* cur = csv;
      while(*cur && y < mapHeight)
      {
        while(*cur == '\n' || *cur == '\r'|| *cur == ' ') cur++;
        if(!*cur) break;

        int id = 0;
        while(*cur >= '0')
      }
    }
  }

}
*/

//===========================================================================================
void Tilemap::buildDrawCache()
{
  drawCache.clear();

  for(auto& [MapType, entry] : maps)
  {
    for(auto& [layer, tileLayer] : entry.data)
    {
      for(int y = 0; y < mapHeight; y++)
      {
        for(int x = 0; x < mapWidth; x++)
        {
          int id = tileLayer[y][x];
          if(id < 0) continue;

          TileInstance tile;
          tile.src = {(float)((id % tilesPerRow) * TILE_SIZE),
                      (float)((id / tilesPerRow) * TILE_SIZE),
                      (float)TILE_SIZE, (float)TILE_SIZE
                    };
          
          tile.pos = {(float)(x * TILE_SIZE), (float)(y * TILE_SIZE)};
          drawCache[layer].push_back(tile);

        }
      }
    }
  }
}

void Tilemap::Draw(Renderer& r) {
  Texture2D &tilesetTexture = BME.AM.getTexture(tilesetPath);
  for(auto& [layer, tiles] : drawCache)
  {
    for(auto& tile : tiles)
    {
      r.SubmitTexture(tilesetTexture, tile.src, tile.pos, layer);
    }
  }
}

//====================================================================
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

void Tilemap::updateCache(int x, int y, Layer layer, MapType mtype)
{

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
  if(it == layers.end()) {return;}
  
  const int id = it->second[y][x];
  if(id < 0) {return;}

  // build new instance
  TileInstance tile;

  tile.src = {
    static_cast<float>((id % tilesPerRow) * TILE_SIZE),
    static_cast<float>((id / tilesPerRow) * TILE_SIZE),
    static_cast<float>(TILE_SIZE),
    static_cast<float>(TILE_SIZE)
  };

  tile.pos = {static_cast<float>(x * TILE_SIZE),
              static_cast<float>(y * TILE_SIZE)
  };

  tiles.push_back(tile);
}
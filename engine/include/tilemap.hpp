#pragma once
#include "constants.hpp"
#include "engine_constants.hpp"
#include "renderer.hpp"
#include <map>
#include <raylib.h>
#include <string>
#include <vector>

struct MapEntry{
    TMap data;
};


struct MapLoad{
    std::string path;
    MapType id;
    Layer layer;
};

struct TileInstance{
    Rectangle src;
    Vector2 pos;
};

// TMX ===================================================
struct TMXObject
{
    int id;
    std::string name;
    float x, y, width, height;
    std::vector<Vector2> polygon;
    bool isPolygon() const { return !polygon.empty(); }
};

struct TMXObjectGroup
{
    std::string name;
    std::vector<TMXObject> objects;
};
// ==================================================

class Tilemap{
    public:
    // Old Load function removed
    void LoadFiles(std::vector<MapLoad> files, std::string TsPath, int width, int height);
    void LoadTMX(const std::string& tmxPath);
    void Draw(Renderer& r);
    void buildDrawCache();

    //HELPERS
    TMap& getMap(const MapType id);
    TileLayer& getTileLayer(MapType mtype, Layer layer);

    void destroyTile(int x, int y, Layer layer, MapType mtype = MapType::COLLISION);
    void setTile(int x, int y, int spriteVal, Layer layer, MapType mtype);
    void updateCache(int x, int y, Layer layer, MapType mtype);

    int getMapWidth() const { return mapWidth; }
    int getMapHeight() const { return mapHeight; }

    std::map<MapType, MapEntry> maps;
    std::map<Layer, std::vector<TileInstance>> drawCache;


    std::map<Layer, TMap> drawableLayers;

    private:
    std::string tilesetPath;

    int mapWidth = 0;
    int mapHeight = 0;
    int tilesPerRow = 0;
};
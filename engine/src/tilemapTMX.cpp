#include "constants.hpp"
#include "engine.hpp"
#include "engine_constants.hpp"
#include "raylib.h"
#include "tilemap.hpp"
#include "tinyxml2.h"
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

/**     @see LoadTMX
        @see buildTMXDrawCache
        @see DrawTMX
*/

// LOAD TMX
void Tilemap::LoadTMX(const std::string& tmxPath, const std::string& texPathPrefix, 
    Layer visualLayer)
{
    visualLayer_ = visualLayer;

    tinyxml2::XMLDocument doc;
    if(doc.LoadFile(tmxPath.c_str()) != tinyxml2::XML_SUCCESS)
    {
        printf("Failed to load tmx: %s", tmxPath.c_str());
        return;
    }

    auto* mapE1 = doc.FirstChildElement("map");
    if(!mapE1) return;

    mapWidth = mapE1->IntAttribute("width");
    mapHeight = mapE1->IntAttribute("height");

    tilesets.clear();

    for(auto* ts = mapE1->FirstChildElement("tileset"); ts; 
        ts = ts->NextSiblingElement("tileset")
    )
    {
        TilesetEntry entry;
        int firstgid = ts->IntAttribute("firstgid");
        entry.firstgid = ts->IntAttribute("firstgid");
        entry.texturePath = tsxToTexurePath(ts->Attribute("source"), texPathPrefix);
        Texture2D& tex = BME.AM.getTexture(entry.texturePath);
        entry.tilesPerRow = tex.width / TILE_SIZE;
        tilesets.push_back(entry);
    }

    // new sort
    std::vector<int> sortedOrder(tilesets.size());
    for(int i = 0; i < (int)tilesets.size(); i++) sortedOrder[i] = i;

    std::sort(sortedOrder.begin(), sortedOrder.end(),
        [&](int a, int b)
        {
            return tilesets[a].firstgid > tilesets[b].firstgid;
        }
    );

    auto remapGID = [&](int gid) -> std::pair<int, int>
    {
        if(gid <= 0) return {-1, -1};
        for(int idx : sortedOrder)
        {
            if(gid >= tilesets[idx].firstgid)
            {
                return {gid - tilesets[idx].firstgid, idx};
            }
        }
        return {-1, -1};
    };

    // tile layers; visual and collision
    maps.clear();
    for(auto* layerE1 = mapE1->FirstChildElement("layer"); layerE1; 
        layerE1 = layerE1->NextSiblingElement("layer")
    )
    {
        std::string name = layerE1->Attribute("name");


        // safety test =======================================
        MapType mtype = resolveMapType(name);
        Layer layer;

        if(mtype == MapType::VISUAL) layer = visualLayer;
        else layer = Layer::COLLIDABLES;
        // ===================================================

        auto* dataE1 = layerE1->FirstChildElement("data");
        if(!dataE1) continue;
        const char* csv = dataE1->GetText();
        if(!csv) continue;

        // parse tile layer
        TileLayer tl(mapHeight, std::vector<TileCell>(mapWidth)); // default {-1,-1} per cell
        int x = 0, y = 0;
        const char* p = csv;

        while(*p && y < mapHeight)
        {
            while(*p == '\n' || *p == '\r' || *p == ' ') p++;
            if(!*p) break;

            int gid = 0;
            while(*p >= '0' && *p <= '9') gid = gid * 10 + (*p++ - '0');

            auto [localID, TsxIdx] = remapGID(gid);
            tl[y][x] = {localID, TsxIdx};

            x++;
            if(x >= mapWidth) { x = 0; y++; }
            while(*p == ',' || *p == '\n' || *p == '\r') p++;
        }

        maps[mtype].data[layer] = std::move(tl);
    }

    // object groups

    objectGroups.clear();
    for(auto* groupE1 = mapE1->FirstChildElement("objectgroup"); groupE1;
        groupE1 = groupE1->NextSiblingElement("objectgroup")       
    )
    {
        TMXObjectGroup group;
        group.name = groupE1->Attribute("name");

        for(auto* objE1 = groupE1->FirstChildElement("object"); objE1;
            objE1 = objE1->NextSiblingElement("object")
        )
        {
            TMXObject obj;
            obj.id      = objE1->IntAttribute("id");
            obj.name    = objE1->Attribute("name", "");
            obj.x       = objE1->FloatAttribute("x");
            obj.y       = objE1->FloatAttribute("y");
            obj.width   = objE1->FloatAttribute("width", 0);
            obj.height  = objE1->FloatAttribute("height", 0);

            auto* polyE1 = objE1->FirstChildElement("polygon");

            if(polyE1)
            {
                const char* points = polyE1->Attribute("points");
                if(points)
                {
                    std::istringstream ss(points);
                    std::string token;
                    while(ss >> token)
                    {
                        size_t comma = token.find(',');
                        if(comma == std::string::npos) continue;
                        float px = std::stof(token.substr(0, comma));
                        float py = std::stof(token.substr(comma + 1));
                        obj.polygon.push_back({obj.x + px, obj.y + py});
                    }
                }
            }

            group.objects.push_back(obj);

        }

        objectGroups.push_back(group);
    }

    buildTMXDrawCache();
}

void Tilemap::buildTMXDrawCache()
{
    drawCache.clear();

    for(auto& [MapType, entry] : maps)
    {
        if(MapType != MapType::VISUAL) continue;

        for(auto& [layer, tileLayer] : entry.data)
        {
            if(layer == Layer::COLLIDABLES) continue;

            for(int y = 0; y < mapHeight; y++)
            {
                for(int x = 0; x < mapWidth; x++)
                {
                    TileCell cell = tileLayer[y][x];
                    if(cell.localID < 0) continue;

                    int tsIdx = cell.tsxIDX;

                    TileInstance tile;
                    tile.tilesetIndex = tsIdx;

                    tile.src = {
                        (float)((cell.localID % tilesets[tsIdx].tilesPerRow) * TILE_SIZE),
                        (float)((cell.localID / tilesets[tsIdx].tilesPerRow) * TILE_SIZE),
                        (float)TILE_SIZE, (float)TILE_SIZE
                    };
                    
                    tile.pos = {(float)(x * TILE_SIZE), (float)(y * TILE_SIZE)};
                    drawCache[layer].push_back(tile);
                }
            }
        }
    }
}

void Tilemap::DrawTMX(Renderer& r)
{
    for(auto& [layer, tiles] : drawCache)
    {
        for(auto& tile : tiles)
        {
            Texture2D& tex = BME.AM.getTexture(tilesets[tile.tilesetIndex].texturePath);
            r.SubmitTexture(tex, tile.src, tile.pos, layer);
        }
    }
}
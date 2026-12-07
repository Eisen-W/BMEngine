#include "constants.hpp"
#include "engine.hpp"
#include "engine_constants.hpp"
#include "raylib.h"
#include "tilemap.hpp"
#include "tinyxml2.h"
#include <algorithm>
#include <cctype>
#include <utility>
#include <vector>

// HELPERS ===========================================================================
const TMXObjectGroup* Tilemap::getObjectGroup(const std::string& name) const
{
    for(auto& g : objectGroups)
    {
        if(g.name == name) return &g;
    }
    return nullptr;
}

std::string tsxToTexurePath(const std::string& tsxPath, const std::string& prefix, const std::string& format)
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
    return MapType::VISUAL;
}

// ================================================================================================================

// LOAD TMX
void Tilemap::LoadTMX(const std::string& tmxPath, const std::string& texPathPrefix, const Layer& visualLayer)
{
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
        entry.texturePath = tsxToTexurePath(ts->Attribute("source"), texPathPrefix);
        Texture2D& tex = BME.AM.getTexture(entry.texturePath);
        entry.tilesPerRow = tex.width / TILE_SIZE;
        tilesets.push_back(entry);
    }

    // sort descending to find which tileset gid belongs to
    std::sort(tilesets.begin(), tilesets.end(),
        [](const TilesetEntry& a, const TilesetEntry& b)
        {
            return a.firstgid > b.firstgid;
        }
    );

    auto remapGID = [&](int gid) -> std::pair<int, int>
    {
        if(gid <= 0) return {-1, -1};
        for(int i = 0; i < (int)tilesets.size(); i++)
        {
            if(gid >= tilesets[i].firstgid)
            {
                return {gid - tilesets[i].firstgid, i};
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
        else layer = Layer::BACKGROUND;
        // ===================================================

        auto* dataE1 = layerE1->FirstChildElement("data");
        if(!dataE1) continue;
        const char* csv = dataE1->GetText();
        if(!csv) continue;

        TileLayer tl(mapHeight, std::vector<int>(mapWidth, -1));
        int x = 0, y = 0;
        const char* p = csv;

        while(*p && y < mapHeight)
        {
            while(*p == '\n' || *p == 'r' || *p == ' ') p++;
            if(!*p) break;

            int gid = 0;
            while(*p >= '0' && *p <= '9') gid = gid * 10 + (*p++ - '0');

            auto [localID, TsxIdx] = remapGID(gid);
            tl[x][y] = localID;

            x++;
            if(x >= mapWidth) { x = 0; y++; }
            while(*p == ',' || *p == '\n' || *p == '\r') p++;
        }

        maps[mtype].data[layer] = std::move(tl);
    }

    // object groups
}


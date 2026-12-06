#include "engine.hpp"
#include "raylib.h"
#include "tilemap.hpp"
#include "tinyxml2.h"
#include <algorithm>
#include <utility>
#include <vector>

void Tilemap::LoadTMX(const std::string& tmxPath, const std::string& texPathPrefix, const Layer&)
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

    // get first gid per tileset
    std::vector<std::pair<int, int>> tilesets; // {firstgid, source index}

    for(auto* ts = mapE1->FirstChildElement("tileset"); ts; 
        ts = ts->NextSiblingElement("tileset")
    )
    {
        TilesetEntry entry;
        int firstgid = ts->IntAttribute("firstgid");
        entry.texturePath = tsxToTexurePath(ts->Attribute("source"), texPathPrefix);
        Texture2D& tex = BME.AM.getTexture(entry.texturePath);
    }

    // sort descending to find which tileset gid belongs to
    std::sort(tilesets.begin(), tilesets.end(),
        [](auto& a, auto& b)
        {
            return a.first > b.first;
        }
    );

    auto remapGID = [&](int gid) -> int
    {
        if(gid <= 0) return -1;
        for(auto& [firstgid, idx] : tilesets)
        {
            if(gid >= firstgid) return gid - firstgid;
        }
        return gid - 1;
    };

    // tile layers
    for(auto* layerE1 = mapE1->FirstChildElement("layer"); layerE1; 
        layerE1 = layerE1->NextSiblingElement("layer")
    )
    {
        std::string name = layerE1->Attribute("name");
    }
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
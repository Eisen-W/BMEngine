#pragma once
#include "constants.hpp"
#include <map>
#include <string>
#include <utility>
#include <vector>

// DO NOT TOUCH UNLESS YOU ABSOLUTELY HAVE TO ===========
struct TileCell
{
    int localID = -1;
    int tsxIDX = -1;
};
using TileLayer = std::vector<std::vector<TileCell>>;

using TMap = std::map<Layer, TileLayer>;
using FilePaths = std::vector<std::string>;
using LayeredFilePaths = std::vector<std::pair<std::string, Layer>>;

enum struct MapType{ COLLISION, VISUAL, OBJECT,};

// ======================================================

enum struct Direction { UP, DOWN, LEFT, RIGHT };
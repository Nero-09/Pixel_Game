#pragma once

#include <raylib.h>
#include <vector>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

struct TileSheet {
    int firstgid;
    int columns;
    int tilecount;
    Texture2D texture;
};

void loadMap(
    json &mapFile,
    std::vector<TileSheet> &tilesheets,
    int &mapWidth,
    int &mapHeight
);

void drawTileLayer(
    const json &map,
    const std::string& tileName,
    int mapWidth,
    std::vector<TileSheet> &tilesheets
);


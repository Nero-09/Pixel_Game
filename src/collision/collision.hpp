#pragma once

#include <raylib.h>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
#include <vector>

#include<iostream>

bool hitsSolid(Rectangle box, const std::vector<Rectangle> &solids);
std::vector<Rectangle> getCollisionRects(const json &map);
#pragma once

#include <raylib.h>
#include <iostream>
#include <vector>

#include <nlohmann/json.hpp>
using json = nlohmann::json;



struct PondAnimation {
    std::vector<Vector2> pondPosition;
    Texture2D pondTexture;
    Rectangle pondRec;

    int framesCounter;
    int framSpeed;
    int currentPondFrame;

};

void loadAnimationTexture(PondAnimation &pondAnimation, json &map);
void runPondAnimation(PondAnimation &pondAnimation);
void drawPond(PondAnimation &pondAnimation);
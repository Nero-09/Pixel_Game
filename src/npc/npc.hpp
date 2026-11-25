#pragma once

#include <raylib.h>
#include <vector>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

struct Npc
{
    Vector2 npcPosition;
    Texture2D npcWizardTexture;



    Rectangle npcWizardRec;

    int framesCounter;
    int frameSpeed;
    int currentIdleFrame;
};

// std::vector<Rectangle> getNpcRec(Npc &npc, const json &map);
void loadNpcTexture(Npc &npc);
 void runNpcWizardAnimation(Npc &npc, const json &map);
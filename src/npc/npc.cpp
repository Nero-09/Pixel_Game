#include  "npc.hpp"
#include <iostream>

void loadNpcTexture(Npc &npc){
    // npc.npcWizardTexture = LoadTexture("./assets/Pixel Crawler/Entities/Npc's/Wizzard/Idle/-Sheet.png");
    // npc.npcWizardTexture = LoadTexture("./assets/custom/Male Character.png");
    // npc.npcWizardTexture = LoadTexture("./assets/Village/pngs/mainCharacter.png");
    npc.npcWizardTexture = LoadTexture("./assets/Village/pngs/achilles_idle.png");
    // npc.npcWizardTexture = LoadTexture("./assets/Village/pngs/chibi.png");
    npc.framesCounter = 0;
    npc.frameSpeed = 5;
    npc.currentIdleFrame = 0;

    npc.npcWizardRec = {
        0.0f,
        0.0f,
        (float)npc.npcWizardTexture.width / 4,
        (float)npc.npcWizardTexture.height
    };    

}

void runNpcWizardAnimation(Npc &npc, const json &map){
    
//    for (const auto& layer : map["layers"]) {
//     std::string layerName = layer.value("name", "Objects Not Found");

//         if (layerName == "Npc" && layer.contains("objects")) {
//             for (const auto& obj : layer["objects"]) {
//                 float x = obj.value("x", 0.0f);
//                 float y = obj.value("y", 0.0f);
        

//                 npc.npcPosition = {x, y};
//             }
//         }
//     }    

    npc.framesCounter++;

    if(npc.framesCounter >= (60 / npc.frameSpeed)){
        npc.framesCounter = 0;
        npc.currentIdleFrame++;

        if(npc.currentIdleFrame > 3)
        npc.currentIdleFrame = 0;

        npc.npcWizardRec.x = (float)npc.currentIdleFrame * npc.npcWizardRec.width;
    }

}
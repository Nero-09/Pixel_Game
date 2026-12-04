#include "./animation.hpp"
#include <iostream>

void loadAnimationTexture(PondAnimation &pondAnimation, json &map){

    pondAnimation.pondTexture = LoadTexture("./assets/Village/pngs/environmentAnimation/pond.png");


    for(const auto &layer: map["layers"]){
        std::string layerName = layer.value("name", "layer not found");
        if(layerName == "Pond Objects" && layer.contains("objects")){
            for(const auto obj: layer["objects"]){
                
                float x = obj.value("x", 0.0f);
                float y = obj.value("y", 0.0f);
                float id = obj.value("id", 0.0f );

                pondAnimation.pondPosition.push_back({x, y});
                
            }
        }
    }


    pondAnimation.framesCounter = 0;
    pondAnimation.framSpeed = 5;
    pondAnimation.currentPondFrame = 0;

    pondAnimation.pondRec = { 0, 0, (float)pondAnimation.pondTexture.width / 8, (float)pondAnimation.pondTexture.height};



}

void runPondAnimation(PondAnimation &pondAnimation){
    pondAnimation.framesCounter ++;
    
    if(pondAnimation.framesCounter >= (60 / pondAnimation.framSpeed)){
        pondAnimation.framesCounter = 0;
        pondAnimation.currentPondFrame++;

        if(pondAnimation.currentPondFrame > 7)
        pondAnimation.currentPondFrame = 0;

        pondAnimation.pondRec.x = (float)pondAnimation.currentPondFrame * pondAnimation.pondRec.width;

    }
}

void drawPond(PondAnimation &pondAnimation){
    

    for(const auto &pos: pondAnimation.pondPosition){
        // DrawTextureRec(pondAnimation.pondTexture, pondAnimation.pondRec, pos, WHITE);
        DrawTextureRec(pondAnimation.pondTexture, pondAnimation.pondRec,{544, 320}, WHITE);
    }
    
}
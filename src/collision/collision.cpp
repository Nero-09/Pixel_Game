#include "collision.hpp"

std::vector<Rectangle>getCollisionRects(const json &map){

    std::vector<Rectangle>solids;

    int mapWidth = map.value("width", 0);
    int tileSize = map.value("tilewidth", 16);

    for(const auto &layer: map["layers"]){
        std::string layerName = layer.value("name", "Unknown Collision");

        if(layerName == "Collision"){
            const auto& data = layer["data"];
            // std::cout << "Collision: " << data.size() << "\n";


            for(size_t i = 0; i < data.size(); i++){

                // Skip the empty squares
                if(data[i].get<unsigned int>() == 0) continue;

                int column = i % mapWidth;
                int row = i / mapWidth;

                solids.push_back({
                    (float)(column * tileSize),
                    (float)(row * tileSize),
                    (float)tileSize,
                    (float)tileSize
                 });
            }
            

        }
        
    }

    return solids;

}

bool hitsSolid(Rectangle box, const std::vector<Rectangle> &solids){
    for(const Rectangle &solid : solids){
        if(CheckCollisionRecs(box, solid)) 
        return true;
    }
    return false;
}
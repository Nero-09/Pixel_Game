#include "tileMap.hpp"

void loadMap(json &mapFile, std::vector<TileSheet> &tilesheets, int &mapWidth, int &mapHeight){

    // Get the exported json/tmj map
    // std::ifstream file("./assets/beta-map.tmj");
    std::ifstream file("./assets/Village/village.tmj");

    if(!file.is_open()){
        TraceLog(LOG_ERROR, "Json/Tmj File not Found");
        CloseWindow();
    }

    // Parse the JSON file.
    // The false argument prevents parsing errors from immediately throwing.
    mapFile = json::parse(file, nullptr, false);


    if(mapFile.is_discarded()){
        if(mapFile.is_discarded()){
            TraceLog(LOG_INFO, "Invalid JSON/.tmj file");
            CloseWindow();
        }
    }


    for(const auto mapRender: mapFile["tilesets"]){
        
        // Read TileSets from the json
        int firstgid =  mapRender.value("firstgid", -1);
        int columns = mapRender.value("columns", -1);
        int tilecount = mapRender.value("tilecount", -1);

        // Build the image from json file
        // Example: path/to/file
        
        std::string imagePath = "./assets/Village/";
        std::string image = imagePath + mapRender.value("image", "error in loading image");

        // Load the tilesheet image into GPU memory
        Texture2D texture = LoadTexture(image.c_str());

        if(texture.id == 0){
            TraceLog(LOG_ERROR, "Could Not Load The Texture");

            for(const TileSheet& sheet: tilesheets){
                UnloadTexture(sheet.texture);
            }

            CloseWindow();
            // Need something here that tells program to stop the program because texture is not loaded 
        }

        // Create a TileSheet object and store its information
        TileSheet tileSheetCard;
        tileSheetCard.firstgid = firstgid;
        tileSheetCard.columns = columns;
        tileSheetCard.tilecount = tilecount;
        tileSheetCard.texture = texture;

        // Push and store the information into the vectore
        tilesheets.push_back(tileSheetCard);

        // Get Map Dimension
        // These are the number of tiles, NOT pixel dimensions.
        
        mapWidth = mapFile.value("width", -1);
        mapHeight = mapFile.value("height", -1);
    }
}


// A map can use multiple tileshee Each tilesheet has its own
// range of global tile IDs (GIDs).

// firstgid  = first global ID belonging to this tilesheet
// columns   = number of tiles horizontally in the tilesheet
// tilecount = total number of tiles in the tilesheet
// texture   = the actual loaded image

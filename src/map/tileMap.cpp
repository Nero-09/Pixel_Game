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



void drawTileLayer(const json &map, const std::string &tileName, int mapWidth, std::vector<TileSheet> &tilesheets)
{
    for(const auto &layer : map["layers"]){

        // Gets dimension of the entire map i.e 16x16 or 32x32
        const int tileW = map.value("tilewidth", 32);
        const int tileH = map.value("tileheight", 32);

        // Read the current layer's name.
        std::string layerName = layer.value("name", "Unknown");

            // Gets idividual layer name
            if(layerName == tileName){

                // Get the array containing all tile IDs in this layer.
                const auto &cells = layer["data"];

                // ==========================================
                // READ EACH CELL
                // ==========================================

                // i is the flattened array index.
                // Each index represents one tile position in the map.
                for (int i = 0; i < cells.size(); ++i) {

                    // Read the global tile ID (GID).
                    // int id = cells[i].get<int>();
                    int id = cells[i].get<unsigned>() & 0x0FFFFFFF;
                    

                    // ID 0 means this cell is empty.
                    if(id > 0){

                        // Convert the flattened array index into map coordinates.
                        //
                        // Example:
                        // mapWidth = 10, i = 23
                        // row = 23 / 10 = 2
                        // column = 23 % 10 = 3
                        //
                        // So this tile is at column 3, row 2.
                        int row = i / mapWidth;
                        int column = i % mapWidth;

                        // ==========================================
                        //  FIND THE CORRECT TILESET
                        // ==========================================

                        // Check every loaded tilesheet.
                        for (const TileSheet& sheet : tilesheets) {

                            // Check whether this GID belongs to this tilesheet.
                            //
                            // Valid IDs:
                            // firstgid <= id < firstgid + tilecount
                            //
                            // This prevents selecting the wrong tilesheet.
                            if(id >=sheet.firstgid && id < sheet.firstgid + sheet.tilecount){

                                // ==========================================
                                //  CONVERT GLOBAL ID TO LOCAL ID
                                // ==========================================

                                // GID is global across the entire map.
                                // localId is the tile's index inside this tilesheet.
                                int localId = id - sheet.firstgid;

                                // Convert localId into tilesheet coordinates.
                                int tileRow = localId / sheet.columns;
                                int tileColumn = localId % sheet.columns;

                                // ==========================================
                                //  SOURCE COORDINATES
                                // ==========================================

                                // Find the pixel position of the tile
                                // INSIDE the tilesheet image.
                                // Each tile is 16x16 pixels.
                                int sourceX = tileColumn * tileW;
                                int sourceY = tileRow * tileH;

                                // ==========================================
                                //  DESTINATION COORDINATES
                                // ==========================================

                                // Find where the tile should appear
                                // INSIDE the game window.
                                //
                                // Map coordinates are converted into pixels.
                                int destX = column * tileW;
                                int destY = row * tileH;

                                Vector2 position = { (float)destX, (float)destY };

                                // Rectangle selects the tile's pixels
                                // from the original tilesheet.
                                Rectangle groundRec = {(float)sourceX, (float)sourceY, (float)tileW, (float)tileH};

                                // Draw the selected part of the tilesheet
                                // at the destination position.
                                DrawTextureRec(sheet.texture, groundRec, position, WHITE);
                            }
                        }
                    }
                }
            }
    }
}
